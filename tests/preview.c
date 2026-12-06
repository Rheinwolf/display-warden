/*
 * Renders the window and the setup as PNG files, with made-up screens, without showing anything on
 * the screen: for checking the design and for the screenshots in docs/.
 *
 *     preview.exe [folder] [scale]        (default: build\preview, 1 = 100 %)
 *     preview.exe --live [folder]         (default: build\live) the real windows, painted by Windows
 *                                         outside the screen, compared with the drawn pictures, also
 *                                         after Windows tried to give them another size
 *
 * Nothing here touches the real display layout, the registry or the Start menu.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#include "../src/setup.h"
#include "../src/strings.h"
#include "../src/window.h"

static wchar_t g_dir[MAX_PATH];
static int g_failed;

static void language(const char *code)
{
    dw_set_language(code);
    ui_set_language(dw_language_code());
}

static void shot(const wchar_t *name, BOOL ok)
{
    wchar_t path[MAX_PATH];
    _snwprintf(path, MAX_PATH, L"%ls\\%ls.png", g_dir, name);
    path[MAX_PATH - 1] = 0;
    if (ok) wprintf(L"  %ls\n", path);
    else { fwprintf(stderr, L"FAILED %ls\n", path); g_failed++; }
}

static void window_shot(const wchar_t *name)
{
    wchar_t path[MAX_PATH];
    _snwprintf(path, MAX_PATH, L"%ls\\%ls.png", g_dir, name);
    path[MAX_PATH - 1] = 0;
    shot(name, win_snapshot(path));
}

/* a big monitor mirrored to a TV, and a second monitor to the right */
static void demo(DwView *v, DwState state, BOOL saved)
{
    memset(v, 0, sizeof(*v));
    v->saved = saved;
    v->state = state;
    v->autoRestore = TRUE;
    v->notify = TRUE;
    v->startup = TRUE;
    DwScreen a = { 0, 0, 3840, 2160, 2, TRUE, TRUE, L"DELL U2723QE = LG OLED TV" };
    DwScreen b = { 3840, 0, 1920, 1080, 1, FALSE, TRUE, L"BenQ GW2480" };
    if (state == DW_STATE_WAITING) a.present = FALSE;
    v->screens[0] = a;
    v->screens[1] = b;
    v->numScreens = 2;
    _snwprintf(v->layout, 512, L"DELL U2723QE = LG OLED TV %ls  |  BenQ GW2480", dw_text(S_MIRRORED));
    wcscpy(v->savedOn, L"06.12.2026 21:14");
    wcscpy(v->missing, L"LG OLED TV");
}

static void pump(HWND w, DWORD ms)
{
    DWORD end = GetTickCount() + ms;
    MSG m;
    while ((LONG)(end - GetTickCount()) > 0) {
        while (PeekMessageW(&m, NULL, 0, 0, PM_REMOVE)) {
            if (IsDialogMessageW(w, &m)) continue;
            TranslateMessage(&m);
            DispatchMessageW(&m);
        }
        Sleep(10);
    }
}

/* How many pixels, in 1/10000, differ clearly between a PNG file and a canvas of the same size (10000
 * when the sizes differ or the file cannot be read) */
static int differ(const wchar_t *file, const UiCanvas *c)
{
    GpBitmap *b = NULL;
    UINT w = 0, h = 0;
    if (GdipCreateBitmapFromFile(file, &b) != Ok) return 10000;
    GdipGetImageWidth((GpImage *)b, &w);
    GdipGetImageHeight((GpImage *)b, &h);
    GpRect r = { 0, 0, (INT)w, (INT)h };
    BitmapData d;
    if ((int)w != c->w || (int)h != c->h || GdipBitmapLockBits(b, &r, ImageLockModeRead, PixelFormat32bppRGB, &d) != Ok) {
        GdipDisposeImage((GpImage *)b);
        return 10000;
    }
    long long bad = 0;
    for (UINT y = 0; y < h; y++) {
        const BYTE *p = (const BYTE *)d.Scan0 + (size_t)y * (size_t)d.Stride;
        const BYTE *q = (const BYTE *)c->bits + (size_t)y * (size_t)c->w * 4;
        for (UINT x = 0; x < w; x++, p += 4, q += 4)
            if (abs(p[0] - q[0]) > 40 || abs(p[1] - q[1]) > 40 || abs(p[2] - q[2]) > 40) bad++;
    }
    GdipBitmapUnlockBits(b, &d);
    GdipDisposeImage((GpImage *)b);
    return (int)(bad * 10000 / ((long long)w * h));
}

/* The pictures above draw every control by hand into one bitmap. This one shows the real window and lets
 * Windows paint it, as on a user's screen: far outside the screen, without a taskbar button and without
 * taking the focus, faded in like the programs do it (fade = TRUE) or shown at once, then photographed
 * with PrintWindow, which takes what Windows really has on the screen for it. It must look like the drawn
 * picture: 0.1.0 had buttons that Windows never painted, while the drawn pictures were fine. */
static void live_shot(HWND w, const wchar_t *name, BOOL fade, const wchar_t *drawn)
{
    wchar_t path[MAX_PATH];
    _snwprintf(path, MAX_PATH, L"%ls\\%ls.png", g_dir, name);
    path[MAX_PATH - 1] = 0;
    SetWindowLongW(w, GWL_EXSTYLE, (GetWindowLongW(w, GWL_EXSTYLE) & ~WS_EX_APPWINDOW) | WS_EX_TOOLWINDOW);
    SetWindowPos(w, NULL, -20000, -20000, 0, 0, SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    if (fade) {   /* ui_fade_in, but without activating the window */
        SetWindowLongW(w, GWL_EXSTYLE, GetWindowLongW(w, GWL_EXSTYLE) | WS_EX_LAYERED);
        SetLayeredWindowAttributes(w, 0, 0, LWA_ALPHA);
        SetPropW(w, L"DwFade", (HANDLE)(INT_PTR)1);
        ShowWindow(w, SW_SHOWNA);
        SetTimer(w, UI_FADE_TIMER, 15, NULL);
    } else {
        ShowWindow(w, SW_SHOWNA);
    }
    pump(w, 1500);
    RECT r;
    GetWindowRect(w, &r);
    UiCanvas c;
    /* A window outside the screen is only put together by Windows once a picture of it is asked for, so
     * the first picture can still miss parts: take one, let it finish, then take the real one. */
    if (cv_init(&c, r.right - r.left, r.bottom - r.top)) {
        PrintWindow(w, cv_dc(&c), 2 /* PW_RENDERFULLCONTENT */);
        cv_free(&c);
    }
    pump(w, 1000);
    BOOL ok = cv_init(&c, r.right - r.left, r.bottom - r.top) &&
              PrintWindow(w, cv_dc(&c), 2 /* PW_RENDERFULLCONTENT */) && cv_save_png(&c, path);
    if (ok) {
        wchar_t file[MAX_PATH];
        _snwprintf(file, MAX_PATH, L"%ls\\%ls.png", g_dir, drawn);
        file[MAX_PATH - 1] = 0;
        int d = differ(file, &c);
        wprintf(L"  %ls: %d.%02d %% of the pixels differ from %ls\n", name, d / 100, d % 100, drawn);
        if (d > 100) {   /* more than 1 %: a control is missing or in the wrong place */
            fwprintf(stderr, L"FAILED %ls does not look like %ls\n", name, drawn);
            g_failed++;
        }
    }
    if (c.dc) cv_free(&c);
    ShowWindow(w, SW_HIDE);
    shot(name, ok);
}

static BOOL size_is(HWND w, int cx, int cy, const wchar_t *what, const wchar_t *after)
{
    RECT r;
    GetWindowRect(w, &r);
    int x = r.right - r.left, y = r.bottom - r.top;
    BOOL ok = abs(x - cx) <= 1 && abs(y - cy) <= 1;   /* 1 pixel for rounding at odd scales */
    wprintf(L"  %ls %ls: %d x %d (should be %d x %d)\n", what, after, x, y, cx, cy);
    if (!ok) {
        fwprintf(stderr, L"FAILED %ls has the wrong size %ls\n", what, after);
        g_failed++;
    }
    return ok;
}

/* When the screens change, Windows moves the windows around and may give them another size on the way:
 * up to 0.1.2 the window then stayed huge, with its content small in the top left corner. This plays that
 * outside the screen: a size from someone else, the scale of another screen and back with a far too big
 * suggested size, as Windows sends it. The window must keep its size for each scale, and then still look
 * like the drawn picture. */
static void size_probe(HWND w, const wchar_t *what, const wchar_t *name, const wchar_t *drawn)
{
    RECT r;
    GetWindowRect(w, &r);
    int cx = r.right - r.left, cy = r.bottom - r.top;
    UINT dpi = (UINT)(ui_k * 96 + 0.5f);
    SetWindowPos(w, NULL, -20000, -20000, cx * 5 / 2, cy * 5 / 2, SWP_NOZORDER | SWP_NOACTIVATE);
    size_is(w, cx, cy, what, L"after a resize by someone else");
    RECT twice = { -20000, -20000, -20000 + cx * 2, -20000 + cy * 2 };
    SendMessageW(w, WM_DPICHANGED, MAKEWPARAM(dpi * 2, dpi * 2), (LPARAM)&twice);
    size_is(w, cx * 2, cy * 2, what, L"at twice the scale");
    RECT huge = { -20000, -20000, -20000 + cx * 5, -20000 + cy * 5 };
    SendMessageW(w, WM_DPICHANGED, MAKEWPARAM(dpi, dpi), (LPARAM)&huge);
    size_is(w, cx, cy, what, L"back at its own scale");
    live_shot(w, name, FALSE, drawn);
}

int wmain(int argc, wchar_t **argv)
{
    if (argc > 1 && wcscmp(argv[1], L"--live") == 0) {
        _snwprintf(g_dir, MAX_PATH, L"%ls", argc > 2 ? argv[2] : L"build\\live");
        g_dir[MAX_PATH - 1] = 0;
        CreateDirectoryW(g_dir, NULL);
        HINSTANCE inst = GetModuleHandleW(NULL);
        wchar_t path[MAX_PATH];
        DwView v;
        language("en");
        demo(&v, DW_STATE_OK, TRUE);
        HWND w = win_create(inst, NULL, &v);   /* first: it starts GDI+ */
        if (!w) { fwprintf(stderr, L"no window\n"); return 1; }
        window_shot(L"window-drawn");
        live_shot(w, L"window-live-plain", FALSE, L"window-drawn");
        live_shot(w, L"window-live-fade", TRUE, L"window-drawn");
        size_probe(w, L"the window", L"window-live-resized", L"window-drawn");
        _snwprintf(path, MAX_PATH, L"%ls\\setup-drawn.png", g_dir);
        path[MAX_PATH - 1] = 0;
        shot(L"setup-drawn", setup_preview(inst, 0, path));
        live_shot(setup_preview_window(), L"setup-live-plain", FALSE, L"setup-drawn");
        live_shot(setup_preview_window(), L"setup-live-fade", TRUE, L"setup-drawn");
        size_probe(setup_preview_window(), L"the setup", L"setup-live-resized", L"setup-drawn");
        win_destroy();
        ui_done();
        return g_failed ? 1 : 0;
    }
    _snwprintf(g_dir, MAX_PATH, L"%ls", argc > 1 ? argv[1] : L"build\\preview");
    g_dir[MAX_PATH - 1] = 0;
    CreateDirectoryW(g_dir, NULL);
    ui_force_scale = argc > 2 ? (float)_wtof(argv[2]) : 1.0f;
    if (ui_force_scale <= 0) ui_force_scale = 1.0f;
    HINSTANCE inst = GetModuleHandleW(NULL);
    DwView v;

    language("en");
    demo(&v, DW_STATE_OK, TRUE);
    if (!win_create(inst, NULL, &v)) { fwprintf(stderr, L"no window\n"); return 1; }
    window_shot(L"window-ok-en");
    demo(&v, DW_STATE_NONE, FALSE);
    win_update(&v);
    window_shot(L"window-nothing-saved-en");
    demo(&v, DW_STATE_FAILED, TRUE);
    win_update(&v);
    window_shot(L"window-failed-en");
    demo(&v, DW_STATE_OK, TRUE);           /* a change made by hand was put back */
    v.undone = TRUE;
    win_update(&v);
    window_shot(L"window-undone-en");
    v.undoneAtStart = TRUE;                /* the same, found at the start */
    win_update(&v);
    window_shot(L"window-undone-start-en");
    demo(&v, DW_STATE_DIFFERS, TRUE);      /* paused while the screens are changed */
    v.changing = TRUE;
    v.autoRestore = FALSE;
    win_update(&v);
    window_shot(L"window-changing-en");

    language("de");
    win_relabel();
    demo(&v, DW_STATE_WAITING, TRUE);
    win_update(&v);
    window_shot(L"window-waiting-de");
    demo(&v, DW_STATE_DIFFERS, TRUE);
    v.autoRestore = FALSE;
    win_update(&v);
    window_shot(L"window-paused-de");
    demo(&v, DW_STATE_OK, TRUE);
    v.undone = TRUE;
    win_update(&v);
    window_shot(L"window-undone-de");
    v.undoneAtStart = TRUE;
    win_update(&v);
    window_shot(L"window-undone-start-de");
    demo(&v, DW_STATE_DIFFERS, TRUE);
    v.changing = TRUE;
    v.autoRestore = FALSE;
    win_update(&v);
    window_shot(L"window-changing-de");

    for (int i = 0; i < dw_language_count; i++) {
        wchar_t name[64];
        language(dw_languages[i].code);
        win_relabel();
        demo(&v, DW_STATE_OK, TRUE);
        win_update(&v);
        _snwprintf(name, 64, L"lang\\window-%hs", dw_languages[i].code);
        name[63] = 0;
        if (i == 0) {
            wchar_t sub[MAX_PATH];
            _snwprintf(sub, MAX_PATH, L"%ls\\lang", g_dir);
            sub[MAX_PATH - 1] = 0;
            CreateDirectoryW(sub, NULL);
        }
        window_shot(name);
        /* the longest texts of the window: they must fit in every language */
        v.undone = TRUE;
        win_update(&v);
        _snwprintf(name, 64, L"lang\\window-undone-%hs", dw_languages[i].code);
        name[63] = 0;
        window_shot(name);
        v.undoneAtStart = TRUE;
        win_update(&v);
        _snwprintf(name, 64, L"lang\\window-undone-start-%hs", dw_languages[i].code);
        name[63] = 0;
        window_shot(name);
        v.undone = v.undoneAtStart = FALSE;
        v.changing = TRUE;
        v.autoRestore = FALSE;             /* as the program does it while paused */
        win_update(&v);
        _snwprintf(name, 64, L"lang\\window-changing-%hs", dw_languages[i].code);
        name[63] = 0;
        window_shot(name);
    }
    win_destroy();

    /* the setup in its states */
    language("en");
    for (int s = 0; s < SETUP_PREVIEW_COUNT; s++) {
        wchar_t name[64], path[MAX_PATH];
        _snwprintf(name, 64, L"setup-%ls-en", setup_preview_name(s));
        name[63] = 0;
        _snwprintf(path, MAX_PATH, L"%ls\\%ls.png", g_dir, name);
        path[MAX_PATH - 1] = 0;
        shot(name, setup_preview(inst, s, path));
    }
    language("de");
    {
        wchar_t path[MAX_PATH];
        _snwprintf(path, MAX_PATH, L"%ls\\setup-ready-de.png", g_dir);
        path[MAX_PATH - 1] = 0;
        shot(L"setup-ready-de", setup_preview(inst, 0, path));
    }
    ui_done();
    return g_failed ? 1 : 0;
}

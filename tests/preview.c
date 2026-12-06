/*
 * Renders the window and the setup as PNG files, with made-up screens, without showing anything on
 * the screen: for checking the design and for the screenshots in docs/.
 *
 *     preview.exe [folder] [scale]        (default: build\preview, 1 = 100 %)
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

int wmain(int argc, wchar_t **argv)
{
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

    language("de");
    win_relabel();
    demo(&v, DW_STATE_WAITING, TRUE);
    win_update(&v);
    window_shot(L"window-waiting-de");
    demo(&v, DW_STATE_DIFFERS, TRUE);
    v.autoRestore = FALSE;
    win_update(&v);
    window_shot(L"window-paused-de");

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

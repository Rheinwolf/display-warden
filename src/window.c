/* Display Warden - the window. See window.h. */
#include "window.h"

#include <shellapi.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>

#include "strings.h"
#include "version.h"

/* the layout at 100 %, in the style of the setup */
#define WIN_W      720
#define WIN_H      672
#define HEADER     214        /* the window can be dragged by everything above */
#define CARD_Y     226
#define CARD_H     104
#define STATUS_Y   346
#define OPT_Y      440
#define ROW_H      44
#define FOOT       592
#define BTN_Y      606
#define BTN_H      52
#define MAP_W      132
#define MAP_H      60
#define TIMER_NOTE 5
#define NOTE_MS    6000
#define URL        L"https://github.com/Rheinwolf/display-warden"
#define URL_SHOWN  L"github.com/Rheinwolf/display-warden"

enum { C_LANG = 1001, C_MIN, C_CLOSE, C_LINK, C_SAVE_AGAIN, C_AUTO, C_NOTIFY, C_STARTUP, C_LOG, C_PRIMARY,
       C_HIDE, C_LAYOUT, C_STATUS };

static struct {
    HWND w, owner;
    UiCanvas scene;
    DwView v;
    BOOL note;
    UiMood noteMood;
    wchar_t noteHead[128], noteText[512];
    int linkY, againW, logW, primaryW, hideW;
    HWND lang, min, close, link, again, sw[3], log, primary, hide, layout, status;
    HICON bigIcon, smallIcon;
} g;

static void tell(int id)   /* a command for the tray window */
{
    if (g.owner) SendMessageW(g.owner, WM_COMMAND, (WPARAM)id, 0);
}

/* ---- what the status area says ----------------------------------------------------------------- */
static void status_of(UiMood *mood, const wchar_t **head, const wchar_t **text, wchar_t *buf, size_t cap)
{
    BOOL paused = !g.v.autoRestore;
    if (g.note) {
        *mood = g.noteMood; *head = g.noteHead; *text = g.noteText;
        return;
    }
    if (g.v.changing) {
        *mood = UI_MOOD_INFO; *head = dw_text(S_CHANGE_HEAD); *text = dw_text(S_CHANGE_TEXT);
        return;
    }
    if (g.v.undone) {
        *mood = UI_MOOD_WARN; *head = dw_text(g.v.undoneAtStart ? S_UNDONE_START : S_UNDONE_HEAD);
        *text = dw_text(S_UNDONE_TEXT);
        return;
    }
    switch (g.v.state) {
    case DW_STATE_NONE:
        *mood = UI_MOOD_INFO; *head = dw_text(S_TIP_NONE); *text = dw_text(S_STATE_NONE_TEXT);
        break;
    case DW_STATE_OK:
        *mood = UI_MOOD_OK; *head = dw_text(S_STATE_OK_HEAD);
        *text = paused ? dw_text(S_STATE_PAUSED_TEXT) : dw_text(S_STATE_OK_TEXT);
        break;
    case DW_STATE_WAITING:
        /* a switched-off TV is nothing bad: an "i", not a warning */
        *mood = UI_MOOD_INFO; *head = dw_text(S_STATE_WAIT_HEAD);
        _snwprintf(buf, cap, dw_text(S_STATE_WAIT_FMT), g.v.missing);
        buf[cap - 1] = 0;
        *text = paused ? dw_text(S_STATE_PAUSED_TEXT) : buf;
        break;
    case DW_STATE_DIFFERS:
        *mood = UI_MOOD_WARN; *head = dw_text(S_STATE_DIFF_HEAD);
        *text = paused ? dw_text(S_STATE_PAUSED_TEXT) : dw_text(S_STATE_DIFF_TEXT);
        break;
    default:
        *mood = UI_MOOD_BAD; *head = dw_text(S_STATE_FAILED_HEAD); *text = dw_text(S_STATE_FAILED_TEXT);
        break;
    }
}

/* ---- the scene --------------------------------------------------------------------------------- */
static void draw_layout_card(UiCanvas *c)
{
    float f = ui_k;
    const DwView *v = &g.v;
    ui_card(c, 40 * f, CARD_Y * f, 640 * f, CARD_H * f);

    /* the small map of the screens */
    int n = v->numScreens < DW_MAX_SCREENS ? v->numScreens : DW_MAX_SCREENS;
    if (n > 0) {
        RECT r[DW_MAX_SCREENS];
        BOOL present[DW_MAX_SCREENS], primary[DW_MAX_SCREENS];
        int members[DW_MAX_SCREENS];
        dw_fit(v->screens, n, ui_s(MAP_W), ui_s(MAP_H), ui_s(6), r);
        for (int i = 0; i < n; i++) {
            OffsetRect(&r[i], ui_s(60), ui_s(CARD_Y + (CARD_H - MAP_H) / 2.0f));
            present[i] = v->screens[i].present;
            primary[i] = v->screens[i].primary;
            members[i] = v->screens[i].members;
        }
        ui_screen_map(c, r, present, primary, members, n);
    }

    /* label, the layout in words, when it was saved; centered in the card */
    int tx = 212, right = v->saved && !v->changing ? 680 - 20 - g.againW - 16 : 660;
    int tw = ui_s((float)(right - tx));
    UINT fl = DT_WORDBREAK | DT_END_ELLIPSIS | DT_NOPREFIX | DT_EDITCONTROL;
    const wchar_t *label = v->saved ? dw_text(S_WIN_LAYOUT) : dw_text(S_WIN_CURRENT);
    int lh = ui_text_height(ui_font.label, L"X", tw, DT_SINGLELINE);
    int line = ui_text_height(ui_font.bold, L"X", tw, DT_SINGLELINE);
    int dh = v->layout[0] ? ui_text_height(ui_font.bold, v->layout, tw, fl) : 0;
    if (dh > 2 * line) dh = 2 * line;
    wchar_t when[160] = L"";
    if (v->saved && v->savedOn[0]) {
        _snwprintf(when, 160, dw_text(S_WIN_SAVED_ON_FMT), v->savedOn);
        when[159] = 0;
    }
    int wh = when[0] ? ui_text_height(ui_font.small, when, tw, DT_SINGLELINE) : 0;
    int total = lh + ui_s(6) + dh + (wh ? ui_s(4) + wh : 0);
    int y = ui_s(CARD_Y) + (ui_s(CARD_H) - total) / 2;
    ui_tracked(c, label, ui_font.label, v->saved ? UI_BRASS : UI_DIM, (float)ui_s((float)tx), (float)y, 1.6f);
    y += lh + ui_s(6);
    if (dh) ui_text(c, v->layout, ui_font.bold, UI_FORE, ui_s((float)tx), y, tw, dh, fl);
    y += dh + ui_s(4);
    if (wh) ui_text(c, when, ui_font.small, UI_DIM, ui_s((float)tx), y, tw, wh, DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
}

static void draw_status(UiCanvas *c)
{
    wchar_t buf[768];
    UiMood mood;
    const wchar_t *head, *text;
    status_of(&mood, &head, &text, buf, 768);
    ui_badge(c, ui_f(40), ui_f(STATUS_Y), ui_f(40), mood, 0);
    int tx = ui_s(100), tw = ui_s(580);
    UINT fl = DT_WORDBREAK | DT_NOPREFIX | DT_EDITCONTROL;
    int hh = ui_text_height(ui_font.heading, head, tw, fl);
    int th = text && text[0] ? ui_text_height(ui_font.body, text, tw, fl) : 0;
    int room = ui_s(80);
    if (hh + ui_s(3) + th > room) th = room - hh - ui_s(3);   /* never into the settings below */
    int total = hh + (th > 0 ? ui_s(3) + th : 0);
    int y = ui_s(STATUS_Y) + (total < ui_s(40) ? (ui_s(40) - total) / 2 : 0);
    ui_text(c, head, ui_font.heading, UI_FORE, tx, y, tw, hh, fl);
    if (th > 0) ui_text(c, text, ui_font.body, UI_DIM, tx, y + hh + ui_s(3), tw, th, fl | DT_END_ELLIPSIS);
}

static void render(void)
{
    RECT rc;
    GetClientRect(g.w, &rc);
    cv_free(&g.scene);
    if (!cv_init(&g.scene, rc.right, rc.bottom)) return;
    UiCanvas *c = &g.scene;
    ui_backdrop(c, WIN_W, FOOT);
    g.linkY = ui_header(c, WIN_W, dw_text(S_APP_SUBTITLE), DW_VERSION_W);
    draw_layout_card(c);
    draw_status(c);
    ui_card(c, ui_f(40), ui_f(OPT_Y), ui_f(640), ui_f(3 * ROW_H));
    for (int i = 1; i < 3; i++) ui_hline(c, ui_f(56), ui_f(OPT_Y + i * ROW_H), ui_f(608), UI_LINE);
    cv_dc(c);
}

/* ---- controls ---------------------------------------------------------------------------------- */
static void apply(void)
{
    wchar_t code[8], buf[768], name[1024];
    const char *lc = dw_language_code();
    int i = 0;
    for (; i < 7 && lc[i] && lc[i] != '-'; i++) code[i] = (wchar_t)(lc[i] >= 'a' && lc[i] <= 'z' ? lc[i] - 32 : lc[i]);
    code[i] = 0;
    ui_set_text(g.lang, code);
    ui_set_text(g.min, L"");
    ui_set_text(g.close, dw_text(S_WIN_CLOSE));
    ui_set_text(g.link, URL_SHOWN);
    ui_set_text(g.again, dw_text(S_WIN_SAVE_AGAIN));
    ui_set_text(g.log, dw_text(S_MENU_LOG));
    /* the two buttons on the right: what fits the moment */
    if (g.v.changing) {
        ui_set_text(g.primary, dw_text(S_CHANGE_SAVE));
        ui_set_text(g.hide, dw_text(S_SETUP_CANCEL));
    } else if (g.v.undone) {
        ui_set_text(g.primary, dw_text(S_UNDONE_KEEP));
        ui_set_text(g.hide, dw_text(S_UNDONE_PAUSE));
    } else {
        ui_set_text(g.primary, g.v.saved ? dw_text(S_WIN_RESTORE) : dw_text(S_WIN_SAVE));
        ui_set_text(g.hide, dw_text(S_WIN_CLOSE));
    }
    const DwString sw[3] = { S_MENU_AUTO, S_MENU_NOTIFY, S_MENU_STARTUP };
    const BOOL on[3] = { g.v.autoRestore, g.v.notify, g.v.startup };
    for (int k = 0; k < 3; k++) {
        ui_set_text(g.sw[k], dw_text(sw[k]));
        SendMessageW(g.sw[k], BM_SETCHECK, on[k] ? BST_CHECKED : BST_UNCHECKED, 0);
    }
    /* while paused for changes, Save new layout below does the same */
    ShowWindow(g.again, g.v.saved && !g.v.changing ? SW_SHOWNA : SW_HIDE);

    /* what screen readers read for the two drawn areas */
    _snwprintf(name, 1024, L"%ls: %ls", g.v.saved ? dw_text(S_WIN_LAYOUT) : dw_text(S_WIN_CURRENT), g.v.layout);
    name[1023] = 0;
    SetWindowTextW(g.layout, name);
    UiMood mood;
    const wchar_t *head, *text;
    status_of(&mood, &head, &text, buf, 768);
    _snwprintf(name, 1024, L"%ls. %ls", head, text ? text : L"");
    name[1023] = 0;
    SetWindowTextW(g.status, name);
}

static void place(void)
{
    HWND w = g.w;
    ui_place(w, g.lang, WIN_W - 14 - 46 - 46 - 4 - 74, 10, 74, 36);
    ui_place(w, g.min, WIN_W - 14 - 46 - 46, 10, 46, 36);
    ui_place(w, g.close, WIN_W - 14 - 46, 10, 46, 36);
    int lw = (int)(ui_text_width(ui_font.small, URL_SHOWN, DT_NOPREFIX) / ui_k + 0.999f) + 4;
    ui_place(w, g.link, 40, g.linkY, lw, 20);
    ui_place(w, g.again, 680 - 20 - g.againW, CARD_Y + (CARD_H - 40) / 2, g.againW, 40);
    for (int i = 0; i < 3; i++) ui_place(w, g.sw[i], 40, OPT_Y + i * ROW_H, 640, ROW_H);
    ui_place(w, g.log, 40, BTN_Y, g.logW, BTN_H);
    ui_place(w, g.hide, 680 - g.hideW, BTN_Y, g.hideW, BTN_H);
    ui_place(w, g.primary, 680 - g.hideW - 12 - g.primaryW, BTN_Y, g.primaryW, BTN_H);
    ui_place(w, g.layout, 40, CARD_Y, 640, CARD_H);
    ui_place(w, g.status, 40, STATUS_Y, 640, 80);
}

static void measure(void)
{
    g.againW = ui_button_width(g.again, 130);
    g.logW = ui_button_width(g.log, 150);
    g.hideW = ui_button_width(g.hide, 118);
    g.primaryW = ui_button_width(g.primary, 240);
    /* long translations: the main button gives way, its words end in "..." */
    int room = 640 - g.logW - g.hideW - 24;
    if (g.primaryW > room) g.primaryW = room > 160 ? room : 160;
    if (g.againW > 220) g.againW = 220;
}

static void relayout(void)
{
    if (!g.w) return;
    measure();
    render();
    place();
    for (HWND ch = GetWindow(g.w, GW_CHILD); ch; ch = GetWindow(ch, GW_HWNDNEXT))
        SendMessageW(ch, WM_SETFONT, (WPARAM)ui_font.body, FALSE);
    ui_redraw(g.w);
}

static void create_controls(void)
{
    HWND w = g.w;
    /* the order here is the order of the Tab key */
    g.again = ui_button(w, C_SAVE_AGAIN, UB_GHOST, L"");
    g.sw[0] = ui_switch(w, C_AUTO, UB_SWITCH_RIGHT, L"", FALSE);
    g.sw[1] = ui_switch(w, C_NOTIFY, UB_SWITCH_RIGHT, L"", FALSE);
    g.sw[2] = ui_switch(w, C_STARTUP, UB_SWITCH_RIGHT, L"", FALSE);
    g.log = ui_button(w, C_LOG, UB_GHOST, L"");
    g.primary = ui_button(w, C_PRIMARY, UB_PRIMARY, L"");
    g.hide = ui_button(w, C_HIDE, UB_GHOST, L"");
    g.link = ui_button(w, C_LINK, UB_LINK, L"");
    g.lang = ui_button(w, C_LANG, UB_LANG, L"");
    g.min = ui_button(w, C_MIN, UB_MIN, L"");
    g.close = ui_button(w, C_CLOSE, UB_CLOSE, L"");
    g.layout = ui_static(w, C_LAYOUT);
    g.status = ui_static(w, C_STATUS);
}

static void hide(void)
{
    if (!g.w || !IsWindowVisible(g.w)) return;
    ShowWindow(g.w, SW_HIDE);
    tell(ID_HIDDEN);
}

static void command(int id)
{
    switch (id) {
    case C_LANG: {
        int i = ui_language_menu(g.w, g.lang, dw_language_index());
        if (i >= 0 && g.owner) PostMessageW(g.owner, WM_DW_LANGUAGE, (WPARAM)i, 0);
        break;
    }
    case C_MIN: ShowWindow(g.w, SW_MINIMIZE); break;
    case C_CLOSE: case IDCANCEL: hide(); break;
    case C_HIDE:
        if (g.v.changing) tell(ID_CANCEL_CHANGE);
        else if (g.v.undone) tell(ID_PAUSE);
        else hide();
        break;
    case C_LINK: ShellExecuteW(g.w, L"open", URL, NULL, NULL, SW_SHOWNORMAL); break;
    case C_SAVE_AGAIN: tell(ID_SAVE); break;
    case C_PRIMARY: case IDOK:
        if (g.v.changing) tell(ID_SAVE);
        else if (g.v.undone) tell(ID_KEEP);
        else tell(g.v.saved ? ID_RESTORE : ID_SAVE);
        break;
    case C_LOG: tell(ID_LOG); break;
    case C_AUTO: tell(ID_AUTO); break;
    case C_NOTIFY: tell(ID_NOTIFY); break;
    case C_STARTUP: tell(ID_STARTUP); break;
    }
}

static LRESULT CALLBACK proc(HWND w, UINT msg, WPARAM wp, LPARAM lp)
{
    LRESULT r;
    if (ui_frame_message(w, msg, wp, lp, &g.scene, HEADER, &r)) return r;
    switch (msg) {
    case WM_COMMAND:
        command(LOWORD(wp));
        return 0;
    case WM_TIMER:
        if (wp == TIMER_NOTE) {
            KillTimer(w, TIMER_NOTE);
            g.note = FALSE;
            apply();
            relayout();
        }
        return 0;
    case WM_WINDOWPOSCHANGING:
        ui_keep_size(w, (WINDOWPOS *)lp, WIN_W, WIN_H);
        break;
    case WM_DPICHANGED: {   /* the place Windows suggests, the size of the new scale */
        const RECT *s = (const RECT *)lp;
        ui_set_scale(HIWORD(wp) / 96.0f);
        SetWindowPos(w, NULL, s->left, s->top, ui_s(WIN_W), ui_s(WIN_H), SWP_NOZORDER | SWP_NOACTIVATE);
        relayout();
        return 0;
    }
    case WM_DISPLAYCHANGE:  /* screens switched on or off, moved or mirrored */
        ui_window_fit(w, WIN_W, WIN_H);
        relayout();
        break;
    case WM_CLOSE:          /* Alt+F4: away into the tray, like the close button */
        hide();
        return 0;
    case WM_DESTROY:
        cv_free(&g.scene);
        g.w = NULL;
        return 0;
    }
    return DefWindowProcW(w, msg, wp, lp);
}

/* ---- the interface ----------------------------------------------------------------------------- */
HWND win_create(HINSTANCE inst, HWND owner, const DwView *v)
{
    static BOOL started;
    if (g.w) return g.w;
    if (!started) { ui_init(); started = TRUE; }   /* GDI+ only once the window is wanted */
    ui_set_language(dw_language_code());
    g.owner = owner;
    g.v = *v;
    if (!g.bigIcon) {
        g.bigIcon = (HICON)LoadImageW(inst, MAKEINTRESOURCEW(1), IMAGE_ICON, GetSystemMetrics(SM_CXICON),
                                      GetSystemMetrics(SM_CYICON), 0);
        g.smallIcon = (HICON)LoadImageW(inst, MAKEINTRESOURCEW(1), IMAGE_ICON, GetSystemMetrics(SM_CXSMICON),
                                        GetSystemMetrics(SM_CYSMICON), 0);
    }
    g.w = ui_window(inst, L"DisplayWarden_ui", L"Display Warden", proc, g.bigIcon, WIN_W, WIN_H, NULL);
    if (!g.w) return NULL;
    if (g.bigIcon) SendMessageW(g.w, WM_SETICON, ICON_BIG, (LPARAM)g.bigIcon);
    if (g.smallIcon) SendMessageW(g.w, WM_SETICON, ICON_SMALL, (LPARAM)g.smallIcon);
    create_controls();
    apply();
    relayout();
    /* focus rings and underlined letters only once the keyboard is used */
    SendMessageW(g.w, WM_CHANGEUISTATE, MAKEWPARAM(UIS_INITIALIZE, 0), 0);
    return g.w;
}

BOOL win_open(HINSTANCE inst, HWND owner, const DwView *v)
{
    if (!g.w) {
        if (!win_create(inst, owner, v)) return FALSE;
        ui_fade_in(g.w);
    } else {
        g.v = *v;
        apply();
        if (IsIconic(g.w)) ShowWindow(g.w, SW_RESTORE);
        /* the screens may have changed while it was hidden or down in the taskbar */
        ui_window_fit(g.w, WIN_W, WIN_H);
        relayout();
        if (!IsWindowVisible(g.w)) ShowWindow(g.w, SW_SHOW);
    }
    SetForegroundWindow(g.w);
    SetFocus(g.primary);
    return TRUE;
}

void win_update(const DwView *v)
{
    g.v = *v;
    if (!g.w) return;
    apply();
    relayout();
}

void win_note(UiMood mood, const wchar_t *head, const wchar_t *text)
{
    if (!g.w) return;
    g.note = TRUE;
    g.noteMood = mood;
    wcsncpy(g.noteHead, head ? head : L"", 127);
    g.noteHead[127] = 0;
    wcsncpy(g.noteText, text ? text : L"", 511);
    g.noteText[511] = 0;
    SetTimer(g.w, TIMER_NOTE, NOTE_MS, NULL);
    apply();
    relayout();
}

void win_relabel(void)
{
    if (!g.w) return;
    apply();
    relayout();
}

BOOL win_visible(void) { return g.w && IsWindowVisible(g.w) && !IsIconic(g.w); }

void win_destroy(void)
{
    if (g.w) DestroyWindow(g.w);
}

BOOL win_dialog_message(MSG *m)
{
    if (!g.w || !IsWindowVisible(g.w) || (m->hwnd != g.w && !IsChild(g.w, m->hwnd))) return FALSE;
    return IsDialogMessageW(g.w, m);
}

BOOL win_snapshot(const wchar_t *png)
{
    RECT rc;
    UiCanvas out;
    if (!g.w) return FALSE;
    GetClientRect(g.w, &rc);
    if (!cv_init(&out, rc.right, rc.bottom)) return FALSE;
    ui_compose(g.w, &g.scene, &out);
    BOOL ok = cv_save_png(&out, png);
    cv_free(&out);
    return ok;
}

/*
 * Display Warden - tray program.
 *
 * Saves the Windows display layout (which screens are on, which ones mirror which, positions,
 * resolutions, refresh rates) and puts it back as soon as every saved screen is there again, for
 * example after a monitor or TV was switched off and on.
 *
 * Windows reacts to a screen that is switched off by rearranging the desktop; no program can stop
 * that, because the screen itself drops its hot-plug signal. Display Warden only cleans up afterwards.
 */
#include <windows.h>
#include <shellapi.h>
#include <shlobj.h>
#include <dbt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#include "display.h"
#include "strings.h"
#include "topology.h"
#include "version.h"
#include "window.h"

#define APP_NAME       L"Display Warden"
#define APP_KEY        L"DisplayWarden"
#define RUN_KEY        L"Software\\Microsoft\\Windows\\CurrentVersion\\Run"
#define WM_TRAY        (WM_APP + 1)
#define TIMER_DEBOUNCE 1
#define TIMER_POLL     2
#define DEBOUNCE_MS    3000   /* Windows needs a moment after a screen comes back */
#define POLL_MS        15000  /* safety net, in case an event is missed */
#define MAX_TRIES      3      /* attempts per hardware state, so the screen never flickers in a loop */
#define SIG_LEN        4096

static HINSTANCE g_inst;
static HWND g_wnd;
static NOTIFYICONDATAW g_nid;
static UINT g_msgTaskbarCreated;
static HDEVNOTIFY g_devNotify;
static wchar_t g_dir[MAX_PATH], g_layoutFile[MAX_PATH], g_logFile[MAX_PATH];
static BOOL g_auto = TRUE, g_notify = TRUE;
static int g_tries;
static BOOL g_failed;          /* the last attempt did not work and the layout still differs */
static wchar_t g_lastAvailable[SIG_LEN];
static DwLayout g_saved;
static BOOL g_haveSaved;
/* Who changed the layout? After a screen came, went or woke up, Windows did. With all screens there the
 * whole time, the user did (rotated a screen, picked another resolution, pressed Win+P). A difference
 * found at the start counts as the user's too: they may have changed the screens while Display Warden
 * was not running. It is put back all the same, but the offer to keep it is there. */
static BOOL g_screenEvent;         /* since the layout last matched */
static BOOL g_sinceStart = TRUE;   /* no match, no screen event and no switch of restoring since the start */
static BOOL g_undone;              /* the last restore undid such a change; g_handMade holds it */
static BOOL g_undoneAtStart;       /* ... and it was found at the start */
static DwLayout g_handMade;
static BOOL g_changing;            /* paused while the user changes the screens, until Save new layout */
static BOOL g_gameLogged;

/* ---- log -------------------------------------------------------------------------------------- */
static void Log(const wchar_t *fmt, ...)
{
    static wchar_t line[8192];
    static char utf8[8192 * 3];
    WIN32_FILE_ATTRIBUTE_DATA fa;
    if (GetFileAttributesExW(g_logFile, GetFileExInfoStandard, &fa) && fa.nFileSizeLow > 1024 * 1024) {
        wchar_t old[MAX_PATH];
        _snwprintf(old, MAX_PATH, L"%s.old", g_logFile);
        old[MAX_PATH - 1] = 0;
        MoveFileExW(g_logFile, old, MOVEFILE_REPLACE_EXISTING);
    }
    SYSTEMTIME st;
    GetLocalTime(&st);
    int n = _snwprintf(line, 64, L"%04d-%02d-%02d %02d:%02d:%02d  ", st.wYear, st.wMonth, st.wDay,
                       st.wHour, st.wMinute, st.wSecond);
    if (n < 0) n = 0;
    va_list ap;
    va_start(ap, fmt);
    _vsnwprintf(line + n, 8100 - n, fmt, ap);
    va_end(ap);
    line[8100] = 0;
    wcscat(line, L"\r\n");
    int len = WideCharToMultiByte(CP_UTF8, 0, line, -1, utf8, sizeof(utf8), NULL, NULL);
    if (len <= 1) return;
    HANDLE f = CreateFileW(g_logFile, FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_ALWAYS,
                           FILE_ATTRIBUTE_NORMAL, NULL);
    if (f == INVALID_HANDLE_VALUE) return;
    DWORD written;
    LARGE_INTEGER size;
    if (GetFileSizeEx(f, &size) && size.QuadPart == 0) WriteFile(f, "\xEF\xBB\xBF", 3, &written, NULL);
    WriteFile(f, utf8, (DWORD)(len - 1), &written, NULL);
    CloseHandle(f);
}

/* ---- settings (HKCU\Software\DisplayWarden) --------------------------------------------------- */
static DWORD RegGetDword(const wchar_t *name, DWORD def)
{
    DWORD v = def, size = sizeof(v);
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\" APP_KEY, name, RRF_RT_REG_DWORD, NULL, &v, &size) != ERROR_SUCCESS)
        v = def;
    return v;
}

static void RegSetDword(const wchar_t *name, DWORD v)
{
    HKEY k;
    if (RegCreateKeyExW(HKEY_CURRENT_USER, L"Software\\" APP_KEY, 0, NULL, 0, KEY_SET_VALUE, NULL, &k, NULL) == ERROR_SUCCESS) {
        RegSetValueExW(k, name, 0, REG_DWORD, (const BYTE *)&v, sizeof(v));
        RegCloseKey(k);
    }
}

/* The language chosen in the window (or by the setup), as its code: "de", "zh-Hans", ... */
static void RegGetLanguage(char *out, size_t cap)
{
    wchar_t v[16];
    DWORD size = sizeof(v);
    out[0] = 0;
    if (RegGetValueW(HKEY_CURRENT_USER, L"Software\\" APP_KEY, L"Language", RRF_RT_REG_SZ, NULL, v, &size) != ERROR_SUCCESS)
        return;
    size_t i = 0;
    for (; i + 1 < cap && v[i] && v[i] < 128; i++) out[i] = (char)v[i];
    out[i] = 0;
}

static void RegSetLanguage(const char *code)
{
    wchar_t v[16];
    size_t i = 0;
    for (; i < 15 && code[i]; i++) v[i] = (wchar_t)(unsigned char)code[i];
    v[i] = 0;
    HKEY k;
    if (RegCreateKeyExW(HKEY_CURRENT_USER, L"Software\\" APP_KEY, 0, NULL, 0, KEY_SET_VALUE, NULL, &k, NULL) == ERROR_SUCCESS) {
        RegSetValueExW(k, L"Language", 0, REG_SZ, (const BYTE *)v, (DWORD)((wcslen(v) + 1) * sizeof(wchar_t)));
        RegCloseKey(k);
    }
}

static BOOL StartupEnabled(void)
{
    DWORD size = 0;
    return RegGetValueW(HKEY_CURRENT_USER, RUN_KEY, APP_KEY, RRF_RT_REG_SZ, NULL, NULL, &size) == ERROR_SUCCESS;
}

static void SetStartup(BOOL on)
{
    HKEY k;
    if (RegOpenKeyExW(HKEY_CURRENT_USER, RUN_KEY, 0, KEY_SET_VALUE, &k) != ERROR_SUCCESS) return;
    if (on) {
        /* --autostart: when Windows starts it, the program goes quietly into the tray */
        wchar_t exe[MAX_PATH], cmd[MAX_PATH + 16];
        DWORD n = GetModuleFileNameW(NULL, exe, MAX_PATH);
        if (n > 0 && n < MAX_PATH) {
            _snwprintf(cmd, MAX_PATH + 16, L"\"%s\" --autostart", exe);
            cmd[MAX_PATH + 15] = 0;
            RegSetValueExW(k, APP_KEY, 0, REG_SZ, (const BYTE *)cmd, (DWORD)((wcslen(cmd) + 1) * sizeof(wchar_t)));
        }
    } else {
        RegDeleteValueW(k, APP_KEY);
    }
    RegCloseKey(k);
}

/* ---- saved layout ----------------------------------------------------------------------------- */
static BOOL ReadLayoutFile(DwLayout *l)
{
    BOOL ok = FALSE;
    HANDLE f = CreateFileW(g_layoutFile, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (f == INVALID_HANDLE_VALUE) return FALSE;
    LARGE_INTEGER size;
    if (GetFileSizeEx(f, &size) && size.QuadPart > 0 && size.QuadPart < 4 * 1024 * 1024) {
        unsigned char *buf = malloc((size_t)size.QuadPart);
        DWORD read = 0;
        if (buf && ReadFile(f, buf, (DWORD)size.QuadPart, &read, NULL) && read == (DWORD)size.QuadPart)
            ok = dw_deserialize(l, buf, read);
        free(buf);
    }
    CloseHandle(f);
    return ok;
}

static BOOL WriteLayoutFile(const DwLayout *l)
{
    size_t size = dw_serialize(l, NULL);
    unsigned char *buf = malloc(size);
    if (!buf) return FALSE;
    dw_serialize(l, buf);
    /* write a new file and let it take the name, so a half-written file never replaces a good one */
    wchar_t tmp[MAX_PATH];
    _snwprintf(tmp, MAX_PATH, L"%s.new", g_layoutFile);
    tmp[MAX_PATH - 1] = 0;
    BOOL ok = FALSE;
    HANDLE f = CreateFileW(tmp, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (f != INVALID_HANDLE_VALUE) {
        DWORD written = 0;
        ok = WriteFile(f, buf, (DWORD)size, &written, NULL) && written == size;
        CloseHandle(f);
        ok = ok && MoveFileExW(tmp, g_layoutFile, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH);
        if (!ok) DeleteFileW(tmp);
    }
    free(buf);
    return ok;
}

/* When the layout file was last written, in the date and time format of the user. */
static void SavedOn(wchar_t *out, int cap)
{
    WIN32_FILE_ATTRIBUTE_DATA fa;
    FILETIME local;
    SYSTEMTIME st;
    wchar_t date[64], time[32];
    out[0] = 0;
    if (!GetFileAttributesExW(g_layoutFile, GetFileExInfoStandard, &fa)) return;
    if (!FileTimeToLocalFileTime(&fa.ftLastWriteTime, &local) || !FileTimeToSystemTime(&local, &st)) return;
    if (!GetDateFormatW(LOCALE_USER_DEFAULT, DATE_SHORTDATE, &st, NULL, date, 64)) return;
    if (!GetTimeFormatW(LOCALE_USER_DEFAULT, TIME_NOSECONDS, &st, NULL, time, 32)) time[0] = 0;
    _snwprintf(out, cap, L"%s %s", date, time);
    out[cap - 1] = 0;
}

/* ---- the window ------------------------------------------------------------------------------- */
/* Everything the window shows, looked up fresh: what is saved, which screens are there, and whether
 * the layout matches. */
static void FillView(DwView *v)
{
    static wchar_t available[SIG_LEN], now[SIG_LEN], want[SIG_LEN];
    memset(v, 0, sizeof(*v));
    v->saved = g_haveSaved;
    v->autoRestore = g_auto;
    v->notify = g_notify;
    v->startup = StartupEnabled();
    v->undone = g_undone;
    v->undoneAtStart = g_undone && g_undoneAtStart;
    v->changing = g_changing;
    v->state = DW_STATE_NONE;
    if (!g_haveSaved) {
        /* nothing saved yet: show what would be saved */
        DwLayout cur;
        if (dw_query(&cur, QDC_ONLY_ACTIVE_PATHS)) {
            dw_describe(&cur, dw_text(S_MIRRORED), v->layout, 512);
            v->numScreens = dw_screens(&cur, NULL, v->screens, DW_MAX_SCREENS);
            dw_free(&cur);
        }
        return;
    }
    dw_describe(&g_saved, dw_text(S_MIRRORED), v->layout, 512);
    SavedOn(v->savedOn, 64);
    DwLayout all;
    BOOL haveAll = dw_query(&all, QDC_ALL_PATHS);
    available[0] = 0;
    if (haveAll) {
        dw_available(&all, available, SIG_LEN);
        dw_free(&all);
    }
    v->numScreens = dw_screens(&g_saved, haveAll ? available : NULL, v->screens, DW_MAX_SCREENS);
    if (haveAll && !dw_all_available(&g_saved, available, v->missing, 512)) {
        v->state = DW_STATE_WAITING;
        return;
    }
    DwLayout active;
    if (!dw_query(&active, QDC_ONLY_ACTIVE_PATHS)) { v->state = DW_STATE_DIFFERS; return; }
    dw_signature(&active, now, SIG_LEN);
    dw_free(&active);
    dw_signature(&g_saved, want, SIG_LEN);
    if (wcscmp(now, want) == 0) {
        g_failed = FALSE;
        v->state = DW_STATE_OK;
    } else {
        v->state = g_failed ? DW_STATE_FAILED : DW_STATE_DIFFERS;
    }
}

static void Refresh(void)
{
    if (!win_visible()) return;
    static DwView v;
    FillView(&v);
    win_update(&v);
}

static void OpenWindow(void)
{
    static DwView v;
    FillView(&v);
    if (!win_open(g_inst, g_wnd, &v)) Log(L"The window could not be opened.");
}

/* ---- tray ------------------------------------------------------------------------------------- */
/* A Windows notification; a click on it opens the window (NIN_BALLOONUSERCLICK). */
static void Balloon(UiMood mood, const wchar_t *head, const wchar_t *text)
{
    g_nid.uFlags = NIF_INFO;
    wcsncpy(g_nid.szInfoTitle, head, 63);
    g_nid.szInfoTitle[63] = 0;
    wcsncpy(g_nid.szInfo, text && text[0] ? text : head, 255);
    g_nid.szInfo[255] = 0;
    g_nid.dwInfoFlags = mood == UI_MOOD_BAD ? NIIF_ERROR : mood == UI_MOOD_WARN ? NIIF_WARNING : NIIF_INFO;
    Shell_NotifyIconW(NIM_MODIFY, &g_nid);
}

/* A message: in the window while it is open, otherwise as a notification (always: even if the user
 * turned notifications off, because they asked for it, for example with Restore now). */
static void Notify(UiMood mood, const wchar_t *head, const wchar_t *text, BOOL always)
{
    if (win_visible()) {
        win_note(mood, head, text);
        return;
    }
    if (!g_notify && !always) return;
    Balloon(mood, head, text);
}

static void UpdateTip(void)
{
    g_nid.uFlags = NIF_TIP;
    _snwprintf(g_nid.szTip, 128, L"%s %s\n%s", APP_NAME, DW_VERSION_W,
               !g_haveSaved ? dw_text(S_TIP_NONE) : g_auto ? dw_text(S_TIP_WATCHING) : dw_text(S_TIP_PAUSED));
    g_nid.szTip[127] = 0;
    Shell_NotifyIconW(NIM_MODIFY, &g_nid);
}

static void AddTray(void)
{
    memset(&g_nid, 0, sizeof(g_nid));
    g_nid.cbSize = sizeof(g_nid);
    g_nid.hWnd = g_wnd;
    g_nid.uID = 1;
    g_nid.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
    g_nid.uCallbackMessage = WM_TRAY;
    g_nid.hIcon = (HICON)LoadImageW(g_inst, MAKEINTRESOURCEW(1), IMAGE_ICON, GetSystemMetrics(SM_CXSMICON),
                                    GetSystemMetrics(SM_CYSMICON), 0);
    if (!g_nid.hIcon) g_nid.hIcon = LoadIconW(NULL, IDI_APPLICATION);
    wcscpy(g_nid.szTip, APP_NAME);
    Shell_NotifyIconW(NIM_ADD, &g_nid);
    /* version 4: keyboard use (Enter, Shift+F10, menu key) sends its own messages with a position */
    g_nid.uVersion = NOTIFYICON_VERSION_4;
    Shell_NotifyIconW(NIM_SETVERSION, &g_nid);
    UpdateTip();
}

/* ---- the actual work -------------------------------------------------------------------------- */
static BOOL SaveCurrent(void)
{
    DwLayout l;
    if (!dw_query(&l, QDC_ONLY_ACTIVE_PATHS)) { Log(L"Save failed: QueryDisplayConfig"); return FALSE; }
    if (!WriteLayoutFile(&l)) { Log(L"Save failed: could not write the layout file"); dw_free(&l); return FALSE; }
    if (g_haveSaved) dw_free(&g_saved);
    g_saved = l;
    g_haveSaved = TRUE;
    g_tries = 0;
    g_failed = FALSE;
    g_screenEvent = FALSE;             /* what is there now is what is saved */
    g_sinceStart = FALSE;
    static wchar_t sig[SIG_LEN], desc[512];
    dw_signature(&g_saved, sig, SIG_LEN);
    dw_describe(&g_saved, L"(mirrored)", desc, 512);
    Log(L"Layout saved: %s", desc);
    Log(L"  signature: %s", sig);
    UpdateTip();
    return TRUE;
}

static void ForgetHandMade(void)
{
    if (g_undone) dw_free(&g_handMade);
    g_undone = FALSE;
    g_undoneAtStart = FALSE;
}

/* Something happened to the screens themselves: plugged in or out, switched on or off, the PC woke up
 * or was unlocked. A difference after that comes from Windows, not from the user. */
static void ScreenEvent(void)
{
    g_screenEvent = TRUE;
    g_sinceStart = FALSE;
    ForgetHandMade();
}

/* An older game in exclusive full screen sets its own resolution; putting the layout back now would
 * throw it out of the game. When it ends, Windows sets the old resolution again by itself. */
static BOOL FullScreenGame(void)
{
    QUERY_USER_NOTIFICATION_STATE s;
    return SHQueryUserNotificationState(&s) == S_OK && s == QUNS_RUNNING_D3D_FULL_SCREEN;
}

/* Pause: no restoring until the user saves the new layout or cancels. Not written to the registry, so
 * a forgotten pause ends with the next start of Display Warden. */
static void StartChanging(void)
{
    ForgetHandMade();
    g_changing = TRUE;
    g_auto = FALSE;
    KillTimer(g_wnd, TIMER_DEBOUNCE);
    Log(L"Paused while the screens are changed.");
    UpdateTip();
}

static void EndChanging(void)
{
    if (!g_changing) return;
    g_changing = FALSE;
    g_auto = RegGetDword(L"AutoRestore", 1) != 0;
    Log(L"Pause for changes ended.");
    UpdateTip();
}

/* Keep my change: set the layout the user had made once more, and save it. */
static void KeepChange(void)
{
    static wchar_t desc[512];
    if (!g_undone) return;
    DwLayout mine = g_handMade;
    g_undone = FALSE;                  /* mine owns it now */
    Log(L"Keeping the change made by hand.");
    DwApplyResult r = dw_apply(&mine);
    Log(L"  SetDisplayConfig: full %ld, topology %ld, retry %ld -> status %d", r.full, r.topology, r.retry, (int)r.status);
    dw_free(&mine);
    if (r.status == DW_APPLY_OK && SaveCurrent()) {
        dw_describe(&g_saved, dw_text(S_MIRRORED), desc, 512);
        Notify(UI_MOOD_OK, dw_text(S_SAVED_TITLE), desc, TRUE);
    } else {
        StartChanging();
        Notify(UI_MOOD_WARN, dw_text(S_CHANGE_HEAD), dw_text(S_KEEP_FAILED), TRUE);
    }
}

static void Check(BOOL manual)
{
    static wchar_t available[SIG_LEN], missing[512], now[SIG_LEN], want[SIG_LEN], msg[768], desc[512];
    if (!g_haveSaved) {
        if (manual) Notify(UI_MOOD_INFO, dw_text(S_TIP_NONE), dw_text(S_NONE_SAVED_HINT), TRUE);
        return;
    }
    if (!manual && !g_auto) return;

    DwLayout all;
    if (!dw_query(&all, QDC_ALL_PATHS)) return;
    dw_available(&all, available, SIG_LEN);
    dw_free(&all);
    if (wcscmp(available, g_lastAvailable) != 0) {    /* other screens plugged in: a new chance */
        BOOL first = g_lastAvailable[0] == 0;          /* the first look since the start is no event */
        wcsncpy(g_lastAvailable, available, SIG_LEN - 1);
        g_tries = 0;
        if (!first) ScreenEvent();
    }
    if (!dw_all_available(&g_saved, available, missing, 512)) {
        if (manual) {
            _snwprintf(msg, 768, dw_text(S_MISSING_FMT), missing);
            msg[767] = 0;
            Notify(UI_MOOD_INFO, dw_text(S_STATE_WAIT_HEAD), msg, TRUE);
        }
        return;
    }

    DwLayout active;
    if (!dw_query(&active, QDC_ONLY_ACTIVE_PATHS)) return;
    dw_signature(&active, now, SIG_LEN);
    dw_signature(&g_saved, want, SIG_LEN);
    if (wcscmp(now, want) == 0) {
        dw_free(&active);
        g_tries = 0;
        g_failed = FALSE;
        g_screenEvent = FALSE;
        g_sinceStart = FALSE;
        g_gameLogged = FALSE;
        if (manual) Notify(UI_MOOD_OK, dw_text(S_STATE_OK_HEAD), dw_text(S_ALREADY), TRUE);
        return;
    }
    if (!manual && (g_tries >= MAX_TRIES || FullScreenGame())) {
        if (g_tries < MAX_TRIES && !g_gameLogged) {
            Log(L"Layout differs, but a program runs in exclusive full screen: waiting until it ends.");
            g_gameLogged = TRUE;
        }
        dw_free(&active);
        return;
    }
    g_gameLogged = FALSE;

    BOOL byHand = !manual && !g_screenEvent;
    g_tries++;
    Log(L"Layout differs (attempt %d%s).", g_tries, !byHand ? L"" :
        g_sinceStart ? L", found at the start" : L", changed while all screens were on");
    Log(L"  is:        %s", now);
    Log(L"  should be: %s", want);
    DwApplyResult r = dw_apply(&g_saved);
    Log(L"  SetDisplayConfig: full %ld, topology %ld, retry %ld -> status %d", r.full, r.topology, r.retry, (int)r.status);
    if (byHand && (r.status == DW_APPLY_OK || r.status == DW_APPLY_TOPOLOGY_ONLY)) {
        /* probably on purpose: say so, and offer to keep it (the window, or a click on the notification) */
        g_failed = FALSE;
        ForgetHandMade();
        g_handMade = active;           /* g_handMade owns it now */
        g_undone = TRUE;
        g_undoneAtStart = g_sinceStart;
        g_sinceStart = FALSE;
        Log(L"  Put back; the window offers to keep the change or to pause.");
        if (win_visible()) Refresh();
        else if (g_notify)
            Balloon(UI_MOOD_INFO, dw_text(g_undoneAtStart ? S_UNDONE_START : S_UNDONE_HEAD), dw_text(S_UNDONE_NOTE));
        return;
    }
    dw_free(&active);
    switch (r.status) {
    case DW_APPLY_OK:
        g_failed = FALSE;
        dw_describe(&g_saved, dw_text(S_MIRRORED), desc, 512);
        Notify(UI_MOOD_OK, dw_text(S_RESTORED), desc, manual);
        break;
    case DW_APPLY_TOPOLOGY_ONLY:
        g_failed = FALSE;
        if (manual || g_tries >= MAX_TRIES) Notify(UI_MOOD_WARN, dw_text(S_NOTE_PARTLY), dw_text(S_TOPO_ONLY), TRUE);
        break;
    case DW_APPLY_NO_ADAPTER:
        Log(L"  A graphics card of the saved layout is not there. Save the layout again.");
        /* fall through */
    default:
        if (manual || g_tries >= MAX_TRIES) {
            g_failed = TRUE;
            Notify(UI_MOOD_BAD, dw_text(S_STATE_FAILED_HEAD), dw_text(S_RESTORE_FAILED), TRUE);
        }
        break;
    }
}

static void Kick(void) { SetTimer(g_wnd, TIMER_DEBOUNCE, DEBOUNCE_MS, NULL); }

static void ShowMenu(int x, int y)
{
    static wchar_t info[640], desc[512];
    HMENU m = CreatePopupMenu();
    if (g_haveSaved) {
        dw_describe(&g_saved, dw_text(S_MIRRORED), desc, 512);
        _snwprintf(info, 640, dw_text(S_MENU_SAVED_FMT), desc);
        info[639] = 0;
    } else {
        wcsncpy(info, dw_text(S_TIP_NONE), 639);
    }
    AppendMenuW(m, MF_STRING, ID_OPEN, dw_text(S_MENU_OPEN));
    SetMenuDefaultItem(m, ID_OPEN, FALSE);   /* bold: what a click on the icon does */
    AppendMenuW(m, MF_SEPARATOR, 0, NULL);
    AppendMenuW(m, MF_STRING | MF_GRAYED, ID_INFO, info);
    AppendMenuW(m, MF_SEPARATOR, 0, NULL);
    AppendMenuW(m, MF_STRING, ID_SAVE, dw_text(S_MENU_SAVE));
    AppendMenuW(m, MF_STRING | (g_haveSaved ? 0 : MF_GRAYED), ID_RESTORE, dw_text(S_MENU_RESTORE));
    AppendMenuW(m, MF_SEPARATOR, 0, NULL);
    AppendMenuW(m, MF_STRING | (g_auto ? MF_CHECKED : 0), ID_AUTO, dw_text(S_MENU_AUTO));
    AppendMenuW(m, MF_STRING | (g_notify ? MF_CHECKED : 0), ID_NOTIFY, dw_text(S_MENU_NOTIFY));
    AppendMenuW(m, MF_STRING | (StartupEnabled() ? MF_CHECKED : 0), ID_STARTUP, dw_text(S_MENU_STARTUP));
    AppendMenuW(m, MF_SEPARATOR, 0, NULL);
    AppendMenuW(m, MF_STRING, ID_LOG, dw_text(S_MENU_LOG));
    AppendMenuW(m, MF_STRING, ID_FOLDER, dw_text(S_MENU_FOLDER));
    AppendMenuW(m, MF_SEPARATOR, 0, NULL);
    AppendMenuW(m, MF_STRING, ID_EXIT, dw_text(S_MENU_EXIT));
    SetForegroundWindow(g_wnd);
    TrackPopupMenu(m, TPM_RIGHTBUTTON | TPM_BOTTOMALIGN, x, y, 0, g_wnd, NULL);
    PostMessageW(g_wnd, WM_NULL, 0, 0);
    DestroyMenu(m);
}

static void SetLanguage(int index)
{
    if (index < 0 || index >= dw_language_count) return;
    dw_set_language(dw_languages[index].code);
    RegSetLanguage(dw_languages[index].code);
    ui_set_language(dw_language_code());
    Log(L"Language: %S", dw_language_code());
    UpdateTip();
    win_relabel();
    Refresh();
}

static LRESULT CALLBACK WndProc(HWND h, UINT msg, WPARAM wp, LPARAM lp)
{
    if (g_msgTaskbarCreated && msg == g_msgTaskbarCreated) { AddTray(); return 0; }   /* Explorer restarted */
    switch (msg) {
    case WM_DISPLAYCHANGE:
        Log(L"Event: display changed (%dx%d)", LOWORD(lp), HIWORD(lp));
        Kick();
        Refresh();
        return 0;
    case WM_DEVICECHANGE:
        /* a monitor came or went (only monitors were asked for; USB sticks and the like are volumes) */
        if ((wp == DBT_DEVICEARRIVAL || wp == DBT_DEVICEREMOVECOMPLETE) && lp &&
            ((const DEV_BROADCAST_HDR *)lp)->dbch_devicetype == DBT_DEVTYP_DEVICEINTERFACE)
            ScreenEvent();
        if (wp == DBT_DEVNODES_CHANGED || wp == DBT_DEVICEARRIVAL || wp == DBT_DEVICEREMOVECOMPLETE) Kick();
        return TRUE;
    case WM_POWERBROADCAST:
        if (wp == PBT_APMRESUMEAUTOMATIC || wp == PBT_APMRESUMESUSPEND) { ScreenEvent(); Kick(); }
        return TRUE;
    case WM_WTSSESSION_CHANGE:
        ScreenEvent();
        Kick();
        return 0;
    case WM_TIMER:
        if (wp == TIMER_DEBOUNCE) KillTimer(h, TIMER_DEBOUNCE);
        Check(FALSE);
        Refresh();
        return 0;
    case WM_TRAY:
        /* with NOTIFYICON_VERSION_4 the event is in LOWORD(lp) and the position in wp */
        switch (LOWORD(lp)) {
        case NIN_SELECT:          /* a click */
        case NIN_KEYSELECT:       /* Enter or Space on the icon */
        case NIN_BALLOONUSERCLICK:   /* a click on one of its notifications */
            OpenWindow();
            break;
        case WM_CONTEXTMENU:      /* right click, Shift+F10, menu key */
            ShowMenu((short)LOWORD(wp), (short)HIWORD(wp));
            break;
        case WM_LBUTTONDBLCLK:    /* as before: a double click restores at once */
            ForgetHandMade();
            EndChanging();
            g_tries = 0;
            Check(TRUE);
            Refresh();
            break;
        }
        return 0;
    case WM_DW_OPEN:              /* the program was started a second time */
        OpenWindow();
        return 0;
    case WM_DW_LANGUAGE:
        SetLanguage((int)wp);
        return 0;
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case ID_OPEN: OpenWindow(); break;
        case ID_SAVE:              /* also Save new layout at the end of a pause for changes */
            if (SaveCurrent()) {
                static wchar_t desc[512];
                ForgetHandMade();
                EndChanging();
                dw_describe(&g_saved, dw_text(S_MIRRORED), desc, 512);
                Notify(UI_MOOD_OK, dw_text(S_SAVED_TITLE), desc, TRUE);
            } else {
                Notify(UI_MOOD_BAD, dw_text(S_NOTE_NOT_SAVED), dw_text(S_SAVE_FAILED), TRUE);
            }
            break;
        case ID_RESTORE: ForgetHandMade(); EndChanging(); g_tries = 0; Check(TRUE); break;
        case ID_AUTO:              /* switched by hand: a pause for changes is over, and so is the start */
            g_changing = FALSE;
            g_sinceStart = FALSE;
            g_auto = !g_auto; RegSetDword(L"AutoRestore", g_auto); UpdateTip(); if (g_auto) Kick();
            break;
        case ID_KEEP: KeepChange(); break;
        case ID_PAUSE: StartChanging(); break;
        case ID_CANCEL_CHANGE: EndChanging(); g_tries = 0; Check(TRUE); break;
        case ID_NOTIFY: g_notify = !g_notify; RegSetDword(L"Notifications", g_notify); break;
        case ID_STARTUP: SetStartup(!StartupEnabled()); break;
        case ID_LOG: ShellExecuteW(NULL, L"open", g_logFile, NULL, NULL, SW_SHOWNORMAL); break;
        case ID_FOLDER: ShellExecuteW(NULL, L"open", g_dir, NULL, NULL, SW_SHOWNORMAL); break;
        case ID_EXIT: DestroyWindow(h); break;
        case ID_HIDDEN:
            ForgetHandMade();      /* closed without keeping the change: it stays undone */
            /* the first time the window goes away: say where the program is now */
            if (!RegGetDword(L"HideHintShown", 0)) {
                RegSetDword(L"HideHintShown", 1);
                Notify(UI_MOOD_INFO, APP_NAME, dw_text(S_WIN_HIDDEN), TRUE);
            }
            break;
        }
        Refresh();
        return 0;
    case WM_DESTROY:
        win_destroy();
        Shell_NotifyIconW(NIM_DELETE, &g_nid);
        if (g_devNotify) UnregisterDeviceNotification(g_devNotify);
        Log(L"Stopped.");
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

/* ---- start ------------------------------------------------------------------------------------ */
static void InitPaths(void)
{
    wchar_t appdata[MAX_PATH];
    if (SHGetFolderPathW(NULL, CSIDL_APPDATA, NULL, 0, appdata) != S_OK) GetTempPathW(MAX_PATH, appdata);
    _snwprintf(g_dir, MAX_PATH, L"%s\\%s", appdata, APP_KEY);
    g_dir[MAX_PATH - 1] = 0;
    CreateDirectoryW(g_dir, NULL);
    _snwprintf(g_layoutFile, MAX_PATH, L"%s\\layout.dat", g_dir);
    _snwprintf(g_logFile, MAX_PATH, L"%s\\log.txt", g_dir);
    g_layoutFile[MAX_PATH - 1] = 0;
    g_logFile[MAX_PATH - 1] = 0;
}

static const wchar_t *Arg(const wchar_t *cmd, const wchar_t *name)
{
    const wchar_t *p = cmd ? wcsstr(cmd, name) : NULL;
    return p ? p + wcslen(name) : NULL;
}

typedef BOOL (WINAPI *WtsRegisterFn)(HWND, DWORD);

int WINAPI wWinMain(HINSTANCE inst, HINSTANCE prev, LPWSTR cmd, int show)
{
    (void)prev; (void)show;
    /* load Windows DLLs only from System32, never from the folder the exe was downloaded to */
    SetDefaultDllDirectories(LOAD_LIBRARY_SEARCH_SYSTEM32);
    g_inst = inst;

    /* the language: --lang wins, then the one chosen in the window, then the one of Windows */
    char lang[16] = "";
    const wchar_t *l = Arg(cmd, L"--lang ");
    if (l) for (int i = 0; i < 15 && l[i] && l[i] != L' '; i++) lang[i] = (char)l[i];
    else RegGetLanguage(lang, sizeof(lang));
    dw_set_language(lang);
    BOOL autostart = Arg(cmd, L"--autostart") != NULL;

    InitPaths();
    g_haveSaved = ReadLayoutFile(&g_saved);

    /* command line, for shortcuts and scripts */
    if (Arg(cmd, L"--save")) return SaveCurrent() ? 0 : 1;
    if (Arg(cmd, L"--restore")) {
        if (!g_haveSaved) return 2;
        DwApplyResult r = dw_apply(&g_saved);
        Log(L"--restore: full %ld, topology %ld, retry %ld -> status %d", r.full, r.topology, r.retry, (int)r.status);
        return r.status == DW_APPLY_OK ? 0 : 1;
    }

    HANDLE mutex = CreateMutexW(NULL, TRUE, L"Local\\" APP_KEY L"_instance");
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        /* already running: open its window instead (from autostart: nothing to do) */
        HWND other = FindWindowW(APP_KEY L"_window", NULL);
        if (other) {
            if (!autostart) {
                AllowSetForegroundWindow(ASFW_ANY);
                PostMessageW(other, WM_DW_OPEN, 0, 0);
            }
        } else if (!autostart) {
            MessageBoxW(NULL, dw_text(S_RUNNING), APP_NAME, MB_ICONINFORMATION);
        }
        return 0;
    }

    g_auto = RegGetDword(L"AutoRestore", 1) != 0;
    g_notify = RegGetDword(L"Notifications", 1) != 0;
    if (StartupEnabled()) SetStartup(TRUE);   /* keep the path right if the exe was moved */

    WNDCLASSEXW wc;
    memset(&wc, 0, sizeof(wc));
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = WndProc;
    wc.hInstance = inst;
    wc.lpszClassName = APP_KEY L"_window";
    wc.hIcon = LoadIconW(inst, MAKEINTRESOURCEW(1));
    RegisterClassExW(&wc);
    /* an invisible top-level window: only those get WM_DISPLAYCHANGE */
    g_wnd = CreateWindowExW(WS_EX_TOOLWINDOW, wc.lpszClassName, APP_NAME, WS_POPUP, 0, 0, 0, 0, NULL, NULL, inst, NULL);
    g_msgTaskbarCreated = RegisterWindowMessageW(L"TaskbarCreated");

    /* monitors coming and going */
    DEV_BROADCAST_DEVICEINTERFACE_W filter;
    memset(&filter, 0, sizeof(filter));
    filter.dbcc_size = sizeof(filter);
    filter.dbcc_devicetype = DBT_DEVTYP_DEVICEINTERFACE;
    static const GUID GUID_MONITOR = { 0xE6F07B5F, 0xEE97, 0x4A90, { 0xB0, 0x76, 0x33, 0xF5, 0x7B, 0xF4, 0xEA, 0xA7 } };
    filter.dbcc_classguid = GUID_MONITOR;
    g_devNotify = RegisterDeviceNotificationW(g_wnd, &filter, DEVICE_NOTIFY_WINDOW_HANDLE);

    /* unlocking the PC: screens often come back then */
    HMODULE wts = LoadLibraryExW(L"wtsapi32.dll", NULL, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (wts) {
        WtsRegisterFn reg = (WtsRegisterFn)(void (*)(void))GetProcAddress(wts, "WTSRegisterSessionNotification");
        if (reg) reg(g_wnd, 0 /* NOTIFY_FOR_THIS_SESSION */);
    }

    AddTray();
    SetTimer(g_wnd, TIMER_POLL, POLL_MS, NULL);
    Log(L"Started %s (language %S%s). Layout saved: %s, automatic: %s", DW_VERSION_W, dw_language_code(),
        autostart ? L", autostart" : L"", g_haveSaved ? L"yes" : L"no", g_auto ? L"on" : L"off");

    /* started by hand: show the window; started with Windows: quietly into the tray */
    if (!autostart) OpenWindow();
    else if (!g_haveSaved) Notify(UI_MOOD_INFO, APP_NAME, dw_text(S_WELCOME), TRUE);
    if (g_haveSaved) Kick();

    MSG m;
    while (GetMessageW(&m, NULL, 0, 0) > 0) {
        if (win_dialog_message(&m)) continue;
        TranslateMessage(&m);
        DispatchMessageW(&m);
    }
    if (mutex) { ReleaseMutex(mutex); CloseHandle(mutex); }
    return 0;
}

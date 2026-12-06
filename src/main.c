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

enum { ID_INFO = 100, ID_SAVE, ID_RESTORE, ID_AUTO, ID_NOTIFY, ID_STARTUP, ID_LOG, ID_FOLDER, ID_EXIT };

static HINSTANCE g_inst;
static HWND g_wnd;
static NOTIFYICONDATAW g_nid;
static UINT g_msgTaskbarCreated;
static HDEVNOTIFY g_devNotify;
static wchar_t g_dir[MAX_PATH], g_layoutFile[MAX_PATH], g_logFile[MAX_PATH];
static BOOL g_auto = TRUE, g_notify = TRUE;
static int g_tries;
static wchar_t g_lastAvailable[SIG_LEN];
static DwLayout g_saved;
static BOOL g_haveSaved;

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
        wchar_t exe[MAX_PATH], cmd[MAX_PATH + 4];
        DWORD n = GetModuleFileNameW(NULL, exe, MAX_PATH);
        if (n > 0 && n < MAX_PATH) {
            _snwprintf(cmd, MAX_PATH + 4, L"\"%s\"", exe);
            cmd[MAX_PATH + 3] = 0;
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

/* ---- tray ------------------------------------------------------------------------------------- */
static void Balloon(const wchar_t *title, const wchar_t *text, BOOL always)
{
    if (!g_notify && !always) return;
    g_nid.uFlags = NIF_INFO;
    wcsncpy(g_nid.szInfoTitle, title, 63);
    g_nid.szInfoTitle[63] = 0;
    wcsncpy(g_nid.szInfo, text, 255);
    g_nid.szInfo[255] = 0;
    g_nid.dwInfoFlags = NIIF_INFO;
    Shell_NotifyIconW(NIM_MODIFY, &g_nid);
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
    static wchar_t sig[SIG_LEN], desc[512];
    dw_signature(&g_saved, sig, SIG_LEN);
    dw_describe(&g_saved, L"(mirrored)", desc, 512);
    Log(L"Layout saved: %s", desc);
    Log(L"  signature: %s", sig);
    UpdateTip();
    return TRUE;
}

static void Check(BOOL manual)
{
    static wchar_t available[SIG_LEN], missing[512], now[SIG_LEN], want[SIG_LEN], msg[768];
    if (!g_haveSaved) {
        if (manual) Balloon(APP_NAME, dw_text(S_NONE_SAVED_HINT), TRUE);
        return;
    }
    if (!manual && !g_auto) return;

    DwLayout all;
    if (!dw_query(&all, QDC_ALL_PATHS)) return;
    dw_available(&all, available, SIG_LEN);
    dw_free(&all);
    if (wcscmp(available, g_lastAvailable) != 0) {    /* other screens plugged in: a new chance */
        wcsncpy(g_lastAvailable, available, SIG_LEN - 1);
        g_tries = 0;
    }
    if (!dw_all_available(&g_saved, available, missing, 512)) {
        if (manual) {
            _snwprintf(msg, 768, dw_text(S_MISSING_FMT), missing);
            msg[767] = 0;
            Balloon(APP_NAME, msg, TRUE);
        }
        return;
    }

    DwLayout active;
    if (!dw_query(&active, QDC_ONLY_ACTIVE_PATHS)) return;
    dw_signature(&active, now, SIG_LEN);
    dw_free(&active);
    dw_signature(&g_saved, want, SIG_LEN);
    if (wcscmp(now, want) == 0) {
        g_tries = 0;
        if (manual) Balloon(APP_NAME, dw_text(S_ALREADY), TRUE);
        return;
    }
    if (!manual && g_tries >= MAX_TRIES) return;

    g_tries++;
    Log(L"Layout differs (attempt %d).", g_tries);
    Log(L"  is:        %s", now);
    Log(L"  should be: %s", want);
    DwApplyResult r = dw_apply(&g_saved);
    Log(L"  SetDisplayConfig: full %ld, topology %ld, retry %ld -> status %d", r.full, r.topology, r.retry, (int)r.status);
    switch (r.status) {
    case DW_APPLY_OK:
        Balloon(APP_NAME, dw_text(S_RESTORED), manual);
        break;
    case DW_APPLY_TOPOLOGY_ONLY:
        Balloon(APP_NAME, dw_text(S_TOPO_ONLY), manual || g_tries >= MAX_TRIES);
        break;
    case DW_APPLY_NO_ADAPTER:
        Log(L"  A graphics card of the saved layout is not there. Save the layout again.");
        /* fall through */
    default:
        if (manual || g_tries >= MAX_TRIES) Balloon(APP_NAME, dw_text(S_RESTORE_FAILED), TRUE);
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

static LRESULT CALLBACK WndProc(HWND h, UINT msg, WPARAM wp, LPARAM lp)
{
    if (g_msgTaskbarCreated && msg == g_msgTaskbarCreated) { AddTray(); return 0; }   /* Explorer restarted */
    switch (msg) {
    case WM_DISPLAYCHANGE:
        Log(L"Event: display changed (%dx%d)", LOWORD(lp), HIWORD(lp));
        Kick();
        return 0;
    case WM_DEVICECHANGE:
        if (wp == DBT_DEVNODES_CHANGED || wp == DBT_DEVICEARRIVAL || wp == DBT_DEVICEREMOVECOMPLETE) Kick();
        return TRUE;
    case WM_POWERBROADCAST:
        if (wp == PBT_APMRESUMEAUTOMATIC || wp == PBT_APMRESUMESUSPEND) Kick();
        return TRUE;
    case WM_WTSSESSION_CHANGE:
        Kick();
        return 0;
    case WM_TIMER:
        if (wp == TIMER_DEBOUNCE) KillTimer(h, TIMER_DEBOUNCE);
        Check(FALSE);
        return 0;
    case WM_TRAY:
        /* with NOTIFYICON_VERSION_4 the event is in LOWORD(lp) and the position in wp */
        switch (LOWORD(lp)) {
        case WM_CONTEXTMENU:
        case NIN_KEYSELECT:
            ShowMenu((short)LOWORD(wp), (short)HIWORD(wp));
            break;
        case WM_LBUTTONDBLCLK:
            g_tries = 0;
            Check(TRUE);
            break;
        }
        return 0;
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case ID_SAVE:
            if (SaveCurrent()) {
                static wchar_t desc[512];
                dw_describe(&g_saved, dw_text(S_MIRRORED), desc, 512);
                Balloon(dw_text(S_SAVED_TITLE), desc, TRUE);
            } else {
                Balloon(APP_NAME, dw_text(S_SAVE_FAILED), TRUE);
            }
            break;
        case ID_RESTORE: g_tries = 0; Check(TRUE); break;
        case ID_AUTO: g_auto = !g_auto; RegSetDword(L"AutoRestore", g_auto); UpdateTip(); if (g_auto) Kick(); break;
        case ID_NOTIFY: g_notify = !g_notify; RegSetDword(L"Notifications", g_notify); break;
        case ID_STARTUP: SetStartup(!StartupEnabled()); break;
        case ID_LOG: ShellExecuteW(NULL, L"open", g_logFile, NULL, NULL, SW_SHOWNORMAL); break;
        case ID_FOLDER: ShellExecuteW(NULL, L"open", g_dir, NULL, NULL, SW_SHOWNORMAL); break;
        case ID_EXIT: DestroyWindow(h); break;
        }
        return 0;
    case WM_DESTROY:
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

    char lang[8] = "";
    const wchar_t *l = Arg(cmd, L"--lang ");
    if (l) for (int i = 0; i < 7 && l[i] && l[i] != L' '; i++) lang[i] = (char)l[i];
    dw_set_language(lang);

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
        MessageBoxW(NULL, dw_text(S_RUNNING), APP_NAME, MB_ICONINFORMATION);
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
    Log(L"Started %s (language %S). Layout saved: %s, automatic: %s", DW_VERSION_W, dw_language_code(),
        g_haveSaved ? L"yes" : L"no", g_auto ? L"on" : L"off");

    if (!g_haveSaved) Balloon(APP_NAME, dw_text(S_WELCOME), TRUE);
    else Kick();

    MSG m;
    while (GetMessageW(&m, NULL, 0, 0) > 0) {
        TranslateMessage(&m);
        DispatchMessageW(&m);
    }
    if (mutex) { ReleaseMutex(mutex); CloseHandle(mutex); }
    return 0;
}

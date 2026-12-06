/* Display Warden - the setup and the uninstaller. See setup.h. */
#define COBJMACROS
#include <windows.h>
#include <objbase.h>
#include <shellapi.h>
#include <shlobj.h>
#include <shobjidl.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#include <wctype.h>

#include "setup.h"
#include "strings.h"
#include "ui.h"
#include "version.h"

#define APP_NAME     L"Display Warden"
#define APP_KEY      L"DisplayWarden"
#define APP_EXE      L"DisplayWarden.exe"
#define UNINST_EXE   L"uninstall.exe"
#define RUN_KEY      L"Software\\Microsoft\\Windows\\CurrentVersion\\Run"
#define UNINST_KEY   L"Software\\Microsoft\\Windows\\CurrentVersion\\Uninstall\\" APP_KEY
#define TRAY_CLASS   APP_KEY L"_window"
#define URL          L"https://github.com/Rheinwolf/display-warden"
#define URL_SHOWN    L"github.com/Rheinwolf/display-warden"
#define RES_APP      100      /* RCDATA: the program itself, see res/setup.rc */

/* the layout at 100 %, as in the window of the program */
#define SETUP_W   720
#define SETUP_H   600
#define HEADER    214
#define STEPS_Y   238
#define PATH_Y    264
#define PATH_H    76
#define OPT_Y     352
#define OPT_H     48
#define STATUS_Y  414
#define FOOT      512
#define BTN_Y     526
#define BTN_H     52

#define WM_JOB_STEP (WM_APP + 10)   /* wParam: step */
#define WM_JOB_DONE (WM_APP + 11)   /* wParam: Windows error code, 0 = done */
#define TIMER_SPIN  6

typedef enum {
    ST_READY, ST_SAME, ST_OLDER, ST_NEWER, ST_BADDIR, ST_BUSY, ST_DONE, ST_FAILED,
    ST_CONFIRM, ST_REMOVING, ST_REMOVED
} State;

enum { C_LANG = 1001, C_MIN, C_CLOSE, C_LINK, C_CHANGE, C_STARTUP, C_MENU, C_DESKTOP, C_PURGE, C_REMOVE,
       C_PRIMARY, C_CANCEL, C_PATH, C_STATUS };

typedef struct {
    wchar_t dir[MAX_PATH];
    BOOL startup, menu, desktop, purge;
    char lang[16];             /* written to the settings when set (chosen in the setup) */
    HWND progress;             /* gets WM_JOB_STEP, or NULL */
} Job;

static struct {
    HWND w;
    UiCanvas scene;
    State state;
    BOOL uninstall;            /* started as the uninstaller */
    BOOL existing;             /* an installation was found */
    wchar_t existingVersion[32];
    BOOL hadStartup, hadMenu, hadDesktop;   /* what it has; an update keeps that */
    wchar_t dir[MAX_PATH];
    wchar_t error[512];
    int step, spin;
    float shown;               /* the progress bar as drawn, catching up with the steps */
    BOOL langChosen;
    int linkY, changeW, removeW, primaryW, cancelW;
    HWND lang, min, close, link, change, sw[3], purge, remove, primary, cancel, path, status;
    HICON bigIcon, smallIcon;
    Job job;
} g;

/* ---- small helpers ----------------------------------------------------------------------------- */
static void join(wchar_t *out, const wchar_t *dir, const wchar_t *name)
{
    _snwprintf(out, MAX_PATH, L"%ls\\%ls", dir, name);
    out[MAX_PATH - 1] = 0;
}

static void version_parts(const wchar_t *v, int out[3])
{
    out[0] = out[1] = out[2] = 0;
    swscanf(v, L"%d.%d.%d", &out[0], &out[1], &out[2]);
}

static int compare_versions(const wchar_t *a, const wchar_t *b)
{
    int x[3], y[3];
    version_parts(a, x);
    version_parts(b, y);
    for (int i = 0; i < 3; i++)
        if (x[i] != y[i]) return x[i] < y[i] ? -1 : 1;
    return 0;
}

static BOOL reg_string(HKEY root, const wchar_t *key, const wchar_t *name, wchar_t *out, DWORD cap)
{
    DWORD size = cap * sizeof(wchar_t);
    out[0] = 0;
    if (RegGetValueW(root, key, name, RRF_RT_REG_SZ, NULL, out, &size) != ERROR_SUCCESS) { out[0] = 0; return FALSE; }
    out[cap - 1] = 0;
    return TRUE;
}

static LONG reg_set_string(HKEY k, const wchar_t *name, const wchar_t *v)
{
    return RegSetValueExW(k, name, 0, REG_SZ, (const BYTE *)v, (DWORD)((wcslen(v) + 1) * sizeof(wchar_t)));
}

#ifndef DW_PREVIEW
static BOOL file_exists(const wchar_t *p)
{
    DWORD a = GetFileAttributesW(p);
    return a != INVALID_FILE_ATTRIBUTES && !(a & FILE_ATTRIBUTE_DIRECTORY);
}
#endif

/* A plain folder on a drive with a letter: "C:\...", no "..", no variables, no odd characters. */
static BOOL plain_path(const wchar_t *p)
{
    size_t n = wcslen(p);
    if (n < 3 || n > MAX_PATH - 40) return FALSE;
    if (!iswalpha(p[0]) || p[1] != L':' || p[2] != L'\\') return FALSE;
    if (wcsstr(p, L"..") || wcsstr(p, L"\\\\")) return FALSE;
    for (size_t i = 0; i < n; i++) {
        wchar_t c = p[i];
        if (c < 32 || wcschr(L"<>\"|?*%/", c) || (c == L':' && i != 1)) return FALSE;
    }
    wchar_t root[4] = { p[0], L':', L'\\', 0 };
    UINT type = GetDriveTypeW(root);
    return type == DRIVE_FIXED || type == DRIVE_REMOVABLE;
}

/* "<picked>\Display Warden", unless the picked folder already is one called like that */
static void install_dir_from(const wchar_t *picked, wchar_t *out)
{
    wchar_t p[MAX_PATH];
    wcsncpy(p, picked, MAX_PATH - 1);
    p[MAX_PATH - 1] = 0;
    size_t n = wcslen(p);
    while (n > 3 && p[n - 1] == L'\\') p[--n] = 0;
    const wchar_t *last = wcsrchr(p, L'\\');
    if (last && _wcsicmp(last + 1, APP_NAME) == 0) wcscpy(out, p);
    else if (n == 3) _snwprintf(out, MAX_PATH, L"%ls%ls", p, APP_NAME);
    else _snwprintf(out, MAX_PATH, L"%ls\\%ls", p, APP_NAME);
    out[MAX_PATH - 1] = 0;
}

#ifndef DW_PREVIEW   /* the pictures use a made-up installation */
static void default_dir(wchar_t *out)
{
    wchar_t base[MAX_PATH];
    if (SHGetFolderPathW(NULL, CSIDL_LOCAL_APPDATA, NULL, 0, base) != S_OK) base[0] = 0;
    _snwprintf(out, MAX_PATH, L"%ls\\Programs\\%ls", base, APP_NAME);
    out[MAX_PATH - 1] = 0;
}

static BOOL shortcut_exists(int folder)
{
    wchar_t base[MAX_PATH], lnk[MAX_PATH];
    if (SHGetFolderPathW(NULL, folder, NULL, 0, base) != S_OK) return FALSE;
    join(lnk, base, APP_NAME L".lnk");
    return file_exists(lnk);
}

static void find_existing(void)
{
    wchar_t dir[MAX_PATH], exe[MAX_PATH], run[MAX_PATH + 40];
    g.existing = FALSE;
    g.existingVersion[0] = 0;
    if (reg_string(HKEY_CURRENT_USER, UNINST_KEY, L"InstallLocation", dir, MAX_PATH) && plain_path(dir)) {
        join(exe, dir, APP_EXE);
        wcscpy(g.dir, dir);
        if (file_exists(exe)) {
            g.existing = TRUE;
            reg_string(HKEY_CURRENT_USER, UNINST_KEY, L"DisplayVersion", g.existingVersion, 32);
            /* an update keeps what the user chose back then (up to 0.2.0 it went back to the defaults) */
            g.hadStartup = reg_string(HKEY_CURRENT_USER, RUN_KEY, APP_KEY, run, MAX_PATH + 40);
            g.hadMenu = shortcut_exists(CSIDL_PROGRAMS);
            g.hadDesktop = shortcut_exists(CSIDL_DESKTOPDIRECTORY);
        }
        return;
    }
    default_dir(g.dir);
}
#endif

static void system_message(DWORD code, wchar_t *out, size_t cap)
{
    wchar_t text[400];
    /* in the language of the setup if Windows has it, otherwise in the one of Windows */
    DWORD flags = FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS;
    DWORD lang = MAKELANGID(dw_languages[dw_language_index()].langId, SUBLANG_DEFAULT);
    DWORD n = FormatMessageW(flags, NULL, code, lang, text, 400, NULL);
    if (!n) n = FormatMessageW(flags, NULL, code, 0, text, 400, NULL);
    while (n && (text[n - 1] == L'\r' || text[n - 1] == L'\n' || text[n - 1] == L' ')) text[--n] = 0;
    if (!n) _snwprintf(text, 400, L"error %lu", code);
    text[399] = 0;
    _snwprintf(out, cap, dw_text(S_SETUP_FAILED_FMT), text);
    out[cap - 1] = 0;
}

/* ---- the work ---------------------------------------------------------------------------------- */
static void report(const Job *j, int step)
{
    if (j->progress) {
        PostMessageW(j->progress, WM_JOB_STEP, (WPARAM)step, 0);
        Sleep(250);   /* long enough to read what is happening; the work itself takes milliseconds */
    }
}

/* Closes a running Display Warden (it saves nothing on exit, so this loses nothing). */
static BOOL stop_running(void)
{
    HWND w = FindWindowW(TRAY_CLASS, NULL);
    if (!w) return TRUE;
    DWORD pid = 0;
    GetWindowThreadProcessId(w, &pid);
    HANDLE p = pid ? OpenProcess(SYNCHRONIZE, FALSE, pid) : NULL;
    PostMessageW(w, WM_CLOSE, 0, 0);
    BOOL ok;
    if (p) {
        ok = WaitForSingleObject(p, 8000) == WAIT_OBJECT_0;
        CloseHandle(p);
    } else {
        for (int i = 0; i < 80 && FindWindowW(TRAY_CLASS, NULL); i++) Sleep(100);
        ok = FindWindowW(TRAY_CLASS, NULL) == NULL;
    }
    return ok;
}

static DWORD write_program(const wchar_t *dir)
{
    wchar_t target[MAX_PATH], tmp[MAX_PATH];
    HRSRC r = FindResourceW(NULL, MAKEINTRESOURCEW(RES_APP), MAKEINTRESOURCEW(10) /* RT_RCDATA */);
    HGLOBAL h = r ? LoadResource(NULL, r) : NULL;
    const void *data = h ? LockResource(h) : NULL;
    DWORD size = r ? SizeofResource(NULL, r) : 0;
    if (!data || !size) return ERROR_RESOURCE_DATA_NOT_FOUND;
    join(target, dir, APP_EXE);
    join(tmp, dir, APP_EXE L".new");
    HANDLE f = CreateFileW(tmp, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (f == INVALID_HANDLE_VALUE) return GetLastError();
    DWORD written = 0, err = 0;
    if (!WriteFile(f, data, size, &written, NULL) || written != size) err = GetLastError() ? GetLastError() : ERROR_WRITE_FAULT;
    CloseHandle(f);
    if (!err && !MoveFileExW(tmp, target, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) err = GetLastError();
    if (err) DeleteFileW(tmp);
    return err;
}

static DWORD copy_uninstaller(const wchar_t *dir)
{
    wchar_t self[MAX_PATH], target[MAX_PATH];
    DWORD n = GetModuleFileNameW(NULL, self, MAX_PATH);
    if (!n || n >= MAX_PATH) return ERROR_BAD_PATHNAME;
    join(target, dir, UNINST_EXE);
    if (_wcsicmp(self, target) == 0) return 0;   /* running as that file already */
    return CopyFileW(self, target, FALSE) ? 0 : GetLastError();
}

static HRESULT make_shortcut(int folder, const wchar_t *dir)
{
    wchar_t base[MAX_PATH], lnk[MAX_PATH], exe[MAX_PATH];
    if (SHGetFolderPathW(NULL, folder, NULL, 0, base) != S_OK) return E_FAIL;
    join(lnk, base, APP_NAME L".lnk");
    join(exe, dir, APP_EXE);
    IShellLinkW *sl = NULL;
    HRESULT hr = CoCreateInstance(&CLSID_ShellLink, NULL, CLSCTX_INPROC_SERVER, &IID_IShellLinkW, (void **)&sl);
    if (FAILED(hr)) return hr;
    IShellLinkW_SetPath(sl, exe);
    IShellLinkW_SetWorkingDirectory(sl, dir);
    IShellLinkW_SetDescription(sl, APP_NAME);
    IShellLinkW_SetIconLocation(sl, exe, 0);
    IPersistFile *pf = NULL;
    hr = IShellLinkW_QueryInterface(sl, &IID_IPersistFile, (void **)&pf);
    if (SUCCEEDED(hr)) {
        hr = IPersistFile_Save(pf, lnk, TRUE);
        IPersistFile_Release(pf);
    }
    IShellLinkW_Release(sl);
    return hr;
}

static void remove_shortcut(int folder)
{
    wchar_t base[MAX_PATH], lnk[MAX_PATH];
    if (SHGetFolderPathW(NULL, folder, NULL, 0, base) != S_OK) return;
    join(lnk, base, APP_NAME L".lnk");
    DeleteFileW(lnk);
}

static DWORD folder_size_kb(const wchar_t *dir)
{
    wchar_t exe[MAX_PATH];
    WIN32_FILE_ATTRIBUTE_DATA a, b;
    DWORD kb = 0;
    join(exe, dir, APP_EXE);
    if (GetFileAttributesExW(exe, GetFileExInfoStandard, &a)) kb += a.nFileSizeLow / 1024;
    join(exe, dir, UNINST_EXE);
    if (GetFileAttributesExW(exe, GetFileExInfoStandard, &b)) kb += b.nFileSizeLow / 1024;
    return kb;
}

static DWORD register_app(const Job *j)
{
    wchar_t exe[MAX_PATH], uninst[MAX_PATH], v[MAX_PATH + 40], date[16];
    HKEY k;
    join(exe, j->dir, APP_EXE);
    join(uninst, j->dir, UNINST_EXE);
    LONG e = RegCreateKeyExW(HKEY_CURRENT_USER, UNINST_KEY, 0, NULL, 0, KEY_SET_VALUE, NULL, &k, NULL);
    if (e != ERROR_SUCCESS) return (DWORD)e;
    SYSTEMTIME st;
    GetLocalTime(&st);
    _snwprintf(date, 16, L"%04d%02d%02d", st.wYear, st.wMonth, st.wDay);
    date[15] = 0;
    DWORD one = 1, kb = folder_size_kb(j->dir);
    reg_set_string(k, L"DisplayName", APP_NAME);
    reg_set_string(k, L"DisplayVersion", DW_VERSION_W);
    reg_set_string(k, L"Publisher", L"Rheinwolf");
    _snwprintf(v, MAX_PATH + 40, L"%ls,0", exe);
    v[MAX_PATH + 39] = 0;
    reg_set_string(k, L"DisplayIcon", v);
    reg_set_string(k, L"InstallLocation", j->dir);
    reg_set_string(k, L"InstallDate", date);
    reg_set_string(k, L"URLInfoAbout", URL);
    reg_set_string(k, L"HelpLink", URL);
    _snwprintf(v, MAX_PATH + 40, L"\"%ls\" --uninstall", uninst);
    v[MAX_PATH + 39] = 0;
    reg_set_string(k, L"UninstallString", v);
    _snwprintf(v, MAX_PATH + 40, L"\"%ls\" --uninstall --quiet", uninst);
    v[MAX_PATH + 39] = 0;
    reg_set_string(k, L"QuietUninstallString", v);
    RegSetValueExW(k, L"NoModify", 0, REG_DWORD, (const BYTE *)&one, sizeof(one));
    RegSetValueExW(k, L"NoRepair", 0, REG_DWORD, (const BYTE *)&one, sizeof(one));
    RegSetValueExW(k, L"EstimatedSize", 0, REG_DWORD, (const BYTE *)&kb, sizeof(kb));
    RegCloseKey(k);

    /* start with Windows: the same entry the program itself writes, with --autostart */
    if (RegCreateKeyExW(HKEY_CURRENT_USER, RUN_KEY, 0, NULL, 0, KEY_SET_VALUE, NULL, &k, NULL) == ERROR_SUCCESS) {
        if (j->startup) {
            _snwprintf(v, MAX_PATH + 40, L"\"%ls\" --autostart", exe);
            v[MAX_PATH + 39] = 0;
            reg_set_string(k, APP_KEY, v);
        } else {
            RegDeleteValueW(k, APP_KEY);
        }
        RegCloseKey(k);
    }
    if (j->lang[0] && RegCreateKeyExW(HKEY_CURRENT_USER, L"Software\\" APP_KEY, 0, NULL, 0, KEY_SET_VALUE, NULL, &k, NULL) == ERROR_SUCCESS) {
        wchar_t code[16];
        size_t i = 0;
        for (; i < 15 && j->lang[i]; i++) code[i] = (wchar_t)(unsigned char)j->lang[i];
        code[i] = 0;
        reg_set_string(k, L"Language", code);
        RegCloseKey(k);
    }
    if (j->menu) make_shortcut(CSIDL_PROGRAMS, j->dir); else remove_shortcut(CSIDL_PROGRAMS);
    if (j->desktop) make_shortcut(CSIDL_DESKTOPDIRECTORY, j->dir); else remove_shortcut(CSIDL_DESKTOPDIRECTORY);
    SHChangeNotify(SHCNE_ASSOCCHANGED, SHCNF_IDLIST, NULL, NULL);
    return 0;
}

static DWORD install(const Job *j)
{
    report(j, 0);
    if (!stop_running()) return ERROR_BUSY;
    report(j, 1);
    int e = SHCreateDirectoryExW(NULL, j->dir, NULL);
    if (e != ERROR_SUCCESS && e != ERROR_ALREADY_EXISTS && e != ERROR_FILE_EXISTS) return (DWORD)e;
    DWORD err = write_program(j->dir);
    if (!err) err = copy_uninstaller(j->dir);
    if (err) return err;
    report(j, 2);
    return register_app(j);
}

/* Deletes only the files this program makes, never a whole folder with whatever is in it. */
static DWORD uninstall(const Job *j)
{
    wchar_t p[MAX_PATH], self[MAX_PATH], run[MAX_PATH + 40];
    report(j, 0);
    if (!stop_running()) return ERROR_BUSY;
    report(j, 1);
    /* the autostart entry, if it is the one of this installation */
    if (reg_string(HKEY_CURRENT_USER, RUN_KEY, APP_KEY, run, MAX_PATH + 40)) {
        CharLowerW(run);
        wchar_t lower[MAX_PATH];
        wcscpy(lower, j->dir);
        CharLowerW(lower);
        if (wcsstr(run, lower)) {
            HKEY k;
            if (RegOpenKeyExW(HKEY_CURRENT_USER, RUN_KEY, 0, KEY_SET_VALUE, &k) == ERROR_SUCCESS) {
                RegDeleteValueW(k, APP_KEY);
                RegCloseKey(k);
            }
        }
    }
    remove_shortcut(CSIDL_PROGRAMS);
    remove_shortcut(CSIDL_DESKTOPDIRECTORY);
    join(p, j->dir, APP_EXE);
    if (!DeleteFileW(p) && GetLastError() != ERROR_FILE_NOT_FOUND) return GetLastError();
    join(p, j->dir, APP_EXE L".new");
    DeleteFileW(p);
    if (j->purge) {
        wchar_t data[MAX_PATH], dir[MAX_PATH];
        if (SHGetFolderPathW(NULL, CSIDL_APPDATA, NULL, 0, data) == S_OK) {
            const wchar_t *files[] = { L"layout.dat", L"layout.dat.new", L"log.txt", L"log.txt.old" };
            join(dir, data, APP_KEY);
            for (size_t i = 0; i < sizeof(files) / sizeof(files[0]); i++) { join(p, dir, files[i]); DeleteFileW(p); }
            RemoveDirectoryW(dir);
        }
        RegDeleteTreeW(HKEY_CURRENT_USER, L"Software\\" APP_KEY);
        RegDeleteKeyW(HKEY_CURRENT_USER, L"Software\\" APP_KEY);
    }
    report(j, 2);
    RegDeleteTreeW(HKEY_CURRENT_USER, UNINST_KEY);
    RegDeleteKeyW(HKEY_CURRENT_USER, UNINST_KEY);
    SHChangeNotify(SHCNE_ASSOCCHANGED, SHCNF_IDLIST, NULL, NULL);
    /* uninstall.exe: a running program cannot delete itself, so a hidden command line does it a moment
     * after this one has ended (and then the folder, if nothing else is in it) */
    join(p, j->dir, UNINST_EXE);
    DWORD n = GetModuleFileNameW(NULL, self, MAX_PATH);
    if (n && n < MAX_PATH && _wcsicmp(self, p) == 0) {
        wchar_t cmd[MAX_PATH * 3], sys[MAX_PATH], cmdExe[MAX_PATH];
        GetSystemDirectoryW(sys, MAX_PATH);
        join(cmdExe, sys, L"cmd.exe");
        _snwprintf(cmd, MAX_PATH * 3, L"\"%ls\" /d /c ping -n 3 127.0.0.1 >nul & del /f /q \"%ls\" & rmdir \"%ls\"",
                   cmdExe, p, j->dir);
        cmd[MAX_PATH * 3 - 1] = 0;
        STARTUPINFOW si;
        PROCESS_INFORMATION pi;
        memset(&si, 0, sizeof(si));
        si.cb = sizeof(si);
        if (CreateProcessW(cmdExe, cmd, NULL, NULL, FALSE, CREATE_NO_WINDOW, NULL, sys, &si, &pi)) {
            CloseHandle(pi.hThread);
            CloseHandle(pi.hProcess);
        }
    } else {
        DeleteFileW(p);
        RemoveDirectoryW(j->dir);
    }
    return 0;
}

static DWORD WINAPI worker(void *param)
{
    Job *j = param;
    CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    DWORD r = g.uninstall || g.state == ST_REMOVING ? uninstall(j) : install(j);
    CoUninitialize();
    PostMessageW(j->progress, WM_JOB_DONE, (WPARAM)r, 0);
    return 0;
}

/* ---- the window: what it says ------------------------------------------------------------------ */
static int step_of(State s)
{
    switch (s) {
    case ST_BUSY: case ST_FAILED: return 2;
    case ST_DONE: return 4;     /* all three ticked */
    default: return 1;
    }
}

static void status_of(UiMood *mood, const wchar_t **head, const wchar_t **text, wchar_t *h, wchar_t *t, size_t cap)
{
    *text = L"";
    switch (g.state) {
    case ST_READY:
        *mood = UI_MOOD_INFO; *head = dw_text(S_SETUP_READY_HEAD);
        _snwprintf(t, cap, dw_text(S_SETUP_READY_FMT), DW_VERSION_W); t[cap - 1] = 0; *text = t;
        break;
    case ST_SAME:
        *mood = UI_MOOD_INFO; *head = dw_text(S_SETUP_SAME_HEAD); *text = dw_text(S_SETUP_SAME_TEXT);
        break;
    case ST_OLDER:
        *mood = UI_MOOD_INFO;
        _snwprintf(h, cap, dw_text(S_SETUP_OLDER_FMT), g.existingVersion); h[cap - 1] = 0; *head = h;
        *text = dw_text(S_SETUP_OLDER_TEXT);
        break;
    case ST_NEWER:
        *mood = UI_MOOD_WARN;
        _snwprintf(h, cap, dw_text(S_SETUP_NEWER_FMT), g.existingVersion); h[cap - 1] = 0; *head = h;
        *text = dw_text(S_SETUP_NEWER_TEXT);
        break;
    case ST_BADDIR:
        *mood = UI_MOOD_BAD; *head = dw_text(S_SETUP_BADDIR_HEAD); *text = dw_text(S_SETUP_BADDIR_TEXT);
        break;
    case ST_BUSY: {
        static const DwString steps[3] = { S_SETUP_STEP_STOP, S_SETUP_STEP_FILES, S_SETUP_STEP_REG };
        *mood = UI_MOOD_BUSY; *head = dw_text(S_SETUP_BUSY);
        *text = dw_text(steps[g.step < 0 ? 0 : g.step > 2 ? 2 : g.step]);
        break;
    }
    case ST_DONE:
        *mood = UI_MOOD_OK; *head = dw_text(S_SETUP_DONE_HEAD); *text = dw_text(S_SETUP_DONE_TEXT);
        break;
    case ST_FAILED:
        *mood = UI_MOOD_BAD; *head = dw_text(S_SETUP_FAILED_HEAD); *text = g.error;
        break;
    case ST_CONFIRM:
        *mood = UI_MOOD_WARN; *head = dw_text(S_UNINSTALL_HEAD); *text = dw_text(S_UNINSTALL_TEXT);
        break;
    case ST_REMOVING:
        *mood = UI_MOOD_BUSY; *head = dw_text(S_UNINSTALL_BUSY);
        *text = g.step <= 0 ? dw_text(S_SETUP_STEP_STOP) : L"";
        break;
    default:
        *mood = UI_MOOD_OK; *head = dw_text(S_UNINSTALL_DONE_HEAD);
        *text = g.job.purge ? dw_text(S_UNINSTALL_PURGED_TEXT) : dw_text(S_UNINSTALL_DONE_TEXT);
        break;
    }
}

/* WS_VISIBLE of a control itself (IsWindowVisible is FALSE for all of them while the window is hidden) */
static BOOL shown(HWND h) { return (GetWindowLongW(h, GWL_STYLE) & WS_VISIBLE) != 0; }

static BOOL removing(void) { return g.state == ST_CONFIRM || g.state == ST_REMOVING || g.state == ST_REMOVED; }
static BOOL busy(void) { return g.state == ST_BUSY || g.state == ST_REMOVING; }

/* ---- the window: drawing ----------------------------------------------------------------------- */
static void render(void)
{
    RECT rc;
    wchar_t h[256], t[640];
    GetClientRect(g.w, &rc);
    cv_free(&g.scene);
    if (!cv_init(&g.scene, rc.right, rc.bottom)) return;
    UiCanvas *c = &g.scene;
    float f = ui_k;
    ui_backdrop(c, SETUP_W, FOOT);
    g.linkY = ui_header(c, SETUP_W, removing() ? dw_text(S_APP_SUBTITLE) : dw_text(S_SETUP_SUBTITLE), DW_VERSION_W);

    if (!removing()) {
        const wchar_t *names[3] = { dw_text(S_STEP_FOLDER), dw_text(S_STEP_INSTALL), dw_text(S_STEP_START) };
        ui_steps(c, 40 * f, STEPS_Y * f, 640 * f, names, step_of(g.state));
    }

    /* the folder */
    ui_card(c, 40 * f, PATH_Y * f, 640 * f, PATH_H * f);
    ui_folder(c, 62 * f, (PATH_Y + PATH_H / 2.0f) * f);
    int tx = ui_s(108), right = shown(g.change) ? 680 - 20 - g.changeW - 16 : 660;
    int tw = ui_s((float)right) - tx;
    int lh = ui_text_height(ui_font.label, L"X", tw, DT_SINGLELINE);
    int ph = ui_text_height(ui_font.body, L"X", tw, DT_SINGLELINE);
    int y = ui_s(PATH_Y) + (ui_s(PATH_H) - lh - ui_s(5) - ph) / 2;
    ui_tracked(c, dw_text(S_SETUP_FOLDER), ui_font.label, UI_DIM, (float)tx, (float)y, 1.6f);
    ui_text(c, g.dir, ui_font.body, g.state == ST_BADDIR ? UI_BAD : UI_FORE, tx, y + lh + ui_s(5), tw, ph,
            DT_SINGLELINE | DT_PATH_ELLIPSIS | DT_NOPREFIX);

    /* how things stand */
    UiMood mood;
    const wchar_t *head, *text;
    status_of(&mood, &head, &text, h, t, 256);
    ui_badge(c, 40 * f, STATUS_Y * f, 40 * f, mood, g.spin);
    int sx = ui_s(100), sw = ui_s(580);
    UINT fl = DT_WORDBREAK | DT_NOPREFIX | DT_EDITCONTROL;
    int hh = ui_text_height(ui_font.heading, head, sw, fl);
    int th = text[0] ? ui_text_height(ui_font.body, text, sw, fl) : 0;
    int room = ui_s(FOOT - STATUS_Y - 12) - (busy() ? ui_s(14) : 0);
    if (hh + ui_s(3) + th > room) th = room - hh - ui_s(3);
    int total = hh + (th > 0 ? ui_s(3) + th : 0);
    int sy = ui_s(STATUS_Y) + (total < ui_s(40) ? (ui_s(40) - total) / 2 : 0);
    ui_text(c, head, ui_font.heading, UI_FORE, sx, sy, sw, hh, fl);
    if (th > 0) ui_text(c, text, ui_font.body, UI_DIM, sx, sy + hh + ui_s(3), sw, th, fl | DT_END_ELLIPSIS);
    if (busy()) ui_progress(c, (float)sx, (float)(sy + total + ui_s(10)), (float)sw, g.shown);
    cv_dc(c);
}

/* ---- the window: controls ---------------------------------------------------------------------- */
static void apply(void)
{
    wchar_t code[8], h[256], t[640], name[1024];
    const char *lc = dw_language_code();
    int i = 0;
    for (; i < 7 && lc[i] && lc[i] != '-'; i++) code[i] = (wchar_t)(lc[i] >= 'a' && lc[i] <= 'z' ? lc[i] - 32 : lc[i]);
    code[i] = 0;
    ui_set_text(g.lang, code);
    ui_set_text(g.close, removing() || g.state == ST_DONE ? dw_text(S_WIN_CLOSE) : dw_text(S_SETUP_CANCEL));
    ui_set_text(g.link, URL_SHOWN);
    ui_set_text(g.change, dw_text(S_SETUP_CHANGE));
    ui_set_text(g.sw[0], dw_text(S_MENU_STARTUP));
    ui_set_text(g.sw[1], dw_text(S_SETUP_OPT_MENU));
    ui_set_text(g.sw[2], dw_text(S_SETUP_OPT_DESKTOP));
    ui_set_text(g.purge, dw_text(S_UNINSTALL_PURGE));
    ui_set_text(g.remove, dw_text(S_SETUP_REMOVE));

    /* the main button and its partner on the right */
    const wchar_t *primary = dw_text(S_SETUP_INSTALL), *cancel = dw_text(S_SETUP_CANCEL);
    UiKind kind = UB_PRIMARY;
    BOOL enable = TRUE, showCancel = TRUE;
    switch (g.state) {
    case ST_SAME: primary = dw_text(S_SETUP_REINSTALL); break;
    case ST_OLDER: primary = dw_text(S_SETUP_UPDATE); break;
    case ST_BADDIR: enable = FALSE; break;
    case ST_BUSY: enable = FALSE; break;
    case ST_DONE: primary = dw_text(S_SETUP_START); cancel = dw_text(S_WIN_CLOSE); break;
    case ST_FAILED: cancel = dw_text(S_WIN_CLOSE); break;
    case ST_CONFIRM: primary = dw_text(S_UNINSTALL_YES); kind = UB_DANGER; break;
    case ST_REMOVING: primary = dw_text(S_UNINSTALL_YES); kind = UB_DANGER; enable = FALSE; break;
    case ST_REMOVED: primary = dw_text(S_WIN_CLOSE); showCancel = FALSE; break;
    default: break;
    }
    ui_set_text(g.primary, primary);
    ui_set_kind(g.primary, kind);
    EnableWindow(g.primary, enable);
    ui_set_text(g.cancel, cancel);
    EnableWindow(g.cancel, !busy());
    EnableWindow(g.close, !busy());
    ShowWindow(g.cancel, showCancel ? SW_SHOWNA : SW_HIDE);

    BOOL options = !removing() && g.state != ST_DONE;
    for (int k = 0; k < 3; k++) {
        ShowWindow(g.sw[k], options ? SW_SHOWNA : SW_HIDE);
        EnableWindow(g.sw[k], !busy());
    }
    ShowWindow(g.purge, g.state == ST_CONFIRM ? SW_SHOWNA : SW_HIDE);
    ShowWindow(g.remove, g.state == ST_SAME ? SW_SHOWNA : SW_HIDE);
    /* an installation that is already there keeps its folder */
    ShowWindow(g.change, !g.existing && !removing() && (g.state == ST_READY || g.state == ST_BADDIR || g.state == ST_FAILED)
                         ? SW_SHOWNA : SW_HIDE);

    _snwprintf(name, 1024, L"%ls: %ls", dw_text(S_SETUP_FOLDER), g.dir);
    name[1023] = 0;
    SetWindowTextW(g.path, name);
    UiMood mood;
    const wchar_t *head, *text;
    status_of(&mood, &head, &text, h, t, 256);
    _snwprintf(name, 1024, L"%ls. %ls", head, text);
    name[1023] = 0;
    SetWindowTextW(g.status, name);
    SetWindowTextW(g.w, dw_text(S_SETUP_WINDOW));
}

static void measure(void)
{
    g.changeW = ui_button_width(g.change, 120);
    if (g.changeW > 200) g.changeW = 200;
    g.removeW = ui_button_width(g.remove, 130);
    g.cancelW = ui_button_width(g.cancel, 118);
    g.primaryW = ui_button_width(g.primary, 240);
    int room = 640 - g.cancelW - 12 - (shown(g.remove) ? g.removeW + 12 : 0);
    if (g.primaryW > room) g.primaryW = room > 160 ? room : 160;
}

static void place(void)
{
    HWND w = g.w;
    ui_place(w, g.lang, SETUP_W - 14 - 46 - 46 - 4 - 74, 10, 74, 36);
    ui_place(w, g.min, SETUP_W - 14 - 46 - 46, 10, 46, 36);
    ui_place(w, g.close, SETUP_W - 14 - 46, 10, 46, 36);
    int lw = (int)(ui_text_width(ui_font.small, URL_SHOWN, DT_NOPREFIX) / ui_k + 0.999f) + 4;
    ui_place(w, g.link, 40, g.linkY, lw, 20);
    ui_place(w, g.change, 680 - 20 - g.changeW, PATH_Y + (PATH_H - 40) / 2, g.changeW, 40);
    for (int k = 0; k < 3; k++) ui_place(w, g.sw[k], 40 + k * 216, OPT_Y, 208, OPT_H);
    ui_place(w, g.purge, 40, OPT_Y, 640, OPT_H);
    ui_place(w, g.remove, 40, BTN_Y, g.removeW, BTN_H);
    if (shown(g.cancel)) {
        ui_place(w, g.cancel, 680 - g.cancelW, BTN_Y, g.cancelW, BTN_H);
        ui_place(w, g.primary, 680 - g.cancelW - 12 - g.primaryW, BTN_Y, g.primaryW, BTN_H);
    } else {
        ui_place(w, g.primary, 680 - g.primaryW, BTN_Y, g.primaryW, BTN_H);
    }
    ui_place(w, g.path, 40, PATH_Y, 640, PATH_H);
    ui_place(w, g.status, 40, STATUS_Y, 640, FOOT - STATUS_Y - 8);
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

static void set_state(State s)
{
    g.state = s;
    apply();
    relayout();
    if (IsWindowVisible(g.w)) {
        HWND focus = IsWindowEnabled(g.primary) ? g.primary : g.cancel;
        if (!GetFocus() || !IsWindowEnabled(GetFocus()) || !IsWindowVisible(GetFocus())) SetFocus(focus);
    }
}

/* the state the setup starts in, from what is installed and the folder */
static State first_state(void)
{
    if (g.uninstall) return ST_CONFIRM;
    if (!plain_path(g.dir)) return ST_BADDIR;
    if (!g.existing) return ST_READY;
    int c = compare_versions(g.existingVersion, DW_VERSION_W);
    return c == 0 ? ST_SAME : c < 0 ? ST_OLDER : ST_NEWER;
}

static void pick_folder(void)
{
    IFileOpenDialog *d = NULL;
    if (FAILED(CoCreateInstance(&CLSID_FileOpenDialog, NULL, CLSCTX_INPROC_SERVER, &IID_IFileOpenDialog, (void **)&d)))
        return;
    DWORD opt = 0;
    IFileOpenDialog_GetOptions(d, &opt);
    IFileOpenDialog_SetOptions(d, opt | FOS_PICKFOLDERS | FOS_FORCEFILESYSTEM | FOS_PATHMUSTEXIST);
    IFileOpenDialog_SetTitle(d, dw_text(S_SETUP_PICK));
    /* start in the folder above the current choice */
    wchar_t parent[MAX_PATH];
    wcscpy(parent, g.dir);
    wchar_t *slash = wcsrchr(parent, L'\\');
    if (slash && slash > parent + 2) *slash = 0;
    IShellItem *start = NULL;
    if (SUCCEEDED(SHCreateItemFromParsingName(parent, NULL, &IID_IShellItem, (void **)&start))) {
        IFileOpenDialog_SetFolder(d, start);
        IShellItem_Release(start);
    }
    if (IFileOpenDialog_Show(d, g.w) == S_OK) {
        IShellItem *it = NULL;
        if (SUCCEEDED(IFileOpenDialog_GetResult(d, &it))) {
            PWSTR p = NULL;
            if (SUCCEEDED(IShellItem_GetDisplayName(it, SIGDN_FILESYSPATH, &p)) && p) {
                install_dir_from(p, g.dir);
                CoTaskMemFree(p);
                set_state(plain_path(g.dir) ? ST_READY : ST_BADDIR);
            }
            IShellItem_Release(it);
        }
    }
    IFileOpenDialog_Release(d);
}

static void start_job(State s)
{
    memset(&g.job, 0, sizeof(g.job));
    wcscpy(g.job.dir, g.dir);
    g.job.startup = SendMessageW(g.sw[0], BM_GETCHECK, 0, 0) == BST_CHECKED;
    g.job.menu = SendMessageW(g.sw[1], BM_GETCHECK, 0, 0) == BST_CHECKED;
    g.job.desktop = SendMessageW(g.sw[2], BM_GETCHECK, 0, 0) == BST_CHECKED;
    g.job.purge = SendMessageW(g.purge, BM_GETCHECK, 0, 0) == BST_CHECKED;
    if (g.langChosen) strncpy(g.job.lang, dw_language_code(), sizeof(g.job.lang) - 1);
    g.job.progress = g.w;
    g.step = 0;
    g.shown = 0;
    set_state(s);
    SetTimer(g.w, TIMER_SPIN, 30, NULL);
    HANDLE t = CreateThread(NULL, 0, worker, &g.job, 0, NULL);
    if (t) CloseHandle(t);
    else PostMessageW(g.w, WM_JOB_DONE, GetLastError(), 0);
}

static void launch_program(void)
{
    wchar_t exe[MAX_PATH];
    join(exe, g.dir, APP_EXE);
    ShellExecuteW(NULL, L"open", exe, NULL, g.dir, SW_SHOWNORMAL);
}

static void command(int id)
{
    switch (id) {
    case C_LANG: {
        int i = ui_language_menu(g.w, g.lang, dw_language_index());
        if (i >= 0) {
            dw_set_language(dw_languages[i].code);
            ui_set_language(dw_language_code());
            g.langChosen = TRUE;
            apply();
            relayout();
        }
        break;
    }
    case C_MIN: ShowWindow(g.w, SW_MINIMIZE); break;
    case C_LINK: ShellExecuteW(g.w, L"open", URL, NULL, NULL, SW_SHOWNORMAL); break;
    case C_CHANGE: pick_folder(); break;
    case C_REMOVE: set_state(ST_CONFIRM); break;
    case C_CLOSE: case C_CANCEL: case IDCANCEL:
        if (!busy()) DestroyWindow(g.w);
        break;
    case C_PRIMARY: case IDOK:
        if (!IsWindowEnabled(g.primary)) break;
        switch (g.state) {
        case ST_DONE: launch_program(); DestroyWindow(g.w); break;
        case ST_REMOVED: DestroyWindow(g.w); break;
        case ST_CONFIRM: start_job(ST_REMOVING); break;
        default: start_job(ST_BUSY); break;
        }
        break;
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
    case WM_JOB_STEP:
        g.step = (int)wp;
        apply();
        return 0;
    case WM_JOB_DONE:
        KillTimer(w, TIMER_SPIN);
        g.spin = 0;
        if (wp == 0) {
            set_state(g.state == ST_REMOVING ? ST_REMOVED : ST_DONE);
        } else {
            system_message((DWORD)wp, g.error, 512);
            set_state(ST_FAILED);
        }
        return 0;
    case WM_TIMER:
        if (wp == TIMER_SPIN) {
            g.spin = (g.spin + 12) % 360;
            float target = (g.step + 1) / 3.0f;
            g.shown += (target - g.shown) * 0.12f;
            render();
            ui_redraw(w);
        }
        return 0;
    case WM_WINDOWPOSCHANGING:
        ui_keep_size(w, (WINDOWPOS *)lp, SETUP_W, SETUP_H);
        break;
    case WM_DPICHANGED: {   /* the place Windows suggests, the size of the new scale */
        const RECT *s = (const RECT *)lp;
        ui_set_scale(HIWORD(wp) / 96.0f);
        SetWindowPos(w, NULL, s->left, s->top, ui_s(SETUP_W), ui_s(SETUP_H), SWP_NOZORDER | SWP_NOACTIVATE);
        relayout();
        return 0;
    }
    case WM_DISPLAYCHANGE:  /* screens switched on or off, moved or mirrored */
        ui_window_fit(w, SETUP_W, SETUP_H);
        relayout();
        break;
    case WM_CLOSE:
        if (!busy()) DestroyWindow(w);
        return 0;
    case WM_DESTROY:
        cv_free(&g.scene);
        g.w = NULL;
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(w, msg, wp, lp);
}

static BOOL create_window(HINSTANCE inst)
{
    if (!g.bigIcon) {
        g.bigIcon = (HICON)LoadImageW(inst, MAKEINTRESOURCEW(1), IMAGE_ICON, GetSystemMetrics(SM_CXICON),
                                      GetSystemMetrics(SM_CYICON), 0);
        g.smallIcon = (HICON)LoadImageW(inst, MAKEINTRESOURCEW(1), IMAGE_ICON, GetSystemMetrics(SM_CXSMICON),
                                        GetSystemMetrics(SM_CYSMICON), 0);
    }
    g.w = ui_window(inst, L"DisplayWarden_setup", dw_text(S_SETUP_WINDOW), proc, g.bigIcon, SETUP_W, SETUP_H, NULL);
    if (!g.w) return FALSE;
    if (g.bigIcon) SendMessageW(g.w, WM_SETICON, ICON_BIG, (LPARAM)g.bigIcon);
    if (g.smallIcon) SendMessageW(g.w, WM_SETICON, ICON_SMALL, (LPARAM)g.smallIcon);
    HWND w = g.w;
    /* the order here is the order of the Tab key */
    g.change = ui_button(w, C_CHANGE, UB_GHOST, L"");
    g.sw[0] = ui_switch(w, C_STARTUP, UB_SWITCH_LEFT, L"", g.existing ? g.hadStartup : TRUE);
    g.sw[1] = ui_switch(w, C_MENU, UB_SWITCH_LEFT, L"", g.existing ? g.hadMenu : TRUE);
    g.sw[2] = ui_switch(w, C_DESKTOP, UB_SWITCH_LEFT, L"", g.existing && g.hadDesktop);
    g.purge = ui_switch(w, C_PURGE, UB_SWITCH_LEFT, L"", FALSE);
    g.remove = ui_button(w, C_REMOVE, UB_GHOST, L"");
    g.primary = ui_button(w, C_PRIMARY, UB_PRIMARY, L"");
    g.cancel = ui_button(w, C_CANCEL, UB_GHOST, L"");
    g.link = ui_button(w, C_LINK, UB_LINK, L"");
    g.lang = ui_button(w, C_LANG, UB_LANG, L"");
    g.min = ui_button(w, C_MIN, UB_MIN, L"");
    g.close = ui_button(w, C_CLOSE, UB_CLOSE, L"");
    g.path = ui_static(w, C_PATH);
    g.status = ui_static(w, C_STATUS);
    g.state = first_state();
    apply();
    relayout();
    SendMessageW(g.w, WM_CHANGEUISTATE, MAKEWPARAM(UIS_INITIALIZE, 0), 0);
    return TRUE;
}

#ifdef DW_PREVIEW
/* ---- pictures for tests/preview.c -------------------------------------------------------------- */
static const wchar_t *const preview_names[SETUP_PREVIEW_COUNT] = {
    L"ready", L"same", L"update", L"busy", L"done", L"failed", L"uninstall", L"removed"
};

const wchar_t *setup_preview_name(int i) { return i >= 0 && i < SETUP_PREVIEW_COUNT ? preview_names[i] : L"?"; }

BOOL setup_preview(HINSTANCE inst, int i, const wchar_t *png)
{
    static const State states[SETUP_PREVIEW_COUNT] = {
        ST_READY, ST_SAME, ST_OLDER, ST_BUSY, ST_DONE, ST_FAILED, ST_CONFIRM, ST_REMOVED
    };
    if (i < 0 || i >= SETUP_PREVIEW_COUNT) return FALSE;
    wcscpy(g.dir, L"C:\\Users\\You\\AppData\\Local\\Programs\\Display Warden");
    g.existing = i == 1 || i == 2 || i >= 6;
    wcscpy(g.existingVersion, i == 2 ? L"0.0.3" : DW_VERSION_W);
    g.hadStartup = g.hadMenu = TRUE;   /* a made-up installation with the defaults */
    g.hadDesktop = FALSE;
    g.uninstall = i >= 6;
    g.step = 1;
    g.shown = 0.55f;
    g.spin = 40;
    g.job.purge = FALSE;
    if (i == 5) system_message(ERROR_ACCESS_DENIED, g.error, 512);
    if (!g.w && !create_window(inst)) return FALSE;
    set_state(states[i]);
    RECT rc;
    UiCanvas out;
    GetClientRect(g.w, &rc);
    if (!cv_init(&out, rc.right, rc.bottom)) return FALSE;
    ui_compose(g.w, &g.scene, &out);
    BOOL ok = cv_save_png(&out, png);
    cv_free(&out);
    return ok;
}

HWND setup_preview_window(void) { return g.w; }

#else
/* ---- start ------------------------------------------------------------------------------------- */
static BOOL has(int argc, wchar_t **argv, const wchar_t *name)
{
    for (int i = 1; i < argc; i++) if (_wcsicmp(argv[i], name) == 0) return TRUE;
    return FALSE;
}

static const wchar_t *value(int argc, wchar_t **argv, const wchar_t *name)
{
    for (int i = 1; i + 1 < argc; i++) if (_wcsicmp(argv[i], name) == 0) return argv[i + 1];
    return NULL;
}

int WINAPI wWinMain(HINSTANCE inst, HINSTANCE prev, LPWSTR cmdline, int show)
{
    (void)prev; (void)cmdline; (void)show;
    SetDefaultDllDirectories(LOAD_LIBRARY_SEARCH_SYSTEM32);
    int argc = 0;
    wchar_t **argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    if (!argv) return 1;

    /* the language: --lang, then the one chosen in the program, then the one of Windows */
    char lang[16] = "";
    const wchar_t *l = value(argc, argv, L"--lang");
    wchar_t stored[16];
    if (!l && reg_string(HKEY_CURRENT_USER, L"Software\\" APP_KEY, L"Language", stored, 16)) l = stored;
    if (l) for (int i = 0; i < 15 && l[i]; i++) lang[i] = (char)(l[i] < 128 ? l[i] : '?');
    dw_set_language(lang);

    g.uninstall = has(argc, argv, L"--uninstall");
    find_existing();
    if (g.uninstall && !g.existing) {
        /* started as uninstall.exe of an installation the registry no longer knows: its own folder */
        wchar_t self[MAX_PATH];
        DWORD n = GetModuleFileNameW(NULL, self, MAX_PATH);
        wchar_t *slash = n && n < MAX_PATH ? wcsrchr(self, L'\\') : NULL;
        if (slash && _wcsicmp(slash + 1, UNINST_EXE) == 0) { *slash = 0; wcscpy(g.dir, self); }
    }
    const wchar_t *dir = value(argc, argv, L"--dir");
    if (dir && !g.uninstall) install_dir_from(dir, g.dir);

    if (has(argc, argv, L"--quiet")) {
        Job j;
        memset(&j, 0, sizeof(j));
        wcscpy(j.dir, g.dir);
        /* the defaults, or what the installed version has; the options win */
        j.startup = !has(argc, argv, L"--no-startup") && (!g.existing || g.hadStartup);
        j.menu = !has(argc, argv, L"--no-menu") && (!g.existing || g.hadMenu);
        j.desktop = has(argc, argv, L"--desktop") || (g.existing && g.hadDesktop);
        j.purge = has(argc, argv, L"--purge");
        if (value(argc, argv, L"--lang")) strncpy(j.lang, dw_language_code(), sizeof(j.lang) - 1);
        if (!plain_path(j.dir)) return 2;
        CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
        DWORD r = g.uninstall ? uninstall(&j) : install(&j);
        CoUninitialize();
        LocalFree(argv);
        return r ? 1 : 0;
    }
    LocalFree(argv);

    CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    ui_init();
    ui_set_language(dw_language_code());
    if (!create_window(inst)) return 1;
    ui_fade_in(g.w);
    SetForegroundWindow(g.w);
    SetFocus(IsWindowEnabled(g.primary) ? g.primary : g.cancel);
    MSG m;
    while (GetMessageW(&m, NULL, 0, 0) > 0) {
        if (g.w && IsDialogMessageW(g.w, &m)) continue;
        TranslateMessage(&m);
        DispatchMessageW(&m);
    }
    ui_done();
    CoUninitialize();
    return 0;
}
#endif

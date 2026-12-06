/* Display Warden - texts of the tray icon, its menu, its window, its notifications and the setup. */
#ifndef DW_STRINGS_H
#define DW_STRINGS_H

#include <wchar.h>

typedef enum {
    S_MIRRORED,
    S_TIP_WATCHING, S_TIP_PAUSED, S_TIP_NONE,
    S_MENU_SAVED_FMT, S_MENU_SAVE, S_MENU_RESTORE, S_MENU_AUTO, S_MENU_NOTIFY, S_MENU_STARTUP,
    S_MENU_LOG, S_MENU_FOLDER, S_MENU_EXIT,
    S_SAVED_TITLE, S_SAVE_FAILED, S_NONE_SAVED_HINT, S_MISSING_FMT, S_ALREADY, S_RESTORED,
    S_TOPO_ONLY, S_RESTORE_FAILED, S_WELCOME, S_RUNNING,
    /* the window */
    S_LANG_NAME, S_APP_SUBTITLE, S_MENU_OPEN,
    S_WIN_LAYOUT, S_WIN_CURRENT, S_WIN_SAVED_ON_FMT, S_WIN_SAVE, S_WIN_SAVE_AGAIN, S_WIN_RESTORE,
    S_WIN_CLOSE, S_WIN_HIDDEN,
    S_STATE_NONE_TEXT, S_STATE_OK_HEAD, S_STATE_OK_TEXT, S_STATE_WAIT_HEAD, S_STATE_WAIT_FMT,
    S_STATE_DIFF_HEAD, S_STATE_DIFF_TEXT, S_STATE_PAUSED_TEXT, S_STATE_FAILED_HEAD, S_STATE_FAILED_TEXT,
    S_NOTE_PARTLY, S_NOTE_NOT_SAVED,
    /* a change made by hand was undone; pausing for changes */
    S_UNDONE_HEAD, S_UNDONE_NOTE, S_UNDONE_TEXT, S_UNDONE_KEEP, S_UNDONE_PAUSE,
    S_CHANGE_HEAD, S_CHANGE_TEXT, S_CHANGE_SAVE, S_KEEP_FAILED,
    S_UNDONE_START,                /* the heading instead of S_UNDONE_HEAD when it was found at the start */
    /* the setup */
    S_SETUP_WINDOW, S_SETUP_SUBTITLE, S_STEP_FOLDER, S_STEP_INSTALL, S_STEP_START,
    S_SETUP_FOLDER, S_SETUP_CHANGE, S_SETUP_PICK, S_SETUP_OPT_MENU, S_SETUP_OPT_DESKTOP,
    S_SETUP_INSTALL, S_SETUP_UPDATE, S_SETUP_REINSTALL, S_SETUP_REMOVE, S_SETUP_CANCEL, S_SETUP_START,
    S_SETUP_READY_HEAD, S_SETUP_READY_FMT, S_SETUP_SAME_HEAD, S_SETUP_SAME_TEXT,
    S_SETUP_OLDER_FMT, S_SETUP_OLDER_TEXT, S_SETUP_NEWER_FMT, S_SETUP_NEWER_TEXT,
    S_SETUP_BADDIR_HEAD, S_SETUP_BADDIR_TEXT,
    S_SETUP_BUSY, S_SETUP_STEP_STOP, S_SETUP_STEP_FILES, S_SETUP_STEP_REG,
    S_SETUP_DONE_HEAD, S_SETUP_DONE_TEXT, S_SETUP_FAILED_HEAD, S_SETUP_FAILED_FMT,
    S_UNINSTALL_HEAD, S_UNINSTALL_TEXT, S_UNINSTALL_PURGE, S_UNINSTALL_YES, S_UNINSTALL_BUSY,
    S_UNINSTALL_DONE_HEAD, S_UNINSTALL_DONE_TEXT, S_UNINSTALL_PURGED_TEXT,
    S_COUNT
} DwString;

typedef struct {
    const char    *code;           /* the language code of the docs: "en", "de", ... */
    unsigned short langId;         /* Windows primary language (LANG_*) */
    const wchar_t *text[S_COUNT];
} DwLanguage;

extern const DwLanguage dw_languages[];
extern const int dw_language_count;

/* Pick the language: --lang <code> wins, then the Windows display language, then English. */
void dw_set_language(const char *code);
const wchar_t *dw_text(DwString id);
const char *dw_language_code(void);
int dw_language_index(void);     /* the index of the language in use in dw_languages */

#endif

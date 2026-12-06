/* Display Warden - texts of the tray icon, its menu and its notifications. */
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

#endif

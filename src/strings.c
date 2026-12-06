/*
 * Display Warden - texts of the tray icon, its menu and its notifications.
 *
 * English is the reference. Every language must have every text, with the same placeholders (%s) in
 * the same order; tests/test_strings.c checks that. An "&" marks the menu letter you can press.
 * Non-ASCII letters are written as \x escapes, so this file stays plain ASCII.
 */
#include "strings.h"
#include <windows.h>
#include <string.h>

const DwLanguage dw_languages[] = {
    { "en", LANG_ENGLISH, {
        [S_MIRRORED]        = L"(mirrored)",
        [S_TIP_WATCHING]    = L"Watching",
        [S_TIP_PAUSED]      = L"Paused",
        [S_TIP_NONE]        = L"No layout saved yet",
        [S_MENU_SAVED_FMT]  = L"Saved: %s",
        [S_MENU_SAVE]       = L"&Save current layout",
        [S_MENU_RESTORE]    = L"&Restore layout now",
        [S_MENU_AUTO]       = L"Restore &automatically",
        [S_MENU_NOTIFY]     = L"Show &notifications",
        [S_MENU_STARTUP]    = L"Start with &Windows",
        [S_MENU_LOG]        = L"Open &log file",
        [S_MENU_FOLDER]     = L"Open data &folder",
        [S_MENU_EXIT]       = L"E&xit",
        [S_SAVED_TITLE]     = L"Layout saved",
        [S_SAVE_FAILED]     = L"Saving failed. The log file has the details.",
        [S_NONE_SAVED_HINT] = L"No layout saved yet. Set up your screens first, then choose \"Save current layout\".",
        [S_MISSING_FMT]     = L"Not all screens are there (missing: %s). Waiting until they are switched on again.",
        [S_ALREADY]         = L"Everything is already as it should be.",
        [S_RESTORED]        = L"Display layout restored.",
        [S_TOPO_ONLY]       = L"Screens and mirroring restored, but not every resolution or position. The log file has the details.",
        [S_RESTORE_FAILED]  = L"Restoring did not work. The log file has the details.",
        [S_WELCOME]         = L"Hello! Set up your screens the way you want them once, then right-click this icon and choose \"Save current layout\".",
        [S_RUNNING]         = L"Display Warden is already running. Its icon is in the notification area at the bottom right (you may have to click \"^\").",
    } },
    { "de", LANG_GERMAN, {
        [S_MIRRORED]        = L"(gespiegelt)",
        [S_TIP_WATCHING]    = L"\x00dc" L"berwacht",
        [S_TIP_PAUSED]      = L"Pausiert",
        [S_TIP_NONE]        = L"Noch kein Layout gespeichert",
        [S_MENU_SAVED_FMT]  = L"Gespeichert: %s",
        [S_MENU_SAVE]       = L"Aktuelles Layout &speichern",
        [S_MENU_RESTORE]    = L"Layout jetzt &wiederherstellen",
        [S_MENU_AUTO]       = L"&Automatisch wiederherstellen",
        [S_MENU_NOTIFY]     = L"&Benachrichtigungen anzeigen",
        [S_MENU_STARTUP]    = L"Mit &Windows starten",
        [S_MENU_LOG]        = L"&Logdatei \x00f6" L"ffnen",
        [S_MENU_FOLDER]     = L"Daten&ordner \x00f6" L"ffnen",
        [S_MENU_EXIT]       = L"B&eenden",
        [S_SAVED_TITLE]     = L"Layout gespeichert",
        [S_SAVE_FAILED]     = L"Speichern hat nicht geklappt. Details stehen in der Logdatei.",
        [S_NONE_SAVED_HINT] = L"Noch kein Layout gespeichert. Richte erst deine Bildschirme ein und w\x00e4" L"hle dann \x201e" L"Aktuelles Layout speichern\x201c.",
        [S_MISSING_FMT]     = L"Nicht alle Bildschirme sind da (es fehlt: %s). Ich warte, bis sie wieder eingeschaltet sind.",
        [S_ALREADY]         = L"Alles ist schon so, wie es sein soll.",
        [S_RESTORED]        = L"Bildschirm-Layout wiederhergestellt.",
        [S_TOPO_ONLY]       = L"Bildschirme und Spiegelung sind wieder da, aber nicht jede Aufl\x00f6sung oder Position. Details stehen in der Logdatei.",
        [S_RESTORE_FAILED]  = L"Wiederherstellen hat nicht geklappt. Details stehen in der Logdatei.",
        [S_WELCOME]         = L"Hallo! Richte deine Bildschirme einmal so ein, wie du sie willst. Dann Rechtsklick auf dieses Symbol und \x201e" L"Aktuelles Layout speichern\x201c w\x00e4" L"hlen.",
        [S_RUNNING]         = L"Display Warden l\x00e4" L"uft schon. Das Symbol ist im Infobereich unten rechts (eventuell erst auf \x201e^\x201c klicken).",
    } },
};
const int dw_language_count = (int)(sizeof(dw_languages) / sizeof(dw_languages[0]));

static const DwLanguage *current = &dw_languages[0];

void dw_set_language(const char *code)
{
    current = &dw_languages[0];
    if (code && *code) {
        for (int i = 0; i < dw_language_count; i++)
            if (_stricmp(dw_languages[i].code, code) == 0) { current = &dw_languages[i]; return; }
    }
    LANGID ui = GetUserDefaultUILanguage();
    for (int i = 0; i < dw_language_count; i++)
        if (dw_languages[i].langId == PRIMARYLANGID(ui)) { current = &dw_languages[i]; return; }
}

const wchar_t *dw_text(DwString id)
{
    const wchar_t *t = current->text[id];
    return t ? t : dw_languages[0].text[id];
}

const char *dw_language_code(void) { return current->code; }

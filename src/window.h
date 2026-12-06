/*
 * Display Warden - the window: what is saved, how things stand, the settings and the buttons.
 *
 * The tray program (main.c) owns all the logic. It fills a DwView and hands it over; the window only
 * shows it and sends the tray window the same WM_COMMAND IDs as the tray menu.
 */
#ifndef DW_WINDOW_H
#define DW_WINDOW_H

#include <windows.h>

#include "topology.h"
#include "ui.h"

/* commands of the tray menu and the window */
enum { ID_INFO = 100, ID_SAVE, ID_RESTORE, ID_AUTO, ID_NOTIFY, ID_STARTUP, ID_LOG, ID_FOLDER, ID_EXIT, ID_OPEN, ID_HIDDEN,
       ID_KEEP, ID_PAUSE, ID_CANCEL_CHANGE };
#define WM_DW_LANGUAGE (WM_APP + 2)   /* wParam: index in dw_languages */
#define WM_DW_OPEN     (WM_APP + 3)   /* from a second start of the program: show the window */

typedef enum { DW_STATE_NONE, DW_STATE_OK, DW_STATE_WAITING, DW_STATE_DIFFERS, DW_STATE_FAILED } DwState;

typedef struct {
    BOOL saved;                        /* a layout is saved */
    DwState state;
    BOOL autoRestore, notify, startup;
    BOOL undone;                       /* a change made by hand was just put back: keep it or pause? */
    BOOL undoneAtStart;                /* ... found at the start, so maybe made while Display Warden was off */
    BOOL changing;                     /* paused while the user changes the screens (Save new layout) */
    wchar_t layout[512];               /* the saved layout in words (nothing saved: the current one) */
    wchar_t savedOn[64];               /* date and time it was saved */
    wchar_t missing[512];              /* DW_STATE_WAITING: the screens that are not there */
    DwScreen screens[DW_MAX_SCREENS];
    int numScreens;
} DwView;

/* Shows the window (creates it the first time) with v and brings it to the front. */
BOOL win_open(HINSTANCE inst, HWND owner, const DwView *v);
/* Creates the window without showing it (for tests/preview.c). */
HWND win_create(HINSTANCE inst, HWND owner, const DwView *v);
void win_update(const DwView *v);                          /* new data, if the window is there */
void win_note(UiMood mood, const wchar_t *head, const wchar_t *text);   /* for a few seconds */
void win_relabel(void);                                    /* the language changed */
BOOL win_visible(void);
void win_destroy(void);
BOOL win_dialog_message(MSG *m);                           /* Tab, Enter, Esc, Alt+letter */
BOOL win_snapshot(const wchar_t *png);                     /* the whole window as a picture */

#endif

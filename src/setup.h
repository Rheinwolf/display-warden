/*
 * Display Warden - the setup (DisplayWarden-setup.exe), which is also the uninstaller (uninstall.exe in
 * the install folder, started with --uninstall).
 *
 * Installs for the current Windows user only: no administrator rights, nothing outside the user's own
 * folders and registry. Command line, for scripts and the tests on GitHub:
 *
 *     DisplayWarden-setup.exe [--quiet] [--dir <folder>] [--no-startup] [--no-menu] [--desktop] [--lang <code>]
 *     uninstall.exe --uninstall [--quiet] [--purge]
 *
 * An update keeps what the installed version has (start with Windows, Start menu entry, desktop
 * shortcut); the options still win. The release names the file DisplayWarden-<version>-setup.exe.
 */
#ifndef DW_SETUP_H
#define DW_SETUP_H

#include <windows.h>

/* For tests/preview.c (setup.c built with -DDW_PREVIEW): the setup window in one of its states as a
 * picture, with a made-up folder. Nothing is installed. */
#define SETUP_PREVIEW_COUNT 8
const wchar_t *setup_preview_name(int i);
BOOL setup_preview(HINSTANCE inst, int i, const wchar_t *png);
HWND setup_preview_window(void);   /* the window setup_preview drew, for a picture of the real thing */

#endif

/*
 * Display Warden - the display layout as data.
 *
 * Everything in here is pure logic: no Windows API calls, only the DISPLAYCONFIG_* structures from
 * <windows.h>. That way the tests in tests/ can check it without real monitors.
 */
#ifndef DW_TOPOLOGY_H
#define DW_TOPOLOGY_H

#include <windows.h>
#include <stddef.h>

#define DW_MAX_ADAPTERS 16
#define DW_PATH_LEN     128   /* adapterDevicePath of DISPLAYCONFIG_ADAPTER_NAME */
#define DW_NAME_LEN     64    /* monitorFriendlyDeviceName of DISPLAYCONFIG_TARGET_DEVICE_NAME */

/* One display configuration, as QueryDisplayConfig returns it, plus what is needed to find the same
 * hardware again after a restart: adapter LUIDs change on every boot, adapter device paths do not. */
typedef struct {
    UINT32 numPaths, numModes, numAdapters;
    DISPLAYCONFIG_PATH_INFO *paths;
    DISPLAYCONFIG_MODE_INFO *modes;
    LUID    adapterLuid[DW_MAX_ADAPTERS];
    wchar_t adapterPath[DW_MAX_ADAPTERS][DW_PATH_LEN];
    wchar_t (*names)[DW_NAME_LEN];   /* friendly monitor name per path, may be empty */
} DwLayout;

void        dw_free(DwLayout *l);
int         dw_adapter_index(const DwLayout *l, LUID luid);            /* -1 if unknown */
const wchar_t *dw_adapter_path(const DwLayout *l, LUID luid);          /* L"?" if unknown */

/* A text that describes the active layout and is the same for the same layout, whatever the LUIDs
 * and source numbers are: one entry per active target (adapter path + target id), its clone group,
 * position, size, refresh rate and rotation, sorted. */
void dw_signature(const DwLayout *l, wchar_t *out, size_t cap);

/* Human-readable: "LG 32UN880 = SONY TV (mirrored) | DELL U2419". mirrored is the word for clones. */
void dw_describe(const DwLayout *l, const wchar_t *mirrored, wchar_t *out, size_t cap);

/* The targets that are plugged in and switched on (targetAvailable), as "path#id;" entries. */
void dw_available(const DwLayout *l, wchar_t *out, size_t cap);

/* Are all active targets of saved in the available list? Missing names go to missing. */
BOOL dw_all_available(const DwLayout *saved, const wchar_t *available, wchar_t *missing, size_t cap);

/* Rewrite the LUIDs in a copy of saved's paths and modes to the LUIDs that current uses for the same
 * adapter paths. Returns FALSE if an adapter of saved is not in current. */
BOOL dw_remap(const DwLayout *saved, const DwLayout *current,
              DISPLAYCONFIG_PATH_INFO *paths, DISPLAYCONFIG_MODE_INFO *modes);

/* One picture on the desktop, for the small map in the window: a screen, or several that mirror each
 * other (members > 1). */
#define DW_MAX_SCREENS 16
typedef struct {
    int x, y, w, h;                     /* position and size on the desktop */
    int members;                        /* how many screens show this picture */
    BOOL primary;                       /* at 0,0: the main screen */
    BOOL present;                       /* every one of its screens is plugged in and on */
    wchar_t name[DW_NAME_LEN * 2];      /* "LG 32UN880 = SONY TV" */
} DwScreen;

/* The pictures of the active layout, in path order. available as from dw_available, or NULL when every
 * screen counts as present. Returns how many were written (at most max). */
int dw_screens(const DwLayout *l, const wchar_t *available, DwScreen *out, int max);

/* Fits the screens into a box of w x h (proportions kept, centered), gap pixels between neighbours.
 * out[i] is relative to the top left of the box. */
void dw_fit(const DwScreen *s, int n, int w, int h, int gap, RECT *out);

/* File format "DWL1". Returns the number of bytes (dw_serialize with buf NULL gives the size). */
size_t dw_serialize(const DwLayout *l, unsigned char *buf);
BOOL   dw_deserialize(DwLayout *l, const unsigned char *buf, size_t len);

#endif

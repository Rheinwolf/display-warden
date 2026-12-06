/* Display Warden - talking to Windows: read the current layout and apply a saved one. */
#include "display.h"
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

static void adapter_path(LUID luid, wchar_t out[DW_PATH_LEN])
{
    DISPLAYCONFIG_ADAPTER_NAME an;
    memset(&an, 0, sizeof(an));
    an.header.type = DISPLAYCONFIG_DEVICE_INFO_GET_ADAPTER_NAME;
    an.header.size = sizeof(an);
    an.header.adapterId = luid;
    out[0] = 0;
    if (DisplayConfigGetDeviceInfo(&an.header) == ERROR_SUCCESS) {
        wcsncpy(out, an.adapterDevicePath, DW_PATH_LEN - 1);
        out[DW_PATH_LEN - 1] = 0;
    }
}

static void target_name(LUID luid, UINT32 id, wchar_t out[DW_NAME_LEN])
{
    DISPLAYCONFIG_TARGET_DEVICE_NAME tn;
    memset(&tn, 0, sizeof(tn));
    tn.header.type = DISPLAYCONFIG_DEVICE_INFO_GET_TARGET_NAME;
    tn.header.size = sizeof(tn);
    tn.header.adapterId = luid;
    tn.header.id = id;
    out[0] = 0;
    if (DisplayConfigGetDeviceInfo(&tn.header) == ERROR_SUCCESS && tn.monitorFriendlyDeviceName[0])
        wcsncpy(out, tn.monitorFriendlyDeviceName, DW_NAME_LEN - 1);
    out[DW_NAME_LEN - 1] = 0;
}

static void add_adapter(DwLayout *l, LUID luid)
{
    if (dw_adapter_index(l, luid) >= 0 || l->numAdapters >= DW_MAX_ADAPTERS) return;
    l->adapterLuid[l->numAdapters] = luid;
    adapter_path(luid, l->adapterPath[l->numAdapters]);
    l->numAdapters++;
}

BOOL dw_query(DwLayout *l, UINT32 flags)
{
    memset(l, 0, sizeof(*l));
    for (int attempt = 0; attempt < 5; attempt++) {      /* the layout can change between the two calls */
        UINT32 np = 0, nm = 0;
        if (GetDisplayConfigBufferSizes(flags, &np, &nm) != ERROR_SUCCESS) return FALSE;
        l->paths = calloc(np ? np : 1, sizeof(*l->paths));
        l->modes = calloc(nm ? nm : 1, sizeof(*l->modes));
        if (!l->paths || !l->modes) { dw_free(l); return FALSE; }
        LONG r = QueryDisplayConfig(flags, &np, l->paths, &nm, l->modes, NULL);
        if (r == ERROR_SUCCESS) {
            l->numPaths = np;
            l->numModes = nm;
            l->names = calloc(np ? np : 1, sizeof(*l->names));
            if (!l->names) { dw_free(l); return FALSE; }
            for (UINT32 i = 0; i < np; i++) {
                add_adapter(l, l->paths[i].sourceInfo.adapterId);
                add_adapter(l, l->paths[i].targetInfo.adapterId);
                if (l->paths[i].flags & DISPLAYCONFIG_PATH_ACTIVE)
                    target_name(l->paths[i].targetInfo.adapterId, l->paths[i].targetInfo.id, l->names[i]);
            }
            for (UINT32 i = 0; i < nm; i++) add_adapter(l, l->modes[i].adapterId);
            return TRUE;
        }
        dw_free(l);
        if (r != ERROR_INSUFFICIENT_BUFFER) return FALSE;
    }
    return FALSE;
}

DwApplyResult dw_apply(const DwLayout *saved)
{
    DwApplyResult res = { DW_APPLY_FAILED, 0, 0, 0 };
    DwLayout cur;
    if (!dw_query(&cur, QDC_ALL_PATHS)) return res;

    UINT32 np = saved->numPaths, nm = saved->numModes;
    DISPLAYCONFIG_PATH_INFO *p = calloc(np, sizeof(*p));
    DISPLAYCONFIG_MODE_INFO *m = calloc(nm ? nm : 1, sizeof(*m));
    if (!p || !m) { free(p); free(m); dw_free(&cur); return res; }

    BOOL mapped = dw_remap(saved, &cur, p, m);
    dw_free(&cur);
    if (!mapped) { res.status = DW_APPLY_NO_ADAPTER; free(p); free(m); return res; }

    const UINT32 full = SDC_APPLY | SDC_USE_SUPPLIED_DISPLAY_CONFIG | SDC_SAVE_TO_DATABASE | SDC_ALLOW_CHANGES;
    res.full = SetDisplayConfig(np, p, nm, m, full);
    if (res.full == ERROR_SUCCESS) {
        res.status = DW_APPLY_OK;
    } else {
        /* Plan B: only the topology (which screens are on, which ones mirror which), with the modes
         * Windows has in its own database; then try the full layout once more. */
        for (UINT32 i = 0; i < np; i++) {
            p[i].sourceInfo.modeInfoIdx = DISPLAYCONFIG_PATH_MODE_IDX_INVALID;
            p[i].targetInfo.modeInfoIdx = DISPLAYCONFIG_PATH_MODE_IDX_INVALID;
        }
        res.topology = SetDisplayConfig(np, p, 0, NULL, SDC_APPLY | SDC_TOPOLOGY_SUPPLIED | SDC_ALLOW_PATH_ORDER_CHANGES);
        if (res.topology == ERROR_SUCCESS) {
            Sleep(1500);
            dw_query(&cur, QDC_ALL_PATHS);
            DISPLAYCONFIG_PATH_INFO *p2 = calloc(np, sizeof(*p2));
            if (p2 && dw_remap(saved, &cur, p2, m)) res.retry = SetDisplayConfig(np, p2, nm, m, full);
            free(p2);
            dw_free(&cur);
            res.status = res.retry == ERROR_SUCCESS ? DW_APPLY_OK : DW_APPLY_TOPOLOGY_ONLY;
        }
    }
    free(p);
    free(m);
    return res;
}

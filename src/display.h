/* Display Warden - talking to Windows: read the current layout and apply a saved one. */
#ifndef DW_DISPLAY_H
#define DW_DISPLAY_H

#include "topology.h"

typedef enum {
    DW_APPLY_OK,            /* the saved layout is set */
    DW_APPLY_TOPOLOGY_ONLY, /* which screens are on and mirrored is set, modes or positions are not */
    DW_APPLY_NO_ADAPTER,    /* a graphics card of the saved layout is not there */
    DW_APPLY_FAILED
} DwApplyStatus;

typedef struct {
    DwApplyStatus status;
    LONG full, topology, retry;   /* results of the SetDisplayConfig calls, for the log */
} DwApplyResult;

/* QDC_ONLY_ACTIVE_PATHS for the layout to save, QDC_ALL_PATHS to see what is plugged in. */
BOOL dw_query(DwLayout *l, UINT32 flags);
DwApplyResult dw_apply(const DwLayout *saved);

#endif

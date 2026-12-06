/* Display Warden - the display layout as data. See topology.h. */
#include "topology.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#define ACTIVE(p) (((p)->flags & DISPLAYCONFIG_PATH_ACTIVE) != 0)

static BOOL same_luid(LUID a, LUID b) { return a.LowPart == b.LowPart && a.HighPart == b.HighPart; }

static void append(wchar_t *out, size_t cap, const wchar_t *s)
{
    size_t n = wcslen(out);
    if (n + 1 >= cap) return;
    wcsncat(out, s, cap - n - 1);
}

void dw_free(DwLayout *l)
{
    free(l->paths);
    free(l->modes);
    free(l->names);
    memset(l, 0, sizeof(*l));
}

int dw_adapter_index(const DwLayout *l, LUID luid)
{
    for (UINT32 i = 0; i < l->numAdapters; i++)
        if (same_luid(l->adapterLuid[i], luid)) return (int)i;
    return -1;
}

const wchar_t *dw_adapter_path(const DwLayout *l, LUID luid)
{
    int i = dw_adapter_index(l, luid);
    return i >= 0 ? l->adapterPath[i] : L"?";
}

static void target_key(const DwLayout *l, const DISPLAYCONFIG_PATH_INFO *p, wchar_t *out, size_t cap)
{
    _snwprintf(out, cap, L"%ls#%u", dw_adapter_path(l, p->targetInfo.adapterId), p->targetInfo.id);
    out[cap - 1] = 0;
}

static BOOL same_source(const DISPLAYCONFIG_PATH_INFO *a, const DISPLAYCONFIG_PATH_INFO *b)
{
    return a->sourceInfo.id == b->sourceInfo.id && same_luid(a->sourceInfo.adapterId, b->sourceInfo.adapterId);
}

typedef struct { wchar_t text[DW_PATH_LEN * 2 + 96]; } Entry;
static int cmp_entry(const void *a, const void *b) { return wcscmp(((const Entry *)a)->text, ((const Entry *)b)->text); }

void dw_signature(const DwLayout *l, wchar_t *out, size_t cap)
{
    UINT32 n = 0, cnt = l->numPaths ? l->numPaths : 1;
    Entry *e = calloc(cnt, sizeof(Entry));
    wchar_t (*key)[DW_PATH_LEN + 16] = calloc(cnt, sizeof(*key));
    UINT32 *idx = calloc(cnt, sizeof(UINT32));
    out[0] = 0;
    if (!e || !key || !idx) goto done;

    for (UINT32 i = 0; i < l->numPaths; i++) {
        if (!ACTIVE(&l->paths[i])) continue;
        target_key(l, &l->paths[i], key[n], DW_PATH_LEN + 16);
        idx[n++] = i;
    }
    for (UINT32 a = 0; a < n; a++) {
        const DISPLAYCONFIG_PATH_INFO *p = &l->paths[idx[a]];
        /* clone group: the smallest target key of all targets that show the same source */
        const wchar_t *group = key[a];
        for (UINT32 b = 0; b < n; b++)
            if (same_source(&l->paths[idx[b]], p) && wcscmp(key[b], group) < 0) group = key[b];

        int x = 0, y = 0;
        UINT32 w = 0, h = 0, hz = 0;
        UINT32 mi = p->sourceInfo.modeInfoIdx;
        if (mi != DISPLAYCONFIG_PATH_MODE_IDX_INVALID && mi < l->numModes &&
            l->modes[mi].infoType == DISPLAYCONFIG_MODE_INFO_TYPE_SOURCE) {
            const DISPLAYCONFIG_SOURCE_MODE *sm = &l->modes[mi].sourceMode;
            x = sm->position.x; y = sm->position.y; w = sm->width; h = sm->height;
        }
        const DISPLAYCONFIG_RATIONAL *r = &p->targetInfo.refreshRate;
        if (r->Denominator) hz = (UINT32)(((unsigned long long)r->Numerator + r->Denominator / 2) / r->Denominator);
        _snwprintf(e[a].text, sizeof(e[a].text) / sizeof(wchar_t), L"%ls|%ls|%d,%d,%ux%u|%uHz|r%d",
                   key[a], group, x, y, w, h, hz, (int)p->targetInfo.rotation);
        e[a].text[sizeof(e[a].text) / sizeof(wchar_t) - 1] = 0;
    }
    qsort(e, n, sizeof(Entry), cmp_entry);
    for (UINT32 a = 0; a < n; a++) { append(out, cap, e[a].text); append(out, cap, L";"); }
done:
    free(e); free(key); free(idx);
}

void dw_describe(const DwLayout *l, const wchar_t *mirrored, wchar_t *out, size_t cap)
{
    out[0] = 0;
    BOOL *done = calloc(l->numPaths ? l->numPaths : 1, sizeof(BOOL));
    if (!done) return;
    for (UINT32 i = 0; i < l->numPaths; i++) {
        if (done[i] || !ACTIVE(&l->paths[i])) continue;
        if (out[0]) append(out, cap, L"  |  ");
        int members = 0;
        for (UINT32 j = i; j < l->numPaths; j++) {
            if (done[j] || !ACTIVE(&l->paths[j]) || !same_source(&l->paths[i], &l->paths[j])) continue;
            if (members++) append(out, cap, L" = ");
            if (l->names && l->names[j][0]) append(out, cap, l->names[j]);
            else { wchar_t d[32]; _snwprintf(d, 32, L"#%u", l->paths[j].targetInfo.id); d[31] = 0; append(out, cap, d); }
            done[j] = TRUE;
        }
        if (members > 1) { append(out, cap, L" "); append(out, cap, mirrored); }
    }
    free(done);
}

void dw_available(const DwLayout *l, wchar_t *out, size_t cap)
{
    out[0] = 0;
    for (UINT32 i = 0; i < l->numPaths; i++) {
        if (!l->paths[i].targetInfo.targetAvailable) continue;
        wchar_t k[DW_PATH_LEN + 20];
        target_key(l, &l->paths[i], k, DW_PATH_LEN + 16);
        wcscat(k, L";");
        if (!wcsstr(out, k)) append(out, cap, k);
    }
}

/* Is the target of p in the available list? Whole entries only: "...#1;" must not match in "...#11;". */
static BOOL is_available(const DwLayout *l, const DISPLAYCONFIG_PATH_INFO *p, const wchar_t *available)
{
    wchar_t k[DW_PATH_LEN + 20];
    target_key(l, p, k, DW_PATH_LEN + 16);
    wcscat(k, L";");
    size_t klen = wcslen(k);
    for (const wchar_t *s = available; *s; ) {
        const wchar_t *end = wcschr(s, L';');
        size_t len = end ? (size_t)(end - s + 1) : wcslen(s);
        if (len == klen && wcsncmp(s, k, len) == 0) return TRUE;
        s += len;
    }
    return FALSE;
}

BOOL dw_all_available(const DwLayout *saved, const wchar_t *available, wchar_t *missing, size_t cap)
{
    BOOL ok = TRUE;
    missing[0] = 0;
    for (UINT32 i = 0; i < saved->numPaths; i++) {
        if (!ACTIVE(&saved->paths[i])) continue;
        if (!is_available(saved, &saved->paths[i], available)) {
            ok = FALSE;
            if (missing[0]) append(missing, cap, L", ");
            append(missing, cap, saved->names && saved->names[i][0] ? saved->names[i] : L"?");
        }
    }
    return ok;
}

int dw_screens(const DwLayout *l, const wchar_t *available, DwScreen *out, int max)
{
    int n = 0;
    BOOL *done = calloc(l->numPaths ? l->numPaths : 1, sizeof(BOOL));
    if (!done) return 0;
    for (UINT32 i = 0; i < l->numPaths && n < max; i++) {
        if (done[i] || !ACTIVE(&l->paths[i])) continue;
        DwScreen *s = &out[n++];
        memset(s, 0, sizeof(*s));
        s->present = TRUE;
        UINT32 mi = l->paths[i].sourceInfo.modeInfoIdx;
        if (mi != DISPLAYCONFIG_PATH_MODE_IDX_INVALID && mi < l->numModes &&
            l->modes[mi].infoType == DISPLAYCONFIG_MODE_INFO_TYPE_SOURCE) {
            const DISPLAYCONFIG_SOURCE_MODE *sm = &l->modes[mi].sourceMode;
            s->x = sm->position.x; s->y = sm->position.y; s->w = (int)sm->width; s->h = (int)sm->height;
        }
        for (UINT32 j = i; j < l->numPaths; j++) {
            if (done[j] || !ACTIVE(&l->paths[j]) || !same_source(&l->paths[i], &l->paths[j])) continue;
            done[j] = TRUE;
            if (s->members++) append(s->name, DW_NAME_LEN * 2, L" = ");
            if (l->names && l->names[j][0]) append(s->name, DW_NAME_LEN * 2, l->names[j]);
            else { wchar_t d[32]; _snwprintf(d, 32, L"#%u", l->paths[j].targetInfo.id); d[31] = 0; append(s->name, DW_NAME_LEN * 2, d); }
            if (available && !is_available(l, &l->paths[j], available)) s->present = FALSE;
        }
    }
    free(done);
    /* a picture without a source mode (should not happen): put it to the right of the others */
    int right = 0;
    for (int i = 0; i < n; i++)
        if (out[i].w > 0 && out[i].h > 0 && out[i].x + out[i].w > right) right = out[i].x + out[i].w;
    for (int i = 0; i < n; i++)
        if (out[i].w <= 0 || out[i].h <= 0) {
            out[i].x = right; out[i].y = 0; out[i].w = 1920; out[i].h = 1080;
            right += 1920;
        }
    for (int i = 0; i < n; i++) out[i].primary = out[i].x == 0 && out[i].y == 0;
    return n;
}

void dw_fit(const DwScreen *s, int n, int w, int h, int gap, RECT *out)
{
    if (n <= 0) return;
    long long minx = s[0].x, miny = s[0].y, maxx = (long long)s[0].x + s[0].w, maxy = (long long)s[0].y + s[0].h;
    for (int i = 1; i < n; i++) {
        if (s[i].x < minx) minx = s[i].x;
        if (s[i].y < miny) miny = s[i].y;
        if ((long long)s[i].x + s[i].w > maxx) maxx = (long long)s[i].x + s[i].w;
        if ((long long)s[i].y + s[i].h > maxy) maxy = (long long)s[i].y + s[i].h;
    }
    double bw = (double)(maxx - minx), bh = (double)(maxy - miny);
    if (bw < 1) bw = 1;
    if (bh < 1) bh = 1;
    double k = (double)w / bw < (double)h / bh ? (double)w / bw : (double)h / bh;
    double ox = (w - bw * k) / 2, oy = (h - bh * k) / 2;
    int half = gap / 2;
    for (int i = 0; i < n; i++) {
        RECT r;
        r.left = (LONG)(ox + (s[i].x - minx) * k + 0.5);
        r.top = (LONG)(oy + (s[i].y - miny) * k + 0.5);
        r.right = (LONG)(ox + (s[i].x - minx + s[i].w) * k + 0.5);
        r.bottom = (LONG)(oy + (s[i].y - miny + s[i].h) * k + 0.5);
        /* the gap only where there is room for it: a tiny screen keeps at least 4 pixels */
        if (r.right - r.left > 2 * half + 4) { r.left += half; r.right -= half; }
        if (r.bottom - r.top > 2 * half + 4) { r.top += half; r.bottom -= half; }
        out[i] = r;
    }
}

static BOOL map_luid(const DwLayout *saved, const DwLayout *current, LUID *luid)
{
    int si = dw_adapter_index(saved, *luid);
    if (si < 0) return FALSE;
    for (UINT32 i = 0; i < current->numAdapters; i++)
        if (current->adapterPath[i][0] && wcscmp(current->adapterPath[i], saved->adapterPath[si]) == 0) {
            *luid = current->adapterLuid[i];
            return TRUE;
        }
    return FALSE;
}

BOOL dw_remap(const DwLayout *saved, const DwLayout *current,
              DISPLAYCONFIG_PATH_INFO *paths, DISPLAYCONFIG_MODE_INFO *modes)
{
    BOOL ok = TRUE;
    memcpy(paths, saved->paths, saved->numPaths * sizeof(*paths));
    if (saved->numModes) memcpy(modes, saved->modes, saved->numModes * sizeof(*modes));
    for (UINT32 i = 0; i < saved->numPaths; i++) {
        ok &= map_luid(saved, current, &paths[i].sourceInfo.adapterId);
        ok &= map_luid(saved, current, &paths[i].targetInfo.adapterId);
        paths[i].flags |= DISPLAYCONFIG_PATH_ACTIVE;
    }
    for (UINT32 i = 0; i < saved->numModes; i++) ok &= map_luid(saved, current, &modes[i].adapterId);
    return ok;
}

/* ---- file format ------------------------------------------------------------------------------ */
#define MAGIC 0x314C5744u   /* "DWL1" */

typedef struct {
    UINT32 magic, pathSize, modeSize, numPaths, numModes, numAdapters;
} Header;

size_t dw_serialize(const DwLayout *l, unsigned char *buf)
{
    size_t size = sizeof(Header)
        + l->numPaths * sizeof(DISPLAYCONFIG_PATH_INFO)
        + l->numModes * sizeof(DISPLAYCONFIG_MODE_INFO)
        + DW_MAX_ADAPTERS * sizeof(LUID)
        + sizeof(l->adapterPath)
        + l->numPaths * sizeof(wchar_t) * DW_NAME_LEN;
    if (!buf) return size;
    Header h = { MAGIC, sizeof(DISPLAYCONFIG_PATH_INFO), sizeof(DISPLAYCONFIG_MODE_INFO),
                 l->numPaths, l->numModes, l->numAdapters };
    unsigned char *p = buf;
#define PUT(src, n) do { memcpy(p, (src), (n)); p += (n); } while (0)
    PUT(&h, sizeof(h));
    PUT(l->paths, l->numPaths * sizeof(DISPLAYCONFIG_PATH_INFO));
    if (l->numModes) PUT(l->modes, l->numModes * sizeof(DISPLAYCONFIG_MODE_INFO));
    PUT(l->adapterLuid, DW_MAX_ADAPTERS * sizeof(LUID));
    PUT(l->adapterPath, sizeof(l->adapterPath));
    if (l->names) PUT(l->names, l->numPaths * sizeof(wchar_t) * DW_NAME_LEN);
    else { memset(p, 0, l->numPaths * sizeof(wchar_t) * DW_NAME_LEN); p += l->numPaths * sizeof(wchar_t) * DW_NAME_LEN; }
#undef PUT
    return (size_t)(p - buf);
}

BOOL dw_deserialize(DwLayout *l, const unsigned char *buf, size_t len)
{
    memset(l, 0, sizeof(*l));
    Header h;
    if (len < sizeof(h)) return FALSE;
    memcpy(&h, buf, sizeof(h));
    if (h.magic != MAGIC || h.pathSize != sizeof(DISPLAYCONFIG_PATH_INFO) || h.modeSize != sizeof(DISPLAYCONFIG_MODE_INFO) ||
        h.numPaths == 0 || h.numPaths > 256 || h.numModes > 1024 || h.numAdapters > DW_MAX_ADAPTERS)
        return FALSE;
    l->numPaths = h.numPaths; l->numModes = h.numModes; l->numAdapters = h.numAdapters;
    if (dw_serialize(l, NULL) != len) { memset(l, 0, sizeof(*l)); return FALSE; }

    l->paths = calloc(h.numPaths, sizeof(*l->paths));
    l->modes = calloc(h.numModes ? h.numModes : 1, sizeof(*l->modes));
    l->names = calloc(h.numPaths, sizeof(*l->names));
    if (!l->paths || !l->modes || !l->names) { dw_free(l); return FALSE; }

    const unsigned char *p = buf + sizeof(h);
#define GET(dst, n) do { memcpy((dst), p, (n)); p += (n); } while (0)
    GET(l->paths, h.numPaths * sizeof(*l->paths));
    if (h.numModes) GET(l->modes, h.numModes * sizeof(*l->modes));
    GET(l->adapterLuid, DW_MAX_ADAPTERS * sizeof(LUID));
    GET(l->adapterPath, sizeof(l->adapterPath));
    GET(l->names, h.numPaths * sizeof(*l->names));
#undef GET
    /* never trust strings from a file to be terminated */
    for (UINT32 i = 0; i < DW_MAX_ADAPTERS; i++) l->adapterPath[i][DW_PATH_LEN - 1] = 0;
    for (UINT32 i = 0; i < h.numPaths; i++) l->names[i][DW_NAME_LEN - 1] = 0;
    /* mode indexes must point into the mode table */
    for (UINT32 i = 0; i < h.numPaths; i++) {
        UINT32 s = l->paths[i].sourceInfo.modeInfoIdx, t = l->paths[i].targetInfo.modeInfoIdx;
        if ((s != DISPLAYCONFIG_PATH_MODE_IDX_INVALID && s >= h.numModes) ||
            (t != DISPLAYCONFIG_PATH_MODE_IDX_INVALID && t >= h.numModes)) { dw_free(l); return FALSE; }
    }
    return TRUE;
}

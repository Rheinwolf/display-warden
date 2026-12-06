/*
 * Tests for src/topology.c: the layout as data, without real monitors.
 *
 * The made-up PC: one graphics card with a 4K main monitor (target 10) that is mirrored to a 4K TV
 * (target 20), and a second monitor (target 30) to the right of it.
 */
#include "../src/topology.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

static int failed, passed;

#define CHECK(cond) do { \
    if (cond) passed++; \
    else { failed++; fprintf(stderr, "FAILED %s:%d: %s\n", __FILE__, __LINE__, #cond); } \
} while (0)

static const wchar_t *GPU = L"\\\\?\\PCI#VEN_10DE&DEV_2504#gpu0";
static const wchar_t *GPU2 = L"\\\\?\\PCI#VEN_8086&DEV_4680#igpu";

static LUID luid(DWORD low) { LUID l = { low, 0 }; return l; }

typedef struct { UINT32 target, source; int x, y; UINT32 w, h, hz1000; BOOL available, active; const wchar_t *name; } Spec;

/* Builds a layout: one path per spec, one source mode per distinct source. */
static DwLayout make(LUID adapter, const wchar_t *adapterPath, const Spec *s, int n)
{
    DwLayout l;
    memset(&l, 0, sizeof(l));
    l.numPaths = (UINT32)n;
    l.paths = calloc(n, sizeof(*l.paths));
    l.modes = calloc(n, sizeof(*l.modes));
    l.names = calloc(n, sizeof(*l.names));
    l.numAdapters = 1;
    l.adapterLuid[0] = adapter;
    wcsncpy(l.adapterPath[0], adapterPath, DW_PATH_LEN - 1);
    for (int i = 0; i < n; i++) {
        DISPLAYCONFIG_PATH_INFO *p = &l.paths[i];
        p->sourceInfo.adapterId = adapter;
        p->sourceInfo.id = s[i].source;
        p->targetInfo.adapterId = adapter;
        p->targetInfo.id = s[i].target;
        p->targetInfo.rotation = DISPLAYCONFIG_ROTATION_IDENTITY;
        p->targetInfo.refreshRate.Numerator = s[i].hz1000;
        p->targetInfo.refreshRate.Denominator = 1000;
        p->targetInfo.targetAvailable = s[i].available;
        p->targetInfo.modeInfoIdx = DISPLAYCONFIG_PATH_MODE_IDX_INVALID;
        p->flags = s[i].active ? DISPLAYCONFIG_PATH_ACTIVE : 0;
        if (s[i].name) wcsncpy(l.names[i], s[i].name, DW_NAME_LEN - 1);
        /* reuse the mode of a source that is already there (that is what a clone looks like) */
        UINT32 mi = DISPLAYCONFIG_PATH_MODE_IDX_INVALID;
        for (int j = 0; j < i; j++)
            if (s[j].source == s[i].source) mi = l.paths[j].sourceInfo.modeInfoIdx;
        if (mi == DISPLAYCONFIG_PATH_MODE_IDX_INVALID) {
            mi = l.numModes++;
            l.modes[mi].infoType = DISPLAYCONFIG_MODE_INFO_TYPE_SOURCE;
            l.modes[mi].id = s[i].source;
            l.modes[mi].adapterId = adapter;
            l.modes[mi].sourceMode.width = s[i].w;
            l.modes[mi].sourceMode.height = s[i].h;
            l.modes[mi].sourceMode.position.x = s[i].x;
            l.modes[mi].sourceMode.position.y = s[i].y;
        }
        p->sourceInfo.modeInfoIdx = mi;
    }
    return l;
}

static const Spec SETUP[] = {
    { 10, 0, 0,    0, 3840, 2160, 60000, TRUE, TRUE, L"Main 4K" },
    { 20, 0, 0,    0, 3840, 2160, 60000, TRUE, TRUE, L"TV" },
    { 30, 1, 3840, 0, 1920, 1080, 59940, TRUE, TRUE, L"Second" },
};

static void sig(const DwLayout *l, wchar_t *out) { dw_signature(l, out, 4096); }

static void test_signature(void)
{
    static wchar_t a[4096], b[4096];
    DwLayout saved = make(luid(1), GPU, SETUP, 3);
    sig(&saved, a);
    CHECK(wcslen(a) > 0);
    CHECK(wcsstr(a, L"#20|") != NULL);
    CHECK(wcsstr(a, L"|60Hz|") != NULL);            /* 59.94 Hz and 60 Hz both count as 60 */

    /* after a restart: other LUID, other source numbers, other order: still the same layout */
    Spec other[] = { SETUP[2], SETUP[1], SETUP[0] };
    other[0].source = 0; other[1].source = 2; other[2].source = 2;
    DwLayout same = make(luid(77), GPU, other, 3);
    sig(&same, b);
    CHECK(wcscmp(a, b) == 0);
    dw_free(&same);

    /* the second monitor moved to the left: different */
    Spec moved[3] = { SETUP[0], SETUP[1], SETUP[2] };
    moved[2].x = -1920;
    DwLayout m = make(luid(1), GPU, moved, 3);
    sig(&m, b);
    CHECK(wcscmp(a, b) != 0);
    dw_free(&m);

    /* what Windows does when the main monitor comes back: the TV is no longer mirrored, it extends */
    Spec extended[3] = { SETUP[0], SETUP[1], SETUP[2] };
    extended[1].source = 2;
    DwLayout e = make(luid(1), GPU, extended, 3);
    sig(&e, b);
    CHECK(wcscmp(a, b) != 0);
    dw_free(&e);

    /* inactive paths do not count */
    Spec withInactive[4] = { SETUP[0], SETUP[1], SETUP[2], { 40, 3, 0, 0, 0, 0, 0, TRUE, FALSE, L"Off" } };
    DwLayout i = make(luid(1), GPU, withInactive, 4);
    sig(&i, b);
    CHECK(wcscmp(a, b) == 0);
    dw_free(&i);
    dw_free(&saved);
}

static void test_describe(void)
{
    static wchar_t d[512];
    DwLayout l = make(luid(1), GPU, SETUP, 3);
    dw_describe(&l, L"(mirrored)", d, 512);
    CHECK(wcscmp(d, L"Main 4K = TV (mirrored)  |  Second") == 0);
    /* a screen without a name gets its number */
    l.names[2][0] = 0;
    dw_describe(&l, L"(mirrored)", d, 512);
    CHECK(wcsstr(d, L"#30") != NULL);
    /* a short buffer is cut, never overrun */
    wchar_t small[8];
    dw_describe(&l, L"(mirrored)", small, 8);
    CHECK(wcslen(small) < 8);
    dw_free(&l);
}

static void test_available(void)
{
    static wchar_t avail[4096], missing[256];
    DwLayout saved = make(luid(1), GPU, SETUP, 3);

    /* QDC_ALL_PATHS while the TV is off: its target is there but not available */
    Spec now[3] = { SETUP[0], SETUP[1], SETUP[2] };
    now[1].available = FALSE;
    now[1].active = FALSE;
    DwLayout all = make(luid(5), GPU, now, 3);
    dw_available(&all, avail, 4096);
    CHECK(!dw_all_available(&saved, avail, missing, 256));
    CHECK(wcscmp(missing, L"TV") == 0);
    dw_free(&all);

    /* everything on again */
    DwLayout on = make(luid(5), GPU, SETUP, 3);
    dw_available(&on, avail, 4096);
    CHECK(dw_all_available(&saved, avail, missing, 256));
    CHECK(missing[0] == 0);
    dw_free(&on);

    /* target 1 must not be found inside target 11 */
    Spec one[] = { { 1, 0, 0, 0, 1920, 1080, 60000, TRUE, TRUE, L"One" } };
    Spec eleven[] = { { 11, 0, 0, 0, 1920, 1080, 60000, TRUE, TRUE, L"Eleven" } };
    DwLayout s1 = make(luid(1), GPU, one, 1), a11 = make(luid(1), GPU, eleven, 1);
    dw_available(&a11, avail, 4096);
    CHECK(!dw_all_available(&s1, avail, missing, 256));
    dw_free(&s1);
    dw_free(&a11);
    dw_free(&saved);
}

static void test_remap(void)
{
    DwLayout saved = make(luid(1), GPU, SETUP, 3);
    DwLayout current = make(luid(99), GPU, SETUP, 3);
    DISPLAYCONFIG_PATH_INFO p[3];
    DISPLAYCONFIG_MODE_INFO m[3];
    CHECK(dw_remap(&saved, &current, p, m));
    CHECK(p[0].sourceInfo.adapterId.LowPart == 99 && p[2].targetInfo.adapterId.LowPart == 99);
    CHECK(m[0].adapterId.LowPart == 99 && m[1].adapterId.LowPart == 99);
    CHECK(p[1].flags & DISPLAYCONFIG_PATH_ACTIVE);
    CHECK(saved.paths[0].sourceInfo.adapterId.LowPart == 1);   /* the saved layout itself stays as it is */

    /* a different graphics card: refuse rather than send Windows a wrong layout */
    DwLayout otherCard = make(luid(99), GPU2, SETUP, 3);
    CHECK(!dw_remap(&saved, &otherCard, p, m));
    dw_free(&otherCard);
    dw_free(&current);
    dw_free(&saved);
}

static void test_file(void)
{
    static wchar_t a[4096], b[4096];
    DwLayout saved = make(luid(1), GPU, SETUP, 3);
    size_t size = dw_serialize(&saved, NULL);
    unsigned char *buf = malloc(size);
    CHECK(dw_serialize(&saved, buf) == size);

    DwLayout back;
    CHECK(dw_deserialize(&back, buf, size));
    sig(&saved, a);
    sig(&back, b);
    CHECK(wcscmp(a, b) == 0);
    CHECK(wcscmp(back.names[1], L"TV") == 0);
    CHECK(wcscmp(back.adapterPath[0], GPU) == 0);
    dw_free(&back);

    /* broken files are refused, not half read */
    CHECK(!dw_deserialize(&back, buf, size - 1));
    CHECK(!dw_deserialize(&back, buf, 3));
    unsigned char *bad = malloc(size);
    memcpy(bad, buf, size);
    bad[0] ^= 0xFF;                                             /* wrong magic */
    CHECK(!dw_deserialize(&back, bad, size));

    /* a mode index that points outside the mode table */
    DwLayout evil = make(luid(1), GPU, SETUP, 3);
    evil.paths[0].sourceInfo.modeInfoIdx = 500;
    size_t es = dw_serialize(&evil, NULL);
    unsigned char *ebuf = malloc(es);
    dw_serialize(&evil, ebuf);
    CHECK(!dw_deserialize(&back, ebuf, es));

    /* names without an end are cut at the right place */
    for (int i = 0; i < DW_NAME_LEN; i++) evil.names[1][i] = L'X';
    evil.paths[0].sourceInfo.modeInfoIdx = 0;
    dw_serialize(&evil, ebuf);
    CHECK(dw_deserialize(&back, ebuf, es));
    CHECK(wcslen(back.names[1]) == DW_NAME_LEN - 1);
    dw_free(&back);

    free(ebuf);
    free(bad);
    free(buf);
    dw_free(&evil);
    dw_free(&saved);
}

static void test_screens(void)
{
    static wchar_t avail[4096];
    DwScreen s[DW_MAX_SCREENS];
    DwLayout saved = make(luid(1), GPU, SETUP, 3);

    /* the mirrored pair is one picture with two members, the second monitor another */
    int n = dw_screens(&saved, NULL, s, DW_MAX_SCREENS);
    CHECK(n == 2);
    CHECK(s[0].members == 2 && s[0].primary && s[0].present);
    CHECK(wcscmp(s[0].name, L"Main 4K = TV") == 0);
    CHECK(s[1].members == 1 && !s[1].primary && s[1].x == 3840 && s[1].w == 1920);

    /* the TV off: its picture counts as missing, the other one not */
    Spec now[3] = { SETUP[0], SETUP[1], SETUP[2] };
    now[1].available = FALSE;
    DwLayout all = make(luid(5), GPU, now, 3);
    dw_available(&all, avail, 4096);
    n = dw_screens(&saved, avail, s, DW_MAX_SCREENS);
    CHECK(n == 2 && !s[0].present && s[1].present);
    dw_free(&all);

    /* never more than max */
    CHECK(dw_screens(&saved, NULL, s, 1) == 1);

    /* fitted into 120 x 60: 5760 x 2160 becomes 120 x 45, centered, proportions kept */
    RECT r[2];
    n = dw_screens(&saved, NULL, s, DW_MAX_SCREENS);
    dw_fit(s, n, 120, 60, 0, r);
    CHECK(r[0].left == 0 && r[1].right == 120);
    CHECK(r[0].top == 8 && r[0].bottom == 53);           /* (60 - 45) / 2 = 7.5 */
    CHECK(r[0].right == r[1].left);                       /* side by side, no gap asked for */
    CHECK(r[1].bottom - r[1].top < r[0].bottom - r[0].top);
    dw_fit(s, n, 120, 60, 4, r);
    CHECK(r[1].left - r[0].right == 4);
    dw_free(&saved);
}

int main(void)
{
    test_signature();
    test_describe();
    test_available();
    test_remap();
    test_file();
    test_screens();
    printf("%d passed, %d failed\n", passed, failed);
    return failed ? 1 : 0;
}

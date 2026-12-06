/* Display Warden - the look of its windows. See ui.h. */
#include "ui.h"

#include <stdlib.h>
#include <string.h>
#include <wchar.h>

#include "strings.h"

float ui_k = 1.0f;
BOOL ui_rtl = FALSE;
float ui_force_scale = 0;
BOOL ui_own_border = TRUE;
UiFonts ui_font;

static ULONG_PTR g_token;
static HDC g_measure;
static char g_lang[16] = "en";
static GpFontFamily *g_titleFamily;
static INT g_titleStyle;
static GpBitmap *g_grain;
static int g_menuCurrent = -1;
static HBRUSH g_menuBrush;

int ui_s(float v) { v *= ui_k; return (int)(v >= 0 ? v + 0.5f : v - 0.5f); }
float ui_f(float v) { return v * ui_k; }

static COLORREF rgb(ARGB c) { return RGB((c >> 16) & 0xFF, (c >> 8) & 0xFF, c & 0xFF); }
static ARGB alpha(ARGB c, int a) { return ((ARGB)(a < 0 ? 0 : a > 255 ? 255 : a) << 24) | (c & 0xFFFFFFu); }
static int clamp255(float v) { return v < 0 ? 0 : v > 255 ? 255 : (int)v; }
static ARGB shade(ARGB c, float f)
{
    return (c & 0xFF000000u) | ((ARGB)clamp255(((c >> 16) & 0xFF) * f) << 16) |
           ((ARGB)clamp255(((c >> 8) & 0xFF) * f) << 8) | (ARGB)clamp255((c & 0xFF) * f);
}
#define ARGB_OF(a, r, g, b) (((ARGB)(a) << 24) | ((ARGB)(r) << 16) | ((ARGB)(g) << 8) | (ARGB)(b))

/* ---- fonts ------------------------------------------------------------------------------------- */
static int CALLBACK font_found(const LOGFONTW *lf, const TEXTMETRICW *tm, DWORD type, LPARAM p)
{
    (void)lf; (void)tm; (void)type;
    *(BOOL *)p = TRUE;
    return 0;
}

static BOOL font_exists(const wchar_t *face)
{
    LOGFONTW lf;
    BOOL found = FALSE;
    memset(&lf, 0, sizeof(lf));
    lf.lfCharSet = DEFAULT_CHARSET;
    wcsncpy(lf.lfFaceName, face, LF_FACESIZE - 1);
    EnumFontFamiliesExW(g_measure, &lf, font_found, (LPARAM)&found, 0);
    return found;
}

static HFONT make_font(const wchar_t *face, float pt, BOOL strong)
{
    wchar_t semi[LF_FACESIZE];
    int px = -(int)(pt * 96.0f / 72.0f * ui_k + 0.5f);
    int weight = FW_NORMAL;
    if (strong) {
        _snwprintf(semi, LF_FACESIZE, L"%ls Semibold", face);
        semi[LF_FACESIZE - 1] = 0;
        if (font_exists(semi)) face = semi;
        else weight = FW_BOLD;
    }
    return CreateFontW(px, 0, 0, 0, weight, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                       CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE, face);
}

static void free_fonts(void)
{
    HFONT *all[] = { &ui_font.kicker, &ui_font.body, &ui_font.small, &ui_font.label, &ui_font.step,
                     &ui_font.heading, &ui_font.button, &ui_font.bold, &ui_font.menu };
    for (size_t i = 0; i < sizeof(all) / sizeof(all[0]); i++)
        if (*all[i]) { DeleteObject(*all[i]); *all[i] = NULL; }
}

static void make_fonts(void)
{
    const wchar_t *face = L"Segoe UI";
    const wchar_t *cjk[3] = { NULL, NULL, NULL };
    BOOL indic = FALSE, script = FALSE;
    if (!strcmp(g_lang, "zh-Hans")) { cjk[0] = L"Microsoft YaHei UI"; cjk[1] = L"Microsoft YaHei"; cjk[2] = L"SimHei"; }
    else if (!strcmp(g_lang, "ja")) { cjk[0] = L"Yu Gothic UI"; cjk[1] = L"Meiryo UI"; cjk[2] = L"MS UI Gothic"; }
    else if (!strcmp(g_lang, "hi") || !strcmp(g_lang, "bn")) indic = TRUE;
    else if (!strcmp(g_lang, "ar") || !strcmp(g_lang, "ur")) script = TRUE;
    for (int i = 0; i < 3 && cjk[i]; i++)
        if (font_exists(cjk[i])) { face = cjk[i]; break; }
    if (indic && font_exists(L"Nirmala UI")) face = L"Nirmala UI";

    free_fonts();
    BOOL big = cjk[0] || indic;   /* these scripts need a little more size for the small labels */
    ui_font.kicker = make_font(L"Segoe UI", 8.5f, TRUE);
    ui_font.body = make_font(face, 10.0f, FALSE);
    ui_font.small = make_font(face, 9.0f, FALSE);
    ui_font.label = make_font(face, big ? 8.5f : 7.5f, TRUE);
    ui_font.step = make_font(face, big ? 9.0f : 8.0f, TRUE);
    ui_font.heading = make_font(face, 12.5f, TRUE);
    ui_font.button = make_font(face, 10.0f, FALSE);
    ui_font.bold = make_font(face, 10.5f, TRUE);
    ui_font.menu = make_font(L"Segoe UI", 10.0f, FALSE);
    /* letter spacing: none where it would break the joining of letters (Arabic, Urdu, Indic) */
    ui_font.tracking = cjk[0] ? 0.3f : (indic || script) ? 0.0f : 1.0f;
}

void ui_init(void)
{
    INITCOMMONCONTROLSEX icc = { sizeof(icc), ICC_STANDARD_CLASSES };
    InitCommonControlsEx(&icc);
    GdiplusStartupInput in = { 1, NULL, FALSE, FALSE };
    GdiplusStartup(&g_token, &in, NULL);
    g_measure = CreateCompatibleDC(NULL);
    const wchar_t *titles[] = { L"Segoe UI Variable Display Semibold", L"Segoe UI Semibold" };
    for (size_t i = 0; i < 2 && !g_titleFamily; i++)
        if (GdipCreateFontFamilyFromName(titles[i], NULL, &g_titleFamily) != Ok) g_titleFamily = NULL;
    g_titleStyle = FontStyleRegular;
    if (!g_titleFamily) {
        GdipCreateFontFamilyFromName(L"Segoe UI", NULL, &g_titleFamily);
        g_titleStyle = FontStyleBold;
    }
    make_fonts();
}

void ui_done(void)
{
    free_fonts();
    if (g_grain) { GdipDisposeImage((GpImage *)g_grain); g_grain = NULL; }
    if (g_titleFamily) { GdipDeleteFontFamily(g_titleFamily); g_titleFamily = NULL; }
    if (g_menuBrush) { DeleteObject(g_menuBrush); g_menuBrush = NULL; }
    if (g_measure) { DeleteDC(g_measure); g_measure = NULL; }
    if (g_token) { GdiplusShutdown(g_token); g_token = 0; }
}

void ui_set_language(const char *code)
{
    strncpy(g_lang, code ? code : "en", sizeof(g_lang) - 1);
    g_lang[sizeof(g_lang) - 1] = 0;
    ui_rtl = !strcmp(g_lang, "ar") || !strcmp(g_lang, "ur");
    if (g_measure) make_fonts();
}

void ui_set_scale(float k)
{
    ui_k = k > 0.5f ? k : 1.0f;
    if (g_measure) make_fonts();
}

/* ---- canvas ------------------------------------------------------------------------------------ */
BOOL cv_init(UiCanvas *c, int w, int h)
{
    BITMAPINFO bi;
    memset(c, 0, sizeof(*c));
    if (w < 1) w = 1;
    if (h < 1) h = 1;
    memset(&bi, 0, sizeof(bi));
    bi.bmiHeader.biSize = sizeof(bi.bmiHeader);
    bi.bmiHeader.biWidth = w;
    bi.bmiHeader.biHeight = -h;   /* top-down */
    bi.bmiHeader.biPlanes = 1;
    bi.bmiHeader.biBitCount = 32;
    bi.bmiHeader.biCompression = BI_RGB;
    HDC screen = GetDC(NULL);
    c->dc = CreateCompatibleDC(screen);
    ReleaseDC(NULL, screen);
    if (!c->dc) return FALSE;
    c->bmp = CreateDIBSection(c->dc, &bi, DIB_RGB_COLORS, &c->bits, NULL, 0);
    if (!c->bmp) { DeleteDC(c->dc); c->dc = NULL; return FALSE; }
    c->old = SelectObject(c->dc, c->bmp);
    c->w = w;
    c->h = h;
    c->mirror = ui_rtl;
    SetBkMode(c->dc, TRANSPARENT);
    return TRUE;
}

void cv_free(UiCanvas *c)
{
    if (c->g) { GdipDeleteGraphics(c->g); c->g = NULL; }
    if (c->dc) {
        SelectObject(c->dc, c->old);
        DeleteObject(c->bmp);
        DeleteDC(c->dc);
    }
    memset(c, 0, sizeof(*c));
}

GpGraphics *cv_g(UiCanvas *c)
{
    if (!c->g && GdipCreateFromHDC(c->dc, &c->g) == Ok) {
        GdipSetSmoothingMode(c->g, SmoothingModeAntiAlias);
        GdipSetPixelOffsetMode(c->g, PixelOffsetModeHighQuality);
    }
    return c->g;
}

HDC cv_dc(UiCanvas *c)
{
    if (c->g) {
        GdipFlush(c->g, FlushIntentionSync);
        GdipDeleteGraphics(c->g);
        c->g = NULL;
    }
    GdiFlush();
    return c->dc;
}

BOOL cv_save_png(UiCanvas *c, const wchar_t *file)
{
    static const CLSID png = { 0x557cf406, 0x1a04, 0x11d3, { 0x9a, 0x73, 0x00, 0x00, 0xf8, 0x1e, 0xf3, 0x2e } };
    GpBitmap *b = NULL;
    cv_dc(c);
    if (GdipCreateBitmapFromScan0(c->w, c->h, c->w * 4, PixelFormat32bppRGB, (BYTE *)c->bits, &b) != Ok) return FALSE;
    BOOL ok = GdipSaveImageToFile((GpImage *)b, file, &png, NULL) == Ok;
    GdipDisposeImage((GpImage *)b);
    return ok;
}

/* ---- shapes ------------------------------------------------------------------------------------ */
static float mx(const UiCanvas *c, float x, float w) { return c->mirror ? (float)c->w - x - w : x; }

static GpPath *round_path(float x, float y, float w, float h, float r)
{
    GpPath *p = NULL;
    GdipCreatePath(FillModeAlternate, &p);
    float d = r * 2;
    if (d > w) d = w;
    if (d > h) d = h;
    if (d <= 0) {
        GdipAddPathRectangle(p, x, y, w, h);
        return p;
    }
    GdipAddPathArc(p, x, y, d, d, 180, 90);
    GdipAddPathArc(p, x + w - d, y, d, d, 270, 90);
    GdipAddPathArc(p, x + w - d, y + h - d, d, d, 0, 90);
    GdipAddPathArc(p, x, y + h - d, d, d, 90, 90);
    GdipClosePathFigure(p);
    return p;
}

static void fill_path(UiCanvas *c, GpPath *p, ARGB color)
{
    GpSolidFill *b = NULL;
    GdipCreateSolidFill(color, &b);
    GdipFillPath(cv_g(c), (GpBrush *)b, p);
    GdipDeleteBrush((GpBrush *)b);
}

static void draw_path(UiCanvas *c, GpPath *p, ARGB color, float width)
{
    GpPen *pen = NULL;
    GdipCreatePen1(color, width, UnitPixel, &pen);
    GdipDrawPath(cv_g(c), pen, p);
    GdipDeletePen(pen);
}

/* A gradient over r; colors/positions as in a ColorBlend (n >= 2). */
static GpLineGradient *gradient(float x, float y, float w, float h, LinearGradientMode mode,
                                const ARGB *colors, const REAL *pos, int n)
{
    GpLineGradient *lg = NULL;
    GpRectF r = { x - 1, y - 1, w + 2, h + 2 };   /* a little larger: no seam at the edges */
    GdipCreateLineBrushFromRect(&r, colors[0], colors[n - 1], mode, WrapModeTileFlipXY, &lg);
    if (n > 2 && lg) GdipSetLinePresetBlend(lg, colors, pos, n);
    return lg;
}

static void fill_path_gradient(UiCanvas *c, GpPath *p, GpLineGradient *lg)
{
    if (!lg) return;
    GdipFillPath(cv_g(c), (GpBrush *)lg, p);
    GdipDeleteBrush((GpBrush *)lg);
}

static void line(UiCanvas *c, float x1, float y1, float x2, float y2, ARGB color, float width, BOOL round)
{
    GpPen *pen = NULL;
    GdipCreatePen1(color, width, UnitPixel, &pen);
    if (round) {
        GdipSetPenStartCap(pen, LineCapRound);
        GdipSetPenEndCap(pen, LineCapRound);
    }
    GdipDrawLine(cv_g(c), pen, x1, y1, x2, y2);
    GdipDeletePen(pen);
}

static void polyline(UiCanvas *c, const GpPointF *pts, int n, ARGB color, float width)
{
    GpPen *pen = NULL;
    GdipCreatePen1(color, width, UnitPixel, &pen);
    GdipSetPenStartCap(pen, LineCapRound);
    GdipSetPenEndCap(pen, LineCapRound);
    GdipSetPenLineJoin(pen, LineJoinRound);
    GdipDrawLines(cv_g(c), pen, pts, n);
    GdipDeletePen(pen);
}

static void ellipse(UiCanvas *c, float x, float y, float w, float h, ARGB fill, ARGB edge, float width)
{
    if (fill >> 24) {
        GpSolidFill *b = NULL;
        GdipCreateSolidFill(fill, &b);
        GdipFillEllipse(cv_g(c), (GpBrush *)b, x, y, w, h);
        GdipDeleteBrush((GpBrush *)b);
    }
    if (edge >> 24) {
        GpPen *pen = NULL;
        GdipCreatePen1(edge, width, UnitPixel, &pen);
        GdipDrawEllipse(cv_g(c), pen, x, y, w, h);
        GdipDeletePen(pen);
    }
}

void ui_fill(UiCanvas *c, float x, float y, float w, float h, ARGB color)
{
    GpSolidFill *b = NULL;
    GdipCreateSolidFill(color, &b);
    GdipFillRectangle(cv_g(c), (GpBrush *)b, mx(c, x, w), y, w, h);
    GdipDeleteBrush((GpBrush *)b);
}

void ui_hline(UiCanvas *c, float x, float y, float w, ARGB color) { ui_fill(c, x, y, w, 1, color); }

void ui_glow(UiCanvas *c, float x, float y, float w, float h, ARGB color)
{
    GpPath *p = NULL;
    GpPathGradient *pg = NULL;
    ARGB clear = alpha(color, 0);
    INT n = 1;
    GdipCreatePath(FillModeAlternate, &p);
    GdipAddPathEllipse(p, mx(c, x, w), y, w, h);
    if (GdipCreatePathGradientFromPath(p, &pg) == Ok) {
        GdipSetPathGradientCenterColor(pg, color);
        GdipSetPathGradientSurroundColorsWithCount(pg, &clear, &n);
        GdipFillPath(cv_g(c), (GpBrush *)pg, p);
        GdipDeleteBrush((GpBrush *)pg);
    }
    GdipDeletePath(p);
}

void ui_grain(UiCanvas *c)
{
    if (!g_grain && GdipCreateBitmapFromScan0(128, 128, 0, PixelFormat32bppARGB, NULL, &g_grain) == Ok) {
        unsigned int seed = 7;
        for (int y = 0; y < 128; y++)
            for (int x = 0; x < 128; x++) {
                seed = seed * 1103515245u + 12345u;
                GdipBitmapSetPixel(g_grain, x, y, alpha(0xFFFFFFu, (int)((seed >> 16) % 9)));
            }
    }
    if (!g_grain) return;
    GpTexture *t = NULL;
    if (GdipCreateTexture((GpImage *)g_grain, WrapModeTile, &t) == Ok) {
        GdipFillRectangle(cv_g(c), (GpBrush *)t, 0, 0, (REAL)c->w, (REAL)c->h);
        GdipDeleteBrush((GpBrush *)t);
    }
}

void ui_card(UiCanvas *c, float x, float y, float w, float h)
{
    GpPath *p = round_path(mx(c, x, w) + 0.5f, y + 0.5f, w - 1, h - 1, ui_f(14));
    ARGB cols[2] = { ARGB_OF(255, 29, 29, 33), ARGB_OF(255, 20, 20, 23) };
    fill_path_gradient(c, p, gradient(mx(c, x, w), y, w, h, LinearGradientModeVertical, cols, NULL, 2));
    draw_path(c, p, UI_LINE, 1);
    GdipDeletePath(p);
}

ARGB ui_mood_color(UiMood mood)
{
    switch (mood) {
    case UI_MOOD_OK: return UI_OK;
    case UI_MOOD_WARN: return UI_WARN;
    case UI_MOOD_BAD: return UI_BAD;
    default: return UI_BRASS;
    }
}

void ui_badge(UiCanvas *c, float x, float y, float size, UiMood mood, int spin)
{
    ARGB color = ui_mood_color(mood);
    float bx = mx(c, x, size);
    float cx = bx + size / 2, cy = y + size / 2, u = size / 2;
    if (mood == UI_MOOD_BUSY) {
        float i = ui_f(2);
        ellipse(c, bx + i, y + i, size - 2 * i, size - 2 * i, 0, alpha(color, 50), ui_f(3));
        GpPen *pen = NULL;
        GdipCreatePen1(color, ui_f(3), UnitPixel, &pen);
        GdipSetPenStartCap(pen, LineCapRound);
        GdipSetPenEndCap(pen, LineCapRound);
        GdipDrawArc(cv_g(c), pen, bx + i, y + i, size - 2 * i, size - 2 * i, (REAL)(spin % 360), 100);
        GdipDeletePen(pen);
        return;
    }
    ellipse(c, bx, y, size, size, alpha(color, 34), alpha(color, 170), ui_f(1.5f));
    float pw = ui_f(2.6f);
    if (mood == UI_MOOD_OK) {
        GpPointF pts[3] = { { cx - u * 0.4f, cy + u * 0.02f }, { cx - u * 0.1f, cy + u * 0.32f }, { cx + u * 0.42f, cy - u * 0.28f } };
        polyline(c, pts, 3, color, pw);
    } else if (mood == UI_MOOD_BAD) {
        line(c, cx - u * 0.3f, cy - u * 0.3f, cx + u * 0.3f, cy + u * 0.3f, color, pw, TRUE);
        line(c, cx + u * 0.3f, cy - u * 0.3f, cx - u * 0.3f, cy + u * 0.3f, color, pw, TRUE);
    } else {
        BOOL warn = mood == UI_MOOD_WARN;
        line(c, cx, cy + (warn ? -u * 0.42f : -u * 0.08f), cx, cy + (warn ? u * 0.1f : u * 0.42f), color, pw, TRUE);
        float dot = ui_f(3.2f), dy = warn ? cy + u * 0.42f : cy - u * 0.42f;
        ellipse(c, cx - dot / 2, dy - dot / 2, dot, dot, color, 0, 0);
    }
}

/* A screen standing on (cx, base): bezel, the glowing picture, a brass stand. cx is already mirrored. */
static void monitor(UiCanvas *c, float cx, float base, float sw, float sh, ARGB color)
{
    float b = sw * 0.055f;                 /* bezel */
    float bw = sw + 2 * b, bh = sh + 2 * b;
    float footW = sw * 0.42f, footH = sw * 0.05f;
    float neckW = sw * 0.09f, neckH = sw * 0.13f;
    float top = base - footH - neckH - bh;
    float x = cx - bw / 2;

    /* light of the picture on the wall behind it */
    GpPath *p = NULL;
    GpPathGradient *pg = NULL;
    ARGB clear = alpha(color, 0), glowc = alpha(color, 70);
    INT one = 1;
    GdipCreatePath(FillModeAlternate, &p);
    GdipAddPathEllipse(p, cx - bw * 0.95f, top - bh * 0.45f, bw * 1.9f, bh * 1.9f);
    if (GdipCreatePathGradientFromPath(p, &pg) == Ok) {
        GdipSetPathGradientCenterColor(pg, glowc);
        GdipSetPathGradientSurroundColorsWithCount(pg, &clear, &one);
        GdipFillPath(cv_g(c), (GpBrush *)pg, p);
        GdipDeleteBrush((GpBrush *)pg);
    }
    GdipDeletePath(p);

    /* stand: the brass of the shells in the maintainer's other project */
    ARGB brass[5] = { shade(UI_BRASS_DARK, 0.6f), UI_BRASS_LIGHT, UI_BRASS, UI_BRASS_DARK, shade(UI_BRASS_DARK, 0.45f) };
    REAL bpos[5] = { 0, 0.3f, 0.55f, 0.84f, 1 };
    p = round_path(cx - neckW / 2, base - footH - neckH - 1, neckW, neckH + 2, 0);
    fill_path_gradient(c, p, gradient(cx - neckW / 2, base - footH - neckH, neckW, neckH, LinearGradientModeHorizontal, brass, bpos, 5));
    GdipDeletePath(p);
    p = round_path(cx - footW / 2, base - footH, footW, footH, footH / 2);
    fill_path_gradient(c, p, gradient(cx - footW / 2, base - footH, footW, footH, LinearGradientModeHorizontal, brass, bpos, 5));
    GdipDeletePath(p);

    /* bezel */
    p = round_path(x, top, bw, bh, sw * 0.06f);
    ARGB frame[2] = { ARGB_OF(255, 58, 58, 66), ARGB_OF(255, 20, 20, 24) };
    fill_path_gradient(c, p, gradient(x, top, bw, bh, LinearGradientModeVertical, frame, NULL, 2));
    draw_path(c, p, ARGB_OF(60, 255, 255, 255), 1);
    GdipDeletePath(p);

    /* picture */
    float px = x + b, py = top + b;
    p = round_path(px, py, sw, sh, sw * 0.025f);
    ARGB pic[4] = { shade(color, 1.35f), color, shade(color, 0.55f), shade(color, 0.3f) };
    REAL ppos[4] = { 0, 0.35f, 0.75f, 1 };
    fill_path_gradient(c, p, gradient(px, py, sw, sh, LinearGradientModeForwardDiagonal, pic, ppos, 4));
    /* a reflection across the glass */
    GdipSetClipPath(cv_g(c), p, CombineModeReplace);
    GpPath *band = NULL;
    GdipCreatePath(FillModeAlternate, &band);
    GpPointF poly[4] = { { px + sw * 0.18f, py }, { px + sw * 0.42f, py }, { px + sw * 0.12f, py + sh }, { px - sw * 0.12f, py + sh } };
    GdipAddPathPolygon(band, poly, 4);
    fill_path(c, band, ARGB_OF(34, 255, 255, 255));
    GdipDeletePath(band);
    GdipResetClip(cv_g(c));
    draw_path(c, p, ARGB_OF(90, 0, 0, 0), 1);
    GdipDeletePath(p);
}

void ui_screens_art(UiCanvas *c, float right, float floor)
{
    float f = ui_k;
    float cx = right - 148 * f;
    ui_glow(c, cx - 128 * f, floor - 14 * f, 256 * f, 30 * f, ARGB_OF(200, 0, 0, 0));
    /* two monitors behind, the TV in front: the setup this program was written for */
    monitor(c, mx(c, cx - 72 * f, 0), floor - 8 * f, 88 * f, 56 * f, UI_BLUE);
    monitor(c, mx(c, cx + 72 * f, 0), floor - 8 * f, 88 * f, 56 * f, UI_BLUE);
    monitor(c, mx(c, cx, 0), floor, 124 * f, 74 * f, UI_BRASS);
}

void ui_folder(UiCanvas *c, float x, float cy)
{
    float fw = ui_f(28), fh = ui_f(21), fy = cy - fh / 2 + ui_f(1);
    float fx = mx(c, x, fw);
    GpPath *tab = round_path(c->mirror ? fx + fw * 0.55f : fx, fy - ui_f(4), fw * 0.45f, ui_f(8), ui_f(2));
    fill_path(c, tab, UI_BRASS_DARK);
    GdipDeletePath(tab);
    GpPath *plate = round_path(fx, fy, fw, fh, ui_f(3));
    fill_path(c, plate, UI_BRASS_DARK);
    GdipDeletePath(plate);
    GpPath *front = round_path(fx, fy + ui_f(5), fw, fh - ui_f(5), ui_f(3));
    ARGB cols[2] = { UI_BRASS_LIGHT, UI_BRASS };
    fill_path_gradient(c, front, gradient(fx, fy + ui_f(5), fw, fh - ui_f(5), LinearGradientModeVertical, cols, NULL, 2));
    GdipDeletePath(front);
}

void ui_progress(UiCanvas *c, float x, float y, float w, float p)
{
    if (p < 0) return;
    if (p > 1) p = 1;
    float h = ui_f(3);
    ui_fill(c, x, y, w, h, ARGB_OF(16, 255, 255, 255));
    float bw = w * p > 1 ? w * p : 1;
    ARGB cols[2] = { UI_BRASS_DARK, UI_BRASS_LIGHT };
    GpPath *bar = round_path(mx(c, x, bw), y, bw, h, 0);
    fill_path_gradient(c, bar, gradient(mx(c, x, w), y, w, h, LinearGradientModeHorizontal, cols, NULL, 2));
    GdipDeletePath(bar);
}

/* ---- text -------------------------------------------------------------------------------------- */
static UINT flip(UINT flags)
{
    if (flags & DT_CENTER) return flags | DT_RTLREADING;
    if (flags & DT_RIGHT) return (flags & ~DT_RIGHT) | DT_RTLREADING;
    return flags | DT_RIGHT | DT_RTLREADING;
}

int ui_text(UiCanvas *c, const wchar_t *s, HFONT f, ARGB color, int x, int y, int w, int h, UINT flags)
{
    HDC dc = cv_dc(c);
    RECT r = { x, y, x + w, y + h };
    if (c->mirror) {
        r.left = c->w - x - w;
        r.right = r.left + w;
        flags = flip(flags);
    }
    HGDIOBJ old = SelectObject(dc, f);
    SetTextColor(dc, rgb(color));
    int used = DrawTextW(dc, s, -1, &r, flags);
    SelectObject(dc, old);
    return used;
}

int ui_text_height(HFONT f, const wchar_t *s, int w, UINT flags)
{
    RECT r = { 0, 0, w, 0 };
    HGDIOBJ old = SelectObject(g_measure, f);
    DrawTextW(g_measure, s, -1, &r, flags | DT_CALCRECT);
    SelectObject(g_measure, old);
    return r.bottom - r.top;
}

int ui_text_width(HFONT f, const wchar_t *s, UINT flags)
{
    RECT r = { 0, 0, 0, 0 };
    HGDIOBJ old = SelectObject(g_measure, f);
    DrawTextW(g_measure, s, -1, &r, flags | DT_CALCRECT | DT_SINGLELINE);
    SelectObject(g_measure, old);
    return r.right - r.left;
}

static int upper(const wchar_t *s, wchar_t *out, int cap)
{
    int n = 0;
    while (s[n] && n < cap - 1) { out[n] = s[n]; n++; }
    out[n] = 0;
    if (n) CharUpperBuffW(out, (DWORD)n);
    return n;
}

static int extra_px(float spacing) { return ui_s(spacing * ui_font.tracking); }

float ui_tracked_width(HFONT f, const wchar_t *s, float spacing)
{
    wchar_t u[256];
    SIZE sz = { 0, 0 };
    int n = upper(s, u, 256);
    if (!n) return 0;
    HGDIOBJ old = SelectObject(g_measure, f);
    int extra = extra_px(spacing);
    SetTextCharacterExtra(g_measure, extra);
    GetTextExtentPoint32W(g_measure, u, n, &sz);
    SetTextCharacterExtra(g_measure, 0);
    SelectObject(g_measure, old);
    return (float)(sz.cx - extra);
}

float ui_tracked(UiCanvas *c, const wchar_t *s, HFONT f, ARGB color, float x, float y, float spacing)
{
    wchar_t u[256];
    int n = upper(s, u, 256);
    if (!n) return x;
    float w = ui_tracked_width(f, s, spacing);
    HDC dc = cv_dc(c);
    HGDIOBJ old = SelectObject(dc, f);
    SetTextColor(dc, rgb(color));
    SetTextCharacterExtra(dc, extra_px(spacing));
    int ix = (int)(mx(c, x, w) + 0.5f);
    UINT align = SetTextAlign(dc, TA_LEFT | TA_TOP | (c->mirror ? TA_RTLREADING : 0));
    TextOutW(dc, ix, (int)(y + 0.5f), u, n);
    SetTextAlign(dc, align);
    SetTextCharacterExtra(dc, 0);
    SelectObject(dc, old);
    return x + w;
}

/* ---- the title --------------------------------------------------------------------------------- */
void ui_title(UiCanvas *c, const wchar_t *kicker, const wchar_t *title, const wchar_t *version)
{
    float f = ui_k;
    ui_tracked(c, kicker, ui_font.kicker, UI_DIM, 42 * f, 46 * f, 3.4f);
    if (!g_titleFamily) return;

    GpGraphics *g = cv_g(c);
    GpStringFormat *fmt = NULL, *generic = NULL;
    GdipStringFormatGetGenericTypographic(&generic);
    GdipCloneStringFormat(generic, &fmt);
    GdipSetStringFormatFlags(fmt, StringFormatFlagsMeasureTrailingSpaces | StringFormatFlagsNoWrap);
    REAL em = 34.0f * 96.0f / 72.0f * f;
    GpFont *font = NULL;
    GdipCreateFont(g_titleFamily, em, g_titleStyle, UnitPixel, &font);

    /* letter by letter, a little apart, as an outline for the brass gradient */
    GpPath *path = NULL;
    GdipCreatePath(FillModeAlternate, &path);
    float x = 37 * f, y = 60 * f;
    for (const wchar_t *ch = title; *ch; ch++) {
        GpRectF at = { x, y, 0, 0 }, box = { 0, 0, 0, 0 }, room = { 0, 0, 1000, 1000 };
        GdipAddPathString(path, ch, 1, g_titleFamily, g_titleStyle, em, &at, fmt);
        GdipMeasureString(g, ch, 1, font, &room, fmt, &box, NULL, NULL);
        x += box.Width + 2.5f * f;
    }
    GpRectF tb = { 0, 0, 0, 0 };
    GdipGetPathWorldBounds(path, &tb, NULL, NULL);
    if (c->mirror) {   /* the word stays left to right, only its place moves */
        GpMatrix *m = NULL;
        GdipCreateMatrix2(1, 0, 0, 1, (REAL)c->w - 2 * tb.X - tb.Width, 0, &m);
        GdipTransformPath(path, m);
        GdipDeleteMatrix(m);
    }
    GpPath *shadow = NULL;
    GdipClonePath(path, &shadow);
    GpMatrix *down = NULL;
    GdipCreateMatrix2(1, 0, 0, 1, 0, 3 * f, &down);
    GdipTransformPath(shadow, down);
    GdipDeleteMatrix(down);
    fill_path(c, shadow, ARGB_OF(150, 0, 0, 0));
    GdipDeletePath(shadow);
    ARGB cols[4] = { ARGB_OF(255, 255, 236, 190), UI_BRASS_LIGHT, UI_BRASS, UI_BRASS_DARK };
    REAL pos[4] = { 0, 0.3f, 0.65f, 1 };
    GpRectF mb = tb;
    mb.X = mx(c, tb.X, tb.Width);
    fill_path_gradient(c, path, gradient(mb.X, mb.Y, mb.Width, mb.Height, LinearGradientModeVertical, cols, pos, 4));
    GdipDeletePath(path);
    GdipDeleteFont(font);
    GdipDeleteStringFormat(fmt);

    /* the version as a small pill next to the word */
    if (version && *version) {
        float vw = (float)ui_text_width(ui_font.kicker, version, DT_NOPREFIX);
        float pw = vw + 20 * f, ph = 22 * f;
        float px = tb.X + tb.Width + 16 * f, py = tb.Y + tb.Height / 2 - 11 * f;
        GpPath *pill = round_path(mx(c, px, pw), py, pw, ph, 11 * f);
        fill_path(c, pill, alpha(UI_BRASS, 26));
        draw_path(c, pill, alpha(UI_BRASS, 150), 1);
        GdipDeletePath(pill);
        ui_text(c, version, ui_font.kicker, UI_BRASS_LIGHT, (int)px, (int)py, (int)pw, (int)ph,
                DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
    }
}

void ui_backdrop(UiCanvas *c, float W, float foot)
{
    float f = ui_k;
    ui_fill(c, 0, 0, (float)c->w, (float)c->h, UI_BACK);
    ui_glow(c, (W - 360) * f, -90 * f, 420 * f, 380 * f, alpha(UI_BRASS, 52));
    ui_glow(c, -160 * f, -160 * f, 520 * f, 340 * f, ARGB_OF(16, 120, 150, 255));
    ui_fill(c, 0, foot * f, (float)c->w, (float)c->h - foot * f, UI_FOOT);
    ui_hline(c, 0, foot * f, (float)c->w, UI_LINE);
    ui_grain(c);
    if (ui_own_border) {
        GpPen *pen = NULL;
        GdipCreatePen1(ARGB_OF(255, 70, 60, 40), 1, UnitPixel, &pen);
        GdipSetSmoothingMode(cv_g(c), SmoothingModeNone);
        GdipDrawRectangle(cv_g(c), pen, 0, 0, (REAL)c->w - 1, (REAL)c->h - 1);
        GdipSetSmoothingMode(cv_g(c), SmoothingModeAntiAlias);
        GdipDeletePen(pen);
    }
}

int ui_header(UiCanvas *c, float W, const wchar_t *subtitle, const wchar_t *version)
{
    float f = ui_k;
    wchar_t v[32];
    ui_screens_art(c, W * f, 214 * f);
    _snwprintf(v, 32, L"v%ls", version);
    v[31] = 0;
    ui_title(c, L"Display", L"WARDEN", v);
    int w = ui_s(410);
    int h = ui_text_height(ui_font.body, subtitle, w, DT_WORDBREAK | DT_NOPREFIX);
    ui_text(c, subtitle, ui_font.body, UI_DIM, ui_s(40), ui_s(132), w, h, DT_WORDBREAK | DT_NOPREFIX);
    return 132 + (int)(h / f + 0.5f) + 8;
}

void ui_steps(UiCanvas *c, float x, float y, float width, const wchar_t *const names[3], int step)
{
    float spacing = 1.8f, words = 0;
    for (int i = 0; i < 3; i++) words += ui_tracked_width(ui_font.step, names[i], spacing);
    float gap = (width - 3 * ui_f(34) - words) / 2;
    if (gap < ui_f(28)) gap = ui_f(28);
    if (gap > ui_f(72)) gap = ui_f(72);
    int th = ui_text_height(ui_font.step, L"X", 100, DT_SINGLELINE);
    for (int i = 0; i < 3; i++) {
        int n = i + 1;
        BOOL done = n < step, active = n == step;
        ARGB col = done ? UI_OK : active ? UI_BRASS : UI_FAINT;
        float d = ui_f(24), dx = mx(c, x, d), dy = y - ui_f(12);
        if (active) {
            ui_glow(c, x - ui_f(10), dy - ui_f(10), d + ui_f(20), d + ui_f(20), alpha(UI_BRASS, 70));
            ellipse(c, dx, dy, d, d, col, 0, 0);
        } else {
            ellipse(c, dx, dy, d, d, 0, col, ui_f(1.4f));
        }
        if (done) {
            float cx = dx + d / 2, cy = dy + d / 2, u = d / 2;
            GpPointF pts[3] = { { cx - u * 0.38f, cy }, { cx - u * 0.08f, cy + u * 0.3f }, { cx + u * 0.4f, cy - u * 0.28f } };
            polyline(c, pts, 3, col, ui_f(2));
        } else {
            wchar_t num[4] = { (wchar_t)(L'0' + n), 0 };
            ui_text(c, num, ui_font.kicker, active ? ARGB_OF(255, 28, 20, 6) : UI_FAINT, (int)x, (int)dy, (int)d, (int)d,
                    DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
        }
        x = ui_tracked(c, names[i], ui_font.step, active ? UI_FORE : done ? UI_DIM : UI_FAINT,
                       x + ui_f(34), y - th / 2.0f, spacing);
        if (i < 2) {
            if (gap - ui_f(32) >= ui_f(6))
                ui_fill(c, x + ui_f(16), y, gap - ui_f(32), ui_f(1) > 1 ? ui_f(1) : 1, done ? alpha(UI_OK, 110) : UI_LINE);
            x += gap;
        }
    }
}

void ui_screen_map(UiCanvas *c, const RECT *rects, const BOOL *present, const BOOL *primary,
                   const int *members, int n)
{
    /* Screens stand where they stand: in a right-to-left layout the map moves to the other side as a
     * whole, but the monitor on the right stays on the right. */
    BOOL mirror = c->mirror;
    int shift = 0;
    if (mirror && n > 0) {
        LONG lo = rects[0].left, hi = rects[0].right;
        for (int i = 1; i < n; i++) {
            if (rects[i].left < lo) lo = rects[i].left;
            if (rects[i].right > hi) hi = rects[i].right;
        }
        shift = c->w - hi - lo;
    }
    c->mirror = FALSE;
    for (int i = 0; i < n; i++) {
        float w = (float)(rects[i].right - rects[i].left), h = (float)(rects[i].bottom - rects[i].top);
        float x = (float)(rects[i].left + shift), y = (float)rects[i].top;
        float r = ui_f(2.5f);
        if (members[i] > 1) {   /* mirrored: a second screen behind it */
            float o = ui_f(3);
            GpPath *back = round_path(x + o, y - o, w, h, r);
            fill_path(c, back, present[i] ? shade(UI_BLUE, 0.45f) : ARGB_OF(10, 255, 255, 255));
            draw_path(c, back, ARGB_OF(70, 255, 255, 255), 1);
            GdipDeletePath(back);
        }
        GpPath *p = round_path(x, y, w, h, r);
        if (present[i]) {
            ARGB cols[2] = { shade(UI_BLUE, 1.2f), shade(UI_BLUE, 0.6f) };
            fill_path_gradient(c, p, gradient(x, y, w, h, LinearGradientModeForwardDiagonal, cols, NULL, 2));
            draw_path(c, p, primary[i] ? UI_BRASS_LIGHT : ARGB_OF(90, 255, 255, 255), primary[i] ? ui_f(1.6f) : 1);
        } else {
            fill_path(c, p, ARGB_OF(12, 255, 255, 255));
            GpPen *pen = NULL;
            GdipCreatePen1(alpha(UI_WARN, 210), ui_f(1.2f), UnitPixel, &pen);
            GdipSetPenDashStyle(pen, DashStyleDash);
            GdipDrawPath(cv_g(c), pen, p);
            GdipDeletePen(pen);
        }
        GdipDeletePath(p);
        if (w >= ui_f(14) && h >= ui_f(12)) {
            wchar_t num[8];
            _snwprintf(num, 8, L"%d", i + 1);
            num[7] = 0;
            ui_text(c, num, ui_font.kicker, present[i] ? ARGB_OF(255, 255, 255, 255) : UI_WARN, rects[i].left + shift,
                    rects[i].top, (int)w, (int)h, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX);
        }
    }
    c->mirror = mirror;
}

/* ---- controls ---------------------------------------------------------------------------------- */
UiKind ui_kind(HWND child) { return (UiKind)GetWindowLongPtrW(child, GWLP_USERDATA); }
void ui_set_kind(HWND child, UiKind kind) { SetWindowLongPtrW(child, GWLP_USERDATA, (LONG_PTR)kind); InvalidateRect(child, NULL, FALSE); }

static HWND make_child(HWND parent, const wchar_t *cls, int id, DWORD style, const wchar_t *text, UiKind kind)
{
    HWND w = CreateWindowExW(0, cls, text, WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | style, 0, 0, 10, 10, parent,
                             (HMENU)(INT_PTR)id, (HINSTANCE)GetWindowLongPtrW(parent, GWLP_HINSTANCE), NULL);
    if (w) {
        SetWindowLongPtrW(w, GWLP_USERDATA, (LONG_PTR)kind);
        SendMessageW(w, WM_SETFONT, (WPARAM)ui_font.body, FALSE);
    }
    return w;
}

HWND ui_button(HWND parent, int id, UiKind kind, const wchar_t *text)
{
    DWORD tab = (kind == UB_MIN || kind == UB_CLOSE) ? 0 : WS_TABSTOP;
    return make_child(parent, L"BUTTON", id, BS_PUSHBUTTON | tab, text, kind);
}

HWND ui_switch(HWND parent, int id, UiKind kind, const wchar_t *text, BOOL on)
{
    HWND w = make_child(parent, L"BUTTON", id, BS_AUTOCHECKBOX | WS_TABSTOP, text, kind);
    if (w) SendMessageW(w, BM_SETCHECK, on ? BST_CHECKED : BST_UNCHECKED, 0);
    return w;
}

HWND ui_static(HWND parent, int id)
{
    HWND w = make_child(parent, L"STATIC", id, SS_OWNERDRAW, L"", UB_STATIC);
    if (w) SetWindowPos(w, HWND_BOTTOM, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    return w;
}

void ui_place(HWND parent, HWND child, int x, int y, int w, int h)
{
    RECT pr;
    GetClientRect(parent, &pr);
    int px = ui_s((float)x), pw = ui_s((float)w);
    if (ui_rtl) px = pr.right - px - pw;
    SetWindowPos(child, NULL, px, ui_s((float)y), pw, ui_s((float)h), SWP_NOZORDER | SWP_NOACTIVATE);
}

void ui_set_text(HWND child, const wchar_t *text)
{
    SetWindowTextW(child, text);
    InvalidateRect(child, NULL, FALSE);
}

static HFONT font_of(UiKind kind)
{
    switch (kind) {
    case UB_PRIMARY: case UB_DANGER: return ui_font.bold;
    case UB_LANG: return ui_font.kicker;
    case UB_LINK: return ui_font.small;
    default: return ui_font.button;
    }
}

int ui_button_width(HWND child, int min)
{
    wchar_t text[256];
    GetWindowTextW(child, text, 256);
    int need = (int)(ui_text_width(font_of(ui_kind(child)), text, 0) / ui_k + 0.999f) + 44;
    return need > min ? need : min;
}

/* the switch itself: a track with a knob */
static void draw_switch(UiCanvas *c, float x, float y, BOOL on, BOOL hot, BOOL disabled, BOOL focus)
{
    float w = ui_f(40), h = ui_f(22), r = h / 2;
    float tx = mx(c, x, w);
    GpPath *track = round_path(tx, y, w, h, r);
    if (on) {
        ARGB cols[2] = { disabled ? UI_FAINT : hot ? ARGB_OF(255, 255, 228, 168) : UI_BRASS_LIGHT,
                         disabled ? shade(UI_FAINT, 0.7f) : hot ? UI_BRASS : ARGB_OF(255, 194, 150, 60) };
        fill_path_gradient(c, track, gradient(tx, y, w, h, LinearGradientModeVertical, cols, NULL, 2));
    } else {
        fill_path(c, track, ARGB_OF(hot ? 22 : 10, 255, 255, 255));
        draw_path(c, track, ARGB_OF(disabled ? 30 : hot ? 120 : 70, 255, 255, 255), 1);
    }
    float k = h - ui_f(6);
    /* on: the knob at the end the switch points to (right, or left when mirrored) */
    BOOL right = on != (BOOL)c->mirror;
    float kx = right ? tx + w - ui_f(3) - k : tx + ui_f(3);
    ellipse(c, kx, y + ui_f(3), k, k, on ? ARGB_OF(255, 28, 20, 6) : disabled ? UI_FAINT : UI_DIM, 0, 0);
    if (focus) {
        GpPath *ring = round_path(tx - ui_f(3), y - ui_f(3), w + ui_f(6), h + ui_f(6), r + ui_f(3));
        draw_path(c, ring, UI_BRASS_LIGHT, ui_f(1.6f));
        GdipDeletePath(ring);
    }
    GdipDeletePath(track);
}

void ui_draw_control(UiCanvas *c, HWND child, UINT state, const UiCanvas *scene, int sx, int sy)
{
    wchar_t text[512];
    UiKind kind = ui_kind(child);
    if (scene && scene->dc) BitBlt(c->dc, 0, 0, c->w, c->h, scene->dc, sx, sy, SRCCOPY);
    if (kind == UB_STATIC) return;
    GetWindowTextW(child, text, 512);
    BOOL hot = (state & CDIS_HOT) != 0, down = (state & CDIS_SELECTED) != 0;
    BOOL disabled = (state & CDIS_DISABLED) || !IsWindowEnabled(child);
    BOOL cues = (state & CDIS_SHOWKEYBOARDCUES) != 0;
    BOOL focus = (state & CDIS_FOCUS) && cues;
    UINT prefix = cues ? 0 : DT_HIDEPREFIX;
    float W = (float)c->w, H = (float)c->h;
    if (disabled) hot = down = FALSE;

    if (kind == UB_SWITCH_RIGHT || kind == UB_SWITCH_LEFT) {
        BOOL on = SendMessageW(child, BM_GETCHECK, 0, 0) == BST_CHECKED;
        float sw = ui_f(40), sh = ui_f(22);
        float swx = kind == UB_SWITCH_RIGHT ? W - ui_f(14) - sw : ui_f(4);
        int lx = kind == UB_SWITCH_RIGHT ? ui_s(16) : (int)(swx + sw + ui_f(12));
        int lw = kind == UB_SWITCH_RIGHT ? (int)(swx - ui_f(12)) - lx : c->w - lx;
        if (kind == UB_SWITCH_RIGHT && hot) {
            GpPath *row = round_path(mx(c, ui_f(4), W - ui_f(8)), ui_f(3), W - ui_f(8), H - ui_f(6), ui_f(9));
            fill_path(c, row, ARGB_OF(8, 255, 255, 255));
            GdipDeletePath(row);
        }
        draw_switch(c, swx, (H - sh) / 2, on, hot, disabled, focus);
        UINT fl = DT_WORDBREAK | DT_END_ELLIPSIS | prefix;
        int th = ui_text_height(ui_font.body, text, lw, fl);
        if (th > c->h) th = c->h;
        ui_text(c, text, ui_font.body, disabled ? UI_FAINT : UI_FORE, lx, (c->h - th) / 2, lw, th, fl);
        return;
    }
    if (kind == UB_LINK) {
        ARGB col = hot ? UI_BRASS_LIGHT : shade(UI_BRASS, 0.9f);
        ui_text(c, text, ui_font.small, col, 0, 0, c->w, c->h, DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX);
        if (hot || focus) {
            int tw = ui_text_width(ui_font.small, text, DT_NOPREFIX);
            int th = ui_text_height(ui_font.small, text, c->w, DT_SINGLELINE);
            ui_fill(c, 0, (float)((c->h + th) / 2), (float)tw, ui_f(1) > 1 ? ui_f(1) : 1, col);
        }
        return;
    }

    BOOL chrome = kind == UB_MIN || kind == UB_CLOSE || kind == UB_LANG;
    float in = ui_f(3), rad = chrome ? ui_f(7) : ui_f(10);
    float rx = in, ry = in, rw = W - 2 * in, rh = H - 2 * in;
    ARGB tcol = disabled ? UI_FAINT : UI_FORE;
    GpPath *p = round_path(rx, ry, rw, rh, rad);
    if (kind == UB_PRIMARY && !disabled) {
        if (hot && !down)
            for (int i = 3; i >= 1; i--) draw_path(c, p, alpha(UI_BRASS, 22 * (4 - i)), ui_f(i * 1.6f));
        ARGB cols[2] = { down ? UI_BRASS : hot ? ARGB_OF(255, 255, 228, 168) : UI_BRASS_LIGHT,
                         down ? UI_BRASS_DARK : hot ? UI_BRASS : ARGB_OF(255, 194, 150, 60) };
        fill_path_gradient(c, p, gradient(rx, ry, rw, rh, LinearGradientModeVertical, cols, NULL, 2));
        line(c, rx + rad, ry + ui_f(1), rx + rw - rad, ry + ui_f(1), ARGB_OF(100, 255, 255, 255), ui_f(1), FALSE);
        tcol = ARGB_OF(255, 28, 20, 6);
    } else if (kind == UB_DANGER) {
        fill_path(c, p, alpha(UI_BAD, disabled ? 10 : down ? 80 : hot ? 52 : 26));
        draw_path(c, p, alpha(UI_BAD, disabled ? 40 : hot ? 220 : 130), ui_f(1));
        tcol = disabled ? UI_FAINT : ARGB_OF(255, 255, 164, 160);
    } else if (chrome) {
        if (hot) fill_path(c, p, kind == UB_CLOSE ? ARGB_OF(255, 200, 42, 30) : ARGB_OF(30, 255, 255, 255));
    } else {   /* ghost, and a disabled primary */
        fill_path(c, p, ARGB_OF(disabled ? 4 : down ? 34 : hot ? 22 : 10, 255, 255, 255));
        draw_path(c, p, ARGB_OF(disabled ? 24 : hot ? 80 : 44, 255, 255, 255), ui_f(1));
    }
    if (focus) {
        float g = ui_f(2.2f);
        GpPath *fp = round_path(rx - g, ry - g, rw + 2 * g, rh + 2 * g, rad + g);
        draw_path(c, fp, UI_BRASS_LIGHT, ui_f(1.6f));
        GdipDeletePath(fp);
    }
    GdipDeletePath(p);

    if (kind == UB_LANG) {
        ARGB col = disabled ? UI_FAINT : hot ? ARGB_OF(255, 255, 255, 255) : UI_DIM;
        float gr = ui_f(7.5f), gx = mx(c, ui_f(20) - gr, 2 * gr) + gr, gy = H / 2;
        ellipse(c, gx - gr, gy - gr, 2 * gr, 2 * gr, 0, col, ui_f(1.2f));
        ellipse(c, gx - gr * 0.42f, gy - gr, gr * 0.84f, 2 * gr, 0, col, ui_f(1.2f));
        line(c, gx - gr, gy, gx + gr, gy, col, ui_f(1.2f), FALSE);
        float vx = mx(c, W - ui_f(15), 0), vy = gy - ui_f(1);
        GpPointF pts[3] = { { vx - ui_f(3.5f), vy - ui_f(1.8f) }, { vx, vy + ui_f(1.8f) }, { vx + ui_f(3.5f), vy - ui_f(1.8f) } };
        polyline(c, pts, 3, col, ui_f(1.2f));
        ui_text(c, text, ui_font.kicker, col, ui_s(33), 0, c->w - ui_s(33), c->h, DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX);
        return;
    }
    if (kind == UB_MIN || kind == UB_CLOSE) {
        float cx = W / 2, cy = H / 2, u = ui_f(5);
        ARGB col = hot ? ARGB_OF(255, 255, 255, 255) : UI_DIM;
        if (kind == UB_CLOSE) {
            line(c, cx - u, cy - u, cx + u, cy + u, col, ui_f(1.3f), FALSE);
            line(c, cx + u, cy - u, cx - u, cy + u, col, ui_f(1.3f), FALSE);
        } else {
            line(c, cx - u, cy, cx + u, cy, col, ui_f(1.3f), FALSE);
        }
        return;
    }
    ui_text(c, text, font_of(kind), tcol, (int)rx, (int)ry, (int)rw, (int)rh,
            DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | prefix);
}

static void paint_child(HWND parent, HWND child, HDC dc, UINT state, const UiCanvas *scene)
{
    RECT r;
    UiCanvas c;
    GetClientRect(child, &r);
    MapWindowPoints(child, parent, (POINT *)&r, 2);
    int w = r.right - r.left, h = r.bottom - r.top;
    if (w <= 0 || h <= 0 || !cv_init(&c, w, h)) return;
    ui_draw_control(&c, child, state, scene, r.left, r.top);
    cv_dc(&c);
    BitBlt(dc, 0, 0, w, h, c.dc, 0, 0, SRCCOPY);
    cv_free(&c);
}

LRESULT ui_custom_draw(HWND parent, NMCUSTOMDRAW *cd, const UiCanvas *scene)
{
    /* Only the paint stage is ours. A button asks first whether to erase (CDDS_PREERASE): answering
     * CDRF_SKIPDEFAULT there makes it skip the whole paint, CDDS_PREPAINT included, so nothing would be
     * drawn at all. Its erase only lays the parent's background under it, which is painted over here. */
    if (cd->dwDrawStage != CDDS_PREPAINT) return CDRF_DODEFAULT;
    paint_child(parent, cd->hdr.hwndFrom, cd->hdc, cd->uItemState, scene);
    return CDRF_SKIPDEFAULT;
}

BOOL ui_measure_item(MEASUREITEMSTRUCT *mi)
{
    if (mi->CtlType != ODT_MENU) return FALSE;
    int i = (int)mi->itemData;
    const wchar_t *name = (i >= 0 && i < dw_language_count) ? dw_languages[i].text[S_LANG_NAME] : L"";
    mi->itemWidth = (UINT)(ui_text_width(ui_font.menu, name, DT_NOPREFIX) + ui_s(64));
    mi->itemHeight = (UINT)ui_s(26);
    return TRUE;
}

BOOL ui_draw_item(HWND parent, DRAWITEMSTRUCT *di, const UiCanvas *scene)
{
    if (di->CtlType == ODT_STATIC) {
        paint_child(parent, di->hwndItem, di->hDC, 0, scene);
        return TRUE;
    }
    if (di->CtlType != ODT_MENU) return FALSE;
    UiCanvas c;
    int w = di->rcItem.right - di->rcItem.left, h = di->rcItem.bottom - di->rcItem.top;
    int i = (int)di->itemData;
    BOOL sel = (di->itemState & ODS_SELECTED) != 0;
    if (!cv_init(&c, w, h)) return TRUE;
    ui_fill(&c, 0, 0, (float)w, (float)h, sel ? ARGB_OF(255, 56, 46, 26) : ARGB_OF(255, 24, 24, 27));
    if (i == g_menuCurrent) {
        float cx = mx(&c, ui_f(20), 0), cy = h / 2.0f, u = ui_f(6);
        GpPointF pts[3] = { { cx - u * 0.55f, cy }, { cx - u * 0.12f, cy + u * 0.42f }, { cx + u * 0.6f, cy - u * 0.4f } };
        polyline(&c, pts, 3, UI_BRASS, ui_f(2));
    }
    const wchar_t *name = (i >= 0 && i < dw_language_count) ? dw_languages[i].text[S_LANG_NAME] : L"";
    ui_text(&c, name, ui_font.menu, sel ? ARGB_OF(255, 255, 255, 255) : UI_FORE, ui_s(36), 0, w - ui_s(44), h,
            DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX);
    cv_dc(&c);
    BitBlt(di->hDC, di->rcItem.left, di->rcItem.top, w, h, c.dc, 0, 0, SRCCOPY);
    cv_free(&c);
    return TRUE;
}

void ui_compose(HWND parent, const UiCanvas *scene, UiCanvas *out)
{
    BitBlt(out->dc, 0, 0, out->w, out->h, scene->dc, 0, 0, SRCCOPY);
    /* from the bottom of the z-order up, so what is on top on the screen is on top here too */
    HWND first = GetWindow(parent, GW_CHILD);
    for (HWND ch = first ? GetWindow(first, GW_HWNDLAST) : NULL; ch; ch = GetWindow(ch, GW_HWNDPREV)) {
        if (!(GetWindowLongW(ch, GWL_STYLE) & WS_VISIBLE)) continue;
        RECT r;
        UiCanvas c;
        GetClientRect(ch, &r);
        MapWindowPoints(ch, parent, (POINT *)&r, 2);
        if (r.right <= r.left || r.bottom <= r.top || !cv_init(&c, r.right - r.left, r.bottom - r.top)) continue;
        ui_draw_control(&c, ch, IsWindowEnabled(ch) ? 0 : CDIS_DISABLED, scene, r.left, r.top);
        cv_dc(&c);
        BitBlt(out->dc, r.left, r.top, c.w, c.h, c.dc, 0, 0, SRCCOPY);
        cv_free(&c);
    }
}

/* ---- the window frame -------------------------------------------------------------------------- */
typedef UINT (WINAPI *DpiForWindowFn)(HWND);
typedef HRESULT (WINAPI *DpiForMonitorFn)(HMONITOR, int, UINT *, UINT *);
typedef HRESULT (WINAPI *DwmSetAttrFn)(HWND, DWORD, LPCVOID, DWORD);

static UINT system_dpi(void)
{
    HDC dc = GetDC(NULL);
    UINT d = (UINT)GetDeviceCaps(dc, LOGPIXELSX);
    ReleaseDC(NULL, dc);
    return d ? d : 96;
}

float ui_window_scale(HWND w)
{
    static DpiForWindowFn fn;
    static BOOL tried;
    if (!tried) {
        tried = TRUE;
        HMODULE u = GetModuleHandleW(L"user32.dll");
        if (u) fn = (DpiForWindowFn)(void (*)(void))GetProcAddress(u, "GetDpiForWindow");
    }
    UINT d = fn && w ? fn(w) : system_dpi();
    return (d ? d : 96) / 96.0f;
}

static float monitor_scale(HMONITOR m)
{
    static DpiForMonitorFn fn;
    static BOOL tried;
    UINT x = 0, y = 0;
    if (!tried) {
        tried = TRUE;
        HMODULE s = LoadLibraryExW(L"shcore.dll", NULL, LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (s) fn = (DpiForMonitorFn)(void (*)(void))GetProcAddress(s, "GetDpiForMonitor");
    }
    if (fn && fn(m, 0 /* MDT_EFFECTIVE_DPI */, &x, &y) == S_OK && x) return x / 96.0f;
    return system_dpi() / 96.0f;
}

static void dwm_frame(HWND w)
{
    static DwmSetAttrFn fn;
    static BOOL tried;
    if (!tried) {
        tried = TRUE;
        HMODULE d = LoadLibraryExW(L"dwmapi.dll", NULL, LOAD_LIBRARY_SEARCH_SYSTEM32);
        if (d) fn = (DwmSetAttrFn)(void (*)(void))GetProcAddress(d, "DwmSetWindowAttribute");
    }
    if (!fn) return;
    int round = 2;                     /* DWMWA_WINDOW_CORNER_PREFERENCE: round (Windows 11) */
    if (fn(w, 33, &round, sizeof(round)) == S_OK) {
        ui_own_border = FALSE;
        COLORREF edge = RGB(92, 74, 42);  /* DWMWA_BORDER_COLOR: a thin brass edge */
        fn(w, 34, &edge, sizeof(edge));
    }
    int dark = 1;                      /* DWMWA_USE_IMMERSIVE_DARK_MODE: dark thumbnail and Alt+Tab */
    fn(w, 20, &dark, sizeof(dark));
}

HWND ui_window(HINSTANCE inst, const wchar_t *cls, const wchar_t *title, WNDPROC proc, HICON icon,
               int w, int h, void *param)
{
    WNDCLASSEXW wc;
    if (!GetClassInfoExW(inst, cls, &wc)) {
        memset(&wc, 0, sizeof(wc));
        wc.cbSize = sizeof(wc);
        wc.style = CS_DROPSHADOW;
        wc.lpfnWndProc = proc;
        wc.hInstance = inst;
        wc.hIcon = icon;
        wc.hIconSm = icon;
        wc.hCursor = LoadCursorW(NULL, IDC_ARROW);
        wc.lpszClassName = cls;
        RegisterClassExW(&wc);
    }
    POINT pt;
    GetCursorPos(&pt);
    HMONITOR mon = MonitorFromPoint(pt, MONITOR_DEFAULTTOPRIMARY);
    MONITORINFO mi;
    mi.cbSize = sizeof(mi);
    GetMonitorInfoW(mon, &mi);
    ui_set_scale(ui_force_scale > 0 ? ui_force_scale : monitor_scale(mon));
    int pw = ui_s((float)w), ph = ui_s((float)h);
    RECT a = mi.rcWork;
    int x = a.left + (a.right - a.left - pw) / 2, y = a.top + (a.bottom - a.top - ph) / 2;
    if (y < a.top) y = a.top;
    HWND win = CreateWindowExW(WS_EX_APPWINDOW, cls, title, WS_POPUP | WS_CLIPCHILDREN | WS_MINIMIZEBOX | WS_SYSMENU,
                               x, y, pw, ph, NULL, NULL, inst, param);
    if (win) {
        dwm_frame(win);
        float k = ui_force_scale > 0 ? ui_force_scale : ui_window_scale(win);
        if (k != ui_k) {
            ui_set_scale(k);
            SetWindowPos(win, NULL, 0, 0, ui_s((float)w), ui_s((float)h), SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
        }
    }
    return win;
}

void ui_window_size(HWND w, int cw, int ch)
{
    RECT r;
    MONITORINFO mi;
    GetWindowRect(w, &r);
    mi.cbSize = sizeof(mi);
    GetMonitorInfoW(MonitorFromWindow(w, MONITOR_DEFAULTTONEAREST), &mi);
    int pw = ui_s((float)cw), ph = ui_s((float)ch);
    int x = r.left, y = r.top;
    if (y + ph > mi.rcWork.bottom) y = mi.rcWork.bottom - ph;
    if (y < mi.rcWork.top) y = mi.rcWork.top;
    if (x + pw > mi.rcWork.right) x = mi.rcWork.right - pw;
    if (x < mi.rcWork.left) x = mi.rcWork.left;
    SetWindowPos(w, NULL, x, y, pw, ph, SWP_NOZORDER | SWP_NOACTIVATE);
}

/* When the screens change, Windows moves windows around and may give them another size on the way, for
 * example while a screen with another scale is the only one left, or when it puts them back afterwards.
 * Taking that size would leave the content in the top left corner of a far too big window (0.1.0 to 0.1.2). */
void ui_keep_size(HWND w, WINDOWPOS *p, int cw, int ch)
{
    if ((p->flags & SWP_NOSIZE) || IsIconic(w)) return;
    p->cx = ui_s((float)cw);
    p->cy = ui_s((float)ch);
}

BOOL ui_window_fit(HWND w, int cw, int ch)
{
    float k = ui_force_scale > 0 ? ui_force_scale : ui_window_scale(w);
    BOOL changed = k != ui_k;
    if (changed) ui_set_scale(k);
    if (!IsIconic(w)) ui_window_size(w, cw, ch);
    return changed;
}

void ui_redraw(HWND w) { RedrawWindow(w, NULL, NULL, RDW_INVALIDATE | RDW_ALLCHILDREN | RDW_UPDATENOW); }

void ui_fade_in(HWND w)
{
    /* Settings > Accessibility > Visual effects > Animation effects off: just show it */
    BOOL animate = TRUE;
    if (SystemParametersInfoW(SPI_GETCLIENTAREAANIMATION, 0, &animate, 0) && !animate) {
        ShowWindow(w, SW_SHOW);
        return;
    }
    SetWindowLongW(w, GWL_EXSTYLE, GetWindowLongW(w, GWL_EXSTYLE) | WS_EX_LAYERED);
    SetLayeredWindowAttributes(w, 0, 0, LWA_ALPHA);
    SetPropW(w, L"DwFade", (HANDLE)(INT_PTR)1);
    ShowWindow(w, SW_SHOW);
    SetTimer(w, UI_FADE_TIMER, 15, NULL);
}

BOOL ui_fade_step(HWND w)
{
    INT_PTR a = (INT_PTR)GetPropW(w, L"DwFade") + 26;
    if (a >= 255) {
        KillTimer(w, UI_FADE_TIMER);
        RemovePropW(w, L"DwFade");
        SetWindowLongW(w, GWL_EXSTYLE, GetWindowLongW(w, GWL_EXSTYLE) & ~WS_EX_LAYERED);
        ui_redraw(w);
        return FALSE;
    }
    SetPropW(w, L"DwFade", (HANDLE)a);
    SetLayeredWindowAttributes(w, 0, (BYTE)a, LWA_ALPHA);
    return TRUE;
}

BOOL ui_frame_message(HWND w, UINT msg, WPARAM wp, LPARAM lp, const UiCanvas *scene, int header, LRESULT *result)
{
    switch (msg) {
    case WM_ERASEBKGND:
        *result = 1;
        return TRUE;
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(w, &ps);
        if (scene && scene->dc)
            BitBlt(dc, ps.rcPaint.left, ps.rcPaint.top, ps.rcPaint.right - ps.rcPaint.left,
                   ps.rcPaint.bottom - ps.rcPaint.top, scene->dc, ps.rcPaint.left, ps.rcPaint.top, SRCCOPY);
        EndPaint(w, &ps);
        *result = 0;
        return TRUE;
    }
    case WM_PRINTCLIENT:
        if (scene && scene->dc) BitBlt((HDC)wp, 0, 0, scene->w, scene->h, scene->dc, 0, 0, SRCCOPY);
        *result = 0;
        return TRUE;
    case WM_NCHITTEST: {
        LRESULT hit = DefWindowProcW(w, msg, wp, lp);
        POINT p = { (short)LOWORD(lp), (short)HIWORD(lp) };
        ScreenToClient(w, &p);
        *result = (hit == HTCLIENT && p.y < ui_s((float)header)) ? HTCAPTION : hit;
        return TRUE;
    }
    case WM_SETCURSOR: {
        HWND ch = (HWND)wp;
        if (ch != w && GetParent(ch) == w && IsWindowEnabled(ch) && ui_kind(ch) != UB_STATIC) {
            SetCursor(LoadCursorW(NULL, IDC_HAND));
            *result = TRUE;
            return TRUE;
        }
        return FALSE;
    }
    case WM_NOTIFY: {
        NMHDR *nm = (NMHDR *)lp;
        if (nm->code == NM_CUSTOMDRAW && GetParent(nm->hwndFrom) == w) {
            *result = ui_custom_draw(w, (NMCUSTOMDRAW *)lp, scene);
            return TRUE;
        }
        return FALSE;
    }
    case WM_DRAWITEM:
        if (ui_draw_item(w, (DRAWITEMSTRUCT *)lp, scene)) { *result = TRUE; return TRUE; }
        return FALSE;
    case WM_MEASUREITEM:
        if (ui_measure_item((MEASUREITEMSTRUCT *)lp)) { *result = TRUE; return TRUE; }
        return FALSE;
    case WM_TIMER:
        if (wp == UI_FADE_TIMER) { ui_fade_step(w); *result = 0; return TRUE; }
        return FALSE;
    }
    return FALSE;
}

int ui_language_menu(HWND owner, HWND button, int current)
{
    RECT r;
    HMENU m = CreatePopupMenu();
    if (!m) return -1;
    if (!g_menuBrush) g_menuBrush = CreateSolidBrush(RGB(24, 24, 27));
    MENUINFO info;
    memset(&info, 0, sizeof(info));
    info.cbSize = sizeof(info);
    info.fMask = MIM_BACKGROUND;
    info.hbrBack = g_menuBrush;
    SetMenuInfo(m, &info);
    for (int i = 0; i < dw_language_count; i++) {
        MENUITEMINFOW it;
        memset(&it, 0, sizeof(it));
        it.cbSize = sizeof(it);
        /* drawn by hand, but with its name as text, so screen readers can read it */
        it.fMask = MIIM_FTYPE | MIIM_ID | MIIM_STRING | MIIM_DATA | MIIM_STATE;
        it.fType = MFT_OWNERDRAW;
        it.fState = i == current ? MFS_CHECKED : 0;
        it.wID = (UINT)(i + 1);
        it.dwItemData = (ULONG_PTR)i;
        it.dwTypeData = (wchar_t *)dw_languages[i].text[S_LANG_NAME];
        InsertMenuItemW(m, (UINT)i, TRUE, &it);
    }
    g_menuCurrent = current;
    GetWindowRect(button, &r);
    UINT flags = TPM_RETURNCMD | TPM_TOPALIGN | TPM_RIGHTBUTTON | (ui_rtl ? TPM_LEFTALIGN : TPM_RIGHTALIGN);
    int pick = (int)TrackPopupMenu(m, flags, ui_rtl ? r.left : r.right, r.bottom, 0, owner, NULL);
    DestroyMenu(m);
    return pick > 0 ? pick - 1 : -1;
}

/*
 * Display Warden - the look of its windows (the main window and the setup), drawn by hand: dark, with
 * brass, rounded cards and its own buttons, in the style of the maintainer's other projects.
 *
 * Shapes are drawn with GDI+ (smooth edges and gradients), text with GDI (DrawText finds a font for
 * every script, Hindi, Arabic or Japanese included). Everything that does not react to the mouse is
 * painted once into the "scene", a bitmap of the whole window; buttons and switches are real Windows
 * buttons that paint themselves on top of it (custom draw), so the keyboard, Alt shortcuts and screen
 * readers work as in any other window.
 *
 * Sizes are given at 100 % display scale and multiplied by ui_k. For right-to-left languages every
 * rectangle is mirrored (ui_rtl): code is written left to right, the helpers flip it.
 */
#ifndef DW_UI_H
#define DW_UI_H

#include <windows.h>
#include <commctrl.h>
#include <gdiplus.h>

/* colors as 0xAARRGGBB */
#define UI_BACK        0xFF0C0C0Du
#define UI_FOOT        0xFF111113u
#define UI_LINE        0xFF2E2E34u
#define UI_FORE        0xFFE8E8ECu
#define UI_DIM         0xFF8E8E96u
#define UI_FAINT       0xFF54545Cu
#define UI_BRASS       0xFFD1A84Du
#define UI_BRASS_LIGHT 0xFFF6D892u
#define UI_BRASS_DARK  0xFF8A6424u
#define UI_BLUE        0xFF3868ECu
#define UI_OK          0xFF6CD67Cu
#define UI_WARN        0xFFFFC448u
#define UI_BAD         0xFFFF605Cu

typedef enum { UI_MOOD_OK, UI_MOOD_WARN, UI_MOOD_BAD, UI_MOOD_INFO, UI_MOOD_BUSY } UiMood;

/* What a control looks like (kept in its GWLP_USERDATA). */
typedef enum {
    UB_PRIMARY,       /* brass */
    UB_GHOST,         /* outlined */
    UB_DANGER,        /* red */
    UB_MIN,           /* title bar: minimize */
    UB_CLOSE,         /* title bar: close */
    UB_LANG,          /* title bar: a globe and the short name of the language */
    UB_LINK,          /* a web address in brass */
    UB_SWITCH_RIGHT,  /* a check box drawn as a switch: the words left, the switch right */
    UB_SWITCH_LEFT,   /* the switch left, the words right of it */
    UB_STATIC         /* an owner-drawn static control: shows the scene, has a name for screen readers */
} UiKind;

extern float ui_k;      /* display scale, 1 = 96 dpi */
extern BOOL  ui_rtl;    /* the language is written right to left: layout mirrored */
extern float ui_force_scale;   /* > 0: windows use this scale, whatever the screen (screenshots) */

int   ui_s(float v);    /* v at the current scale, rounded */
float ui_f(float v);    /* v at the current scale */

typedef struct {
    HFONT kicker, body, small, label, step, heading, button, bold, menu;
    float tracking;     /* letter spacing of upper-case labels, 1 = normal, 0 = none */
} UiFonts;
extern UiFonts ui_font;

void ui_init(void);                       /* GDI+ and the common controls on */
void ui_done(void);                       /* fonts and GDI+ off */
void ui_set_language(const char *code);   /* fonts and writing direction for this language */
void ui_set_scale(float k);               /* new display scale: fonts again */

/* A bitmap to paint on. cv_g gives GDI+ for shapes, cv_dc the DC for text; switching between them
 * flushes the other. Coordinates passed to the ui_ helpers are left to right, from the top left of
 * the canvas, and mirrored when mirror is set. */
typedef struct {
    HDC dc;
    HBITMAP bmp, old;
    void *bits;
    int w, h;
    BOOL mirror;
    GpGraphics *g;
} UiCanvas;

BOOL cv_init(UiCanvas *c, int w, int h);
void cv_free(UiCanvas *c);
GpGraphics *cv_g(UiCanvas *c);
HDC  cv_dc(UiCanvas *c);
BOOL cv_save_png(UiCanvas *c, const wchar_t *file);

/* ---- painting ---------------------------------------------------------------------------------- */
extern BOOL ui_own_border;   /* no rounded corners from Windows (Windows 10): the scene draws an edge */
/* Background, the two lights, the darker foot from y = foot down, grain and edge. W = width at 100 %. */
void ui_backdrop(UiCanvas *c, float W, float foot);
/* The header both windows share: the screens, DISPLAY / WARDEN with the version, and the subtitle.
 * Returns the y (at 100 %) for the web link below the subtitle. */
int  ui_header(UiCanvas *c, float W, const wchar_t *subtitle, const wchar_t *version);
void ui_fill(UiCanvas *c, float x, float y, float w, float h, ARGB color);
void ui_glow(UiCanvas *c, float x, float y, float w, float h, ARGB color);
void ui_grain(UiCanvas *c);
void ui_card(UiCanvas *c, float x, float y, float w, float h);
void ui_hline(UiCanvas *c, float x, float y, float w, ARGB color);
void ui_badge(UiCanvas *c, float x, float y, float size, UiMood mood, int spin);
ARGB ui_mood_color(UiMood mood);
void ui_screens_art(UiCanvas *c, float right, float floor);        /* the three screens in the header */
void ui_folder(UiCanvas *c, float x, float cy);
void ui_progress(UiCanvas *c, float x, float y, float w, float p);
/* The title: the kicker in small capitals above, the big brass word, the version as a pill. */
void ui_title(UiCanvas *c, const wchar_t *kicker, const wchar_t *title, const wchar_t *version);
/* Three steps with lines between them; step is 1..3, the ones before it get a check. */
void ui_steps(UiCanvas *c, float x, float y, float width, const wchar_t *const names[3], int step);
/* A small map of screens: rects are in the box, present[i] FALSE draws screen i as missing. */
void ui_screen_map(UiCanvas *c, const RECT *rects, const BOOL *present, const BOOL *primary,
                   const int *members, int n);

/* Text: flags are DT_* (DT_WORDBREAK, DT_END_ELLIPSIS, ...); left and right swap in mirrored canvases.
 * Returns the height used. */
int  ui_text(UiCanvas *c, const wchar_t *s, HFONT f, ARGB color, int x, int y, int w, int h, UINT flags);
/* Upper case with letter spacing (spacing at 100 %); returns the x after it (left to right). */
float ui_tracked(UiCanvas *c, const wchar_t *s, HFONT f, ARGB color, float x, float y, float spacing);
int  ui_text_height(HFONT f, const wchar_t *s, int w, UINT flags);
int  ui_text_width(HFONT f, const wchar_t *s, UINT flags);
float ui_tracked_width(HFONT f, const wchar_t *s, float spacing);

/* ---- controls -------------------------------------------------------------------------------- */
HWND ui_button(HWND parent, int id, UiKind kind, const wchar_t *text);
HWND ui_switch(HWND parent, int id, UiKind kind, const wchar_t *text, BOOL on);
HWND ui_static(HWND parent, int id);
void ui_place(HWND parent, HWND child, int x, int y, int w, int h);  /* 100 % coordinates, mirrored */
void ui_set_text(HWND child, const wchar_t *text);
void ui_set_kind(HWND child, UiKind kind);
UiKind ui_kind(HWND child);
int  ui_button_width(HWND child, int min);   /* the width (at 100 %) its words need, at least min */

/* Draws one control into c (the size of the control), with the scene behind it. state: CDIS_* */
void ui_draw_control(UiCanvas *c, HWND child, UINT state, const UiCanvas *scene, int sx, int sy);
/* WM_NOTIFY NM_CUSTOMDRAW and WM_DRAWITEM of the parent; return the result of the message. */
LRESULT ui_custom_draw(HWND parent, NMCUSTOMDRAW *cd, const UiCanvas *scene);
BOOL ui_draw_item(HWND parent, DRAWITEMSTRUCT *di, const UiCanvas *scene);
BOOL ui_measure_item(MEASUREITEMSTRUCT *mi);
/* The whole window (scene and every control) into out, for screenshots. */
void ui_compose(HWND parent, const UiCanvas *scene, UiCanvas *out);

/* ---- the window frame -------------------------------------------------------------------------- */
/* A window without the title bar of Windows: drop shadow, rounded corners and a brass edge on
 * Windows 11. w and h at 100 %; the window is centered on the screen of the mouse. */
HWND ui_window(HINSTANCE inst, const wchar_t *cls, const wchar_t *title, WNDPROC proc, HICON icon,
               int w, int h, void *param);
float ui_window_scale(HWND w);
void  ui_window_size(HWND w, int cw, int ch);   /* new client size at 100 %, kept on the screen */
/* The windows have one size for each scale (cw x ch at 100 %). On WM_WINDOWPOSCHANGING this puts that
 * size back when someone else, Windows itself for example, wants another one. */
void  ui_keep_size(HWND w, WINDOWPOS *p, int cw, int ch);
/* After the screens changed or before showing a hidden window again: takes the scale of the screen the
 * window is on now, its size for that scale and a place inside that screen's work area. TRUE when the
 * scale changed. */
BOOL  ui_window_fit(HWND w, int cw, int ch);
/* Handles what all hand-drawn windows have in common (painting the scene, dragging by the header,
 * the hand cursor, the drawing of the controls). Returns TRUE if it handled msg (*result is set). */
BOOL ui_frame_message(HWND w, UINT msg, WPARAM wp, LPARAM lp, const UiCanvas *scene, int header, LRESULT *result);
void ui_redraw(HWND w);
void ui_fade_in(HWND w);
BOOL ui_fade_step(HWND w);   /* on the fade timer; FALSE when done */
#define UI_FADE_TIMER 77

/* The language list under the globe button; returns the chosen language index or -1. */
int ui_language_menu(HWND owner, HWND button, int current);

#endif

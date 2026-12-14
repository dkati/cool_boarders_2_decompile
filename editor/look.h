/* look.c: how the pages of the settings and of the guide are drawn */
#pragma once
#include <commctrl.h>
typedef struct {
    HDC dc, to;
    HBITMAP bitmap;
    HGDIOBJ old;
    uint32_t *p;
    int w, h, x, y;
} Canvas;

int canvas_begin(Canvas *c, HDC to, RECT r); /* what is drawn on it comes to the screen at canvas_end */
void canvas_end(Canvas *c);
COLORREF mix(int a, int b, int percent);     /* of two of Windows' colours */
COLORREF quiet(void);
COLORREF line_colour(void);
void box(Canvas *c, double x0, double y0, double x1, double y1, double round, COLORREF colour); /* with smooth edges */
void words(Canvas *c, const wchar_t *s, RECT r, HFONT f, COLORREF colour, UINT how);
void group_line(const DRAWITEMSTRUCT *d, const wchar_t *name, HFONT font, HFONT bold); /* a line of the list at the left */
void draw_switch(const NMCUSTOMDRAW *d, HFONT font); /* a check box as a switch */

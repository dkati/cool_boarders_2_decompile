/* What the pages of the settings and of the guide are drawn with */
#define UNICODE
#include <windows.h>
#include <math.h>
#include "editor.h"
#include "look.h"

static int px(int n) /* as on the pages */
{
    static int dpi;
    if (!dpi) {
        HDC dc = GetDC(NULL);
        dpi = GetDeviceCaps(dc, LOGPIXELSX);
        ReleaseDC(NULL, dc);
    }
    return MulDiv(n, dpi, 96);
}

int canvas_begin(Canvas *c, HDC to, RECT r) /* what is drawn on it comes to the screen at canvas_end */
{
    BITMAPINFO i = {.bmiHeader = {.biSize = sizeof i.bmiHeader, .biPlanes = 1, .biBitCount = 32}};
    *c = (Canvas){.to = to, .x = r.left, .y = r.top, .w = r.right - r.left, .h = r.bottom - r.top};
    i.bmiHeader.biWidth = c->w;
    i.bmiHeader.biHeight = -c->h;
    c->dc = CreateCompatibleDC(to);
    c->bitmap = CreateDIBSection(c->dc, &i, DIB_RGB_COLORS, (void **)&c->p, NULL, 0);
    if (!c->bitmap) {
        DeleteDC(c->dc);
        return 0;
    }
    c->old = SelectObject(c->dc, c->bitmap);
    SetBkMode(c->dc, TRANSPARENT);
    return 1;
}

void canvas_end(Canvas *c)
{
    BitBlt(c->to, c->x, c->y, c->w, c->h, c->dc, 0, 0, SRCCOPY);
    SelectObject(c->dc, c->old);
    DeleteObject(c->bitmap);
    DeleteDC(c->dc);
}

COLORREF mix(int a, int b, int percent) /* of two of Windows' colours */
{
    COLORREF p = GetSysColor(a), q = GetSysColor(b);
#define PART(get) ((get(p) * percent + get(q) * (100 - percent)) / 100)
    return RGB(PART(GetRValue), PART(GetGValue), PART(GetBValue));
#undef PART
}
COLORREF quiet(void) { return mix(COLOR_WINDOWTEXT, COLOR_WINDOW, 62); }
COLORREF line_colour(void) { return mix(COLOR_WINDOWTEXT, COLOR_WINDOW, 12); }

/* A box with round corners and smooth edges */
void box(Canvas *c, double x0, double y0, double x1, double y1, double round, COLORREF colour)
{
    int rgb[3] = {GetBValue(colour), GetGValue(colour), GetRValue(colour)};
    GdiFlush();
    for (int y = y0 < 0 ? 0 : (int)y0; y < c->h && y < y1; y++)
        for (int x = x0 < 0 ? 0 : (int)x0; x < c->w && x < x1; x++) {
            double dx = fabs(x + 0.5 - (x0 + x1) / 2) - (x1 - x0) / 2 + round;
            double dy = fabs(y + 0.5 - (y0 + y1) / 2) - (y1 - y0) / 2 + round;
            double out = sqrt((dx > 0 ? dx * dx : 0) + (dy > 0 ? dy * dy : 0)) - round, in = 0.5 - out;
            uint8_t *q = (uint8_t *)&c->p[y * c->w + x];
            if (in <= 0)
                continue;
            for (int k = 0; k < 3; k++)
                q[k] = (uint8_t)(q[k] + (rgb[k] - q[k]) * (in > 1 ? 1 : in) + 0.5);
        }
}

void words(Canvas *c, const wchar_t *s, RECT r, HFONT f, COLORREF colour, UINT how)
{
    SelectObject(c->dc, f);
    SetTextColor(c->dc, colour);
    DrawTextW(c->dc, s, -1, &r, how | DT_NOPREFIX);
}

void group_line(const DRAWITEMSTRUCT *d, const wchar_t *name, HFONT font, HFONT bold)
{
    Canvas c;
    RECT r = d->rcItem;
    if ((int)d->itemID < 0 || !canvas_begin(&c, d->hDC, r))
        return;
    int chosen = (d->itemState & ODS_SELECTED) != 0;
    r = (RECT){0, 0, c.w, c.h};
    FillRect(c.dc, &r, GetSysColorBrush(COLOR_BTNFACE));
    if (chosen) {
        box(&c, 0, px(2), c.w, c.h - px(2), px(6), GetSysColor(COLOR_WINDOW));
        box(&c, px(2), c.h / 2.0 - px(8), px(5), c.h / 2.0 + px(8), px(1), GetSysColor(COLOR_HIGHLIGHT));
    }
    r.left = px(16);
    words(&c, name, r, chosen ? bold : font, GetSysColor(COLOR_WINDOWTEXT), DT_SINGLELINE | DT_VCENTER);
    if ((d->itemState & ODS_FOCUS) && !(d->itemState & ODS_NOFOCUSRECT)) {
        r = (RECT){px(1), px(3), c.w - px(1), c.h - px(3)};
        SetTextColor(c.dc, GetSysColor(COLOR_WINDOWTEXT));
        DrawFocusRect(c.dc, &r);
    }
    canvas_end(&c);
}

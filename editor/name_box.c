/* The player's name on the page of the settings: four letters, as in the options of the PS1 game and with its own pictures of
 * them, from the player's disc. Click one and type, or turn through all with up and down or the mouse wheel. */
#define UNICODE
#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <string.h>
#include "editor.h"
#include "look.h"
#include "../port/settings.h"

static uint32_t picture[LETTERS_W * LETTERS_H];
static int have_picture, at; /* at: the letter that is chosen */
static HFONT font;
static char name[NAME_LETTERS + 1] = "????";

void name_box_show(HWND w)
{
    have_picture = shot_letters(picture);
    strcpy(name, strlen(opt_name) == NAME_LETTERS ? opt_name : "????");
    InvalidateRect(w, NULL, FALSE);
}

static void letter(Canvas *c, char what, RECT r)
{
    int n = what - '0', grow = (r.right - r.left) / LETTER;
    if (!have_picture) {
        wchar_t s[2] = {(wchar_t)(what == '?' ? '_' : what), 0};
        words(c, s, r, font, RGB(255, 220, 60), DT_SINGLELINE | DT_CENTER | DT_VCENTER);
        return;
    }
    int x0 = (r.left + r.right - LETTER * grow) / 2, y0 = (r.top + r.bottom - LETTER * grow) / 2;
    GdiFlush();
    for (int i = 0; i < LETTER * grow * LETTER * grow; i++) {
        int x = i % (LETTER * grow), y = i / (LETTER * grow), to_x = x0 + x, to_y = y0 + y;
        uint32_t p = picture[(n / 16 * LETTER + y / grow) * LETTERS_W + n % 16 * LETTER + x / grow];
        if (p && to_x >= 0 && to_x < c->w && to_y >= 0 && to_y < c->h)
            c->p[to_y * c->w + to_x] = p & 0xFFFFFF;
    }
}

static void paint(HWND w, HDC dc)
{
    Canvas c;
    RECT r;
    GetClientRect(w, &r);
    if (!canvas_begin(&c, dc, r))
        return;
    FillRect(c.dc, &r, GetSysColorBrush(COLOR_WINDOW));
    for (int i = 0; i < NAME_LETTERS; i++) {
        int wide = r.right / NAME_LETTERS, on = i == at && GetFocus() == w;
        RECT q = {i * wide + 1, 1, (i + 1) * wide - 3, r.bottom - 1};
        box(&c, q.left, q.top, q.right, q.bottom, 6, on ? GetSysColor(COLOR_HIGHLIGHT) : RGB(40, 44, 52));
        box(&c, q.left + 2, q.top + 2, q.right - 2, q.bottom - 2, 4, RGB(40, 44, 52));
        InflateRect(&q, -3, -3);
        letter(&c, name[i], q);
    }
    canvas_end(&c);
}

static void set(HWND w, char what)
{
    name[at] = what;
    settings_name(name);
    InvalidateRect(w, NULL, FALSE);
}

static void turn(HWND w, int by) /* through the letters, as in the game */
{
    int n = (int)strlen(name_letters);
    set(w, name_letters[((int)(strchr(name_letters, name[at]) - name_letters) + by + n) % n]);
}

static void go(HWND w, int to)
{
    at = to < 0 ? 0 : to >= NAME_LETTERS ? NAME_LETTERS - 1 : to;
    InvalidateRect(w, NULL, FALSE);
}

static void typed(HWND w, wchar_t c)
{
    static const char keys[] = ".%*!?& _", as[] = ":;<[\\]??"; /* the signs are at the places of others */
    const char *sign = c && c < 128 ? strchr(keys, (char)c) : NULL;
    if (c == 8) { /* back */
        if (name[at] == '?')
            go(w, at - 1);
        set(w, '?');
        return;
    }
    c = c >= 'a' && c <= 'z' ? c - 32 : c;
    if (sign)
        set(w, as[sign - keys]);
    else if ((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9'))
        set(w, (char)c);
    else
        return;
    go(w, at + 1);
}

static LRESULT CALLBACK proc(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    static int wheel;
    switch (m) {
    case WM_PAINT: {
        PAINTSTRUCT p;
        paint(w, BeginPaint(w, &p));
        EndPaint(w, &p);
        return 0;
    }
    case WM_PRINTCLIENT:
        paint(w, (HDC)wp);
        return 0;
    case WM_ERASEBKGND:
        return 1;
    case WM_GETDLGCODE:
        return DLGC_WANTARROWS | DLGC_WANTCHARS;
    case WM_SETFOCUS:
    case WM_KILLFOCUS:
        wheel = 0;
        InvalidateRect(w, NULL, FALSE);
        return 0;
    case WM_LBUTTONDOWN: {
        RECT r;
        GetClientRect(w, &r);
        SetFocus(w);
        go(w, GET_X_LPARAM(lp) / (r.right / NAME_LETTERS));
        return 0;
    }
    case WM_MOUSEWHEEL:
        wheel += GET_WHEEL_DELTA_WPARAM(wp);
        for (; wheel >= WHEEL_DELTA; wheel -= WHEEL_DELTA)
            turn(w, -1);
        for (; wheel <= -WHEEL_DELTA; wheel += WHEEL_DELTA)
            turn(w, 1);
        return 0;
    case WM_KEYDOWN:
        if (wp == VK_LEFT || wp == VK_RIGHT)
            go(w, at + (wp == VK_LEFT ? -1 : 1));
        if (wp == VK_UP || wp == VK_DOWN)
            turn(w, wp == VK_UP ? -1 : 1);
        if (wp == VK_DELETE)
            set(w, '?');
        return 0;
    case WM_CHAR:
        typed(w, (wchar_t)wp);
        return 0;
    }
    return DefWindowProcW(w, m, wp, lp);
}

HWND name_box(HWND parent, int id, HFONT f)
{
    WNDCLASSW c = {.lpfnWndProc = proc, .lpszClassName = L"cb2_name", .hInstance = GetModuleHandleW(NULL)};
    c.hCursor = LoadCursorW(NULL, IDC_HAND);
    RegisterClassW(&c);
    font = f;
    return CreateWindowExW(0, c.lpszClassName, L"Your name", WS_CHILD | WS_TABSTOP, 0, 0, 10, 10, parent, (HMENU)(INT_PTR)id, c.hInstance, NULL);
}

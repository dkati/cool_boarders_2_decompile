/* The player's name on the page of the settings: four letters, as in the options of the PS1 game and with its own pictures of
 * them, from the player's disc. Click one for a window with all letters and signs, or type. */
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
static HWND letters; /* the window with all of them, while it is open */
static int pick;     /* the one that is marked there */
enum { COLUMNS = 12, ROWS = 4, CELL = 42, EDGE = 8 };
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

static void letters_close(void)
{
    HWND w = letters;
    letters = NULL; /* closing it makes another window the active one, and that closes it too */
    if (w)
        DestroyWindow(w);
}

static void set(HWND w, char what)
{
    letters_close();
    name[at] = what;
    settings_name(name);
    InvalidateRect(w, NULL, FALSE);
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

/* ---- the window with all letters: closed by a choice, Escape or a click beside it ---- */
static int px(int n)
{
    HDC dc = GetDC(NULL);
    int dpi = GetDeviceCaps(dc, LOGPIXELSX);
    ReleaseDC(NULL, dc);
    return MulDiv(n, dpi, 96);
}

static void letters_paint(HWND w, HDC dc)
{
    Canvas c;
    RECT r;
    int cell = px(CELL), edge = px(EDGE);
    GetClientRect(w, &r);
    if (!canvas_begin(&c, dc, r))
        return;
    FillRect(c.dc, &r, GetSysColorBrush(COLOR_WINDOW));
    for (int i = 0; name_letters[i]; i++) {
        RECT q = {edge + i % COLUMNS * cell + 1, edge + i / COLUMNS * cell + 1, edge + (i % COLUMNS + 1) * cell - 1, edge + (i / COLUMNS + 1) * cell - 1};
        box(&c, q.left, q.top, q.right, q.bottom, 6, i == pick ? GetSysColor(COLOR_HIGHLIGHT) : RGB(40, 44, 52));
        box(&c, q.left + 3, q.top + 3, q.right - 3, q.bottom - 3, 4, RGB(40, 44, 52));
        letter(&c, name_letters[i], q);
    }
    canvas_end(&c);
}

static void letters_choose(HWND box, int n)
{
    SetFocus(box);
    set(box, name_letters[n]);
}

static LRESULT CALLBACK letters_proc(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    HWND box = (HWND)GetWindowLongPtrW(w, GWLP_USERDATA);
    int edge = px(EDGE), cell = px(CELL), x = GET_X_LPARAM(lp) - edge, y = GET_Y_LPARAM(lp) - edge;
    int there = x >= 0 && y >= 0 && x < COLUMNS * cell && y < ROWS * cell ? y / cell * COLUMNS + x / cell : -1; /* under the mouse */
    int count = (int)strlen(name_letters); /* the last place is empty */
    switch (m) {
    case WM_PAINT: {
        PAINTSTRUCT p;
        letters_paint(w, BeginPaint(w, &p));
        EndPaint(w, &p);
        return 0;
    }
    case WM_PRINTCLIENT:
        letters_paint(w, (HDC)wp);
        return 0;
    case WM_ERASEBKGND:
        return 1;
    case WM_MOUSEMOVE:
        if (there >= 0 && there < count && there != pick) {
            pick = there;
            InvalidateRect(w, NULL, FALSE);
        }
        return 0;
    case WM_LBUTTONDOWN:
        if (there >= 0 && there < count)
            letters_choose(box, there);
        return 0;
    case WM_KEYDOWN: {
        int to = pick + (wp == VK_RIGHT) - (wp == VK_LEFT) + COLUMNS * ((wp == VK_DOWN) - (wp == VK_UP));
        if (to >= 0 && to < count)
            pick = to;
        InvalidateRect(w, NULL, FALSE);
        return 0;
    }
    case WM_CHAR:
        if (wp == VK_RETURN) {
            letters_choose(box, pick);
        } else {
            SetFocus(box);
            letters_close();
            if (wp != VK_ESCAPE)
                typed(box, (wchar_t)wp);
        }
        return 0;
    case WM_ACTIVATE:
        if (LOWORD(wp) == WA_INACTIVE && letters == w)
            letters_close();
        return 0;
    case WM_CLOSE:
        letters_close();
        return 0;
    }
    return DefWindowProcW(w, m, wp, lp);
}

static void letters_open(HWND box)
{
    enum { STYLE = WS_POPUP | WS_CAPTION | WS_SYSMENU };
    RECT r = {0, 0, COLUMNS * px(CELL) + 2 * px(EDGE), ROWS * px(CELL) + 2 * px(EDGE)}, b;
    MONITORINFO screen = {.cbSize = sizeof screen};
    letters_close();
    AdjustWindowRect(&r, STYLE, FALSE);
    GetWindowRect(box, &b);
    GetMonitorInfoW(MonitorFromWindow(box, MONITOR_DEFAULTTONEAREST), &screen);
    int w = r.right - r.left, h = r.bottom - r.top, x = b.right - w, y = b.bottom + px(6);
    if (y + h > screen.rcWork.bottom)
        y = b.top - px(6) - h;
    if (x + w > screen.rcWork.right)
        x = screen.rcWork.right - w;
    if (x < screen.rcWork.left)
        x = screen.rcWork.left;
    pick = (int)(strchr(name_letters, name[at]) - name_letters);
    letters = CreateWindowExW(0, L"cb2_letters", L"Choose a letter", STYLE, x, y, w, h, GetAncestor(box, GA_ROOT), NULL, GetModuleHandleW(NULL), NULL);
    if (!letters)
        return;
    SetWindowLongPtrW(letters, GWLP_USERDATA, (LONG_PTR)box);
    ShowWindow(letters, SW_SHOW);
}

static LRESULT CALLBACK proc(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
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
        InvalidateRect(w, NULL, FALSE);
        return 0;
    case WM_LBUTTONDOWN: {
        RECT r;
        GetClientRect(w, &r);
        SetFocus(w);
        go(w, GET_X_LPARAM(lp) / (r.right / NAME_LETTERS));
        letters_open(w);
        return 0;
    }
    case WM_KEYDOWN:
        if (wp == VK_LEFT || wp == VK_RIGHT)
            go(w, at + (wp == VK_LEFT ? -1 : 1));
        if (wp == VK_DOWN)
            letters_open(w);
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
    c.lpfnWndProc = letters_proc;
    c.lpszClassName = L"cb2_letters";
    RegisterClassW(&c);
    c.lpszClassName = L"cb2_name";
    c.lpfnWndProc = proc;
    font = f;
    return CreateWindowExW(0, c.lpszClassName, L"Your name", WS_CHILD | WS_TABSTOP, 0, 0, 10, 10, parent, (HMENU)(INT_PTR)id, c.hInstance, NULL);
}

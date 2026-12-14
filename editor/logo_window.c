/* A small window of the page of the clothes: the player's own picture in one place of a jacket or pants. It stands beside
 * the rider, who shows each change at once */
#define UNICODE
#include <windows.h>
#include <commctrl.h>
#include <commdlg.h>
#include "editor.h"
#include "look.h"
#include "logo_window.h"

enum { LARGE_SMALL = 1, ACROSS_IT, DOWN_IT, CUT, OTHER_PICTURE, REMOVE, CLOSE, HIGH_LINE = 34, WIDE = 350 };
static HWND win;
static Clothes *clothes;
static int place, note;
static void (*changed)(void);
static HFONT font;

static int px(int n)
{
    HDC dc = GetDC(NULL);
    int dpi = GetDeviceCaps(dc, LOGPIXELSX);
    ReleaseDC(NULL, dc);
    return MulDiv(n, dpi, 96);
}

static int choose(HWND owner)
{
    wchar_t file[MAX_PATH] = L"";
    OPENFILENAMEW o = {.lStructSize = sizeof o, .hwndOwner = owner, .lpstrFile = file, .nMaxFile = MAX_PATH, .lpstrTitle = L"Choose a picture"};
    o.lpstrFilter = L"Pictures (*.png, *.jpg, *.bmp, *.gif)\0*.png;*.jpg;*.jpeg;*.bmp;*.gif;*.tif;*.tiff;*.webp\0All files\0*.*\0";
    o.Flags = OFN_FILEMUSTEXIST | OFN_HIDEREADONLY | OFN_NOCHANGEDIR | OFN_EXPLORER;
    return GetOpenFileNameW(&o) && logo_take(file);
}

int logo_take(const wchar_t *file)
{
    Image m = {0};
    const ClothPicture *p = image_load(&m, file, LOGO_MOST) ? cloth_picture(m.bgra, m.w, m.h) : NULL;
    Logo *l = &clothes->logo[place];
    image_free(&m);
    if (!p) {
        MessageBoxW(win ? win : frame, L"This file could not be opened as a picture.", L"Clothes", MB_OK | MB_ICONWARNING);
        return 0;
    }
    if (l->picture) { /* another one goes where the old one was */
        l->picture = p;
        l->cut = cloth_picture_ground(p);
    } else {
        *l = clothes_new_logo(clothes, place, p);
    }
    changed();
    return 1;
}

static HWND item(int id) { return GetDlgItem(win, id); }

static void show(void)
{
    const Logo *l = &clothes->logo[place];
    SendMessageW(item(LARGE_SMALL), TBM_SETPOS, TRUE, l->size);
    SendMessageW(item(ACROSS_IT), TBM_SETPOS, TRUE, l->x);
    SendMessageW(item(DOWN_IT), TBM_SETPOS, TRUE, l->y);
    SendMessageW(item(CUT), BM_SETCHECK, l->cut ? BST_CHECKED : BST_UNCHECKED, 0);
}

static HWND make(const wchar_t *kind, int id, const wchar_t *text, DWORD style, int x, int y, int w, int h)
{
    HWND q = CreateWindowExW(0, kind, text, WS_CHILD | WS_VISIBLE | style, px(x), px(y), px(w), px(h), win, (HMENU)(INT_PTR)id, GetModuleHandleW(NULL), NULL);
    SendMessageW(q, WM_SETFONT, (WPARAM)font, 0);
    return q;
}

void logo_close(void)
{
    HWND w = win;
    win = NULL;
    if (w)
        DestroyWindow(w);
}

static LRESULT CALLBACK proc(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    Logo *l = clothes ? &clothes->logo[place] : NULL;
    switch (m) {
    case WM_HSCROLL:
        l->size = (int)SendMessageW(item(LARGE_SMALL), TBM_GETPOS, 0, 0);
        l->x = (int)SendMessageW(item(ACROSS_IT), TBM_GETPOS, 0, 0);
        l->y = (int)SendMessageW(item(DOWN_IT), TBM_GETPOS, 0, 0);
        changed();
        return 0;
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case CUT:
            l->cut = SendMessageW(item(CUT), BM_GETCHECK, 0, 0) == BST_CHECKED;
            changed();
            break;
        case OTHER_PICTURE:
            if (choose(w))
                show();
            break;
        case REMOVE:
            *l = (Logo){0};
            changed();
            logo_close();
            break;
        case CLOSE:
        case IDCANCEL:
            logo_close();
            break;
        }
        return 0;
    case WM_CTLCOLORSTATIC:
        SetBkMode((HDC)wp, TRANSPARENT);
        return (LRESULT)GetSysColorBrush(COLOR_BTNFACE);
    case WM_CLOSE:
        logo_close();
        return 0;
    }
    return DefWindowProcW(w, m, wp, lp);
}

int logo_message(MSG *m) { return win && GetActiveWindow() == win && IsDialogMessageW(win, m); }

static void slider(int id, const wchar_t *text, int line, int from, int to)
{
    make(L"STATIC", 0, text, 0, 16, 19 + line * HIGH_LINE, 80, 20);
    HWND s = make(TRACKBAR_CLASSW, id, text, WS_TABSTOP | TBS_HORZ | TBS_NOTICKS, 94, 14 + line * HIGH_LINE, WIDE - 94 - 10, 28);
    SendMessageW(s, TBM_SETRANGEMIN, FALSE, from);
    SendMessageW(s, TBM_SETRANGEMAX, TRUE, to);
    SendMessageW(s, TBM_SETPAGESIZE, 0, 4);
}

void logo_open(Clothes *c, int where, const wchar_t *title, HFONT f, void (*when_changed)(void))
{
    enum { STYLE = WS_POPUP | WS_CAPTION | WS_SYSMENU };
    static int there;
    logo_close();
    clothes = c;
    place = where;
    changed = when_changed;
    font = f;
    if (!c->logo[where].picture && !choose(frame))
        return;
    if (!there) {
        WNDCLASSW k = {.lpfnWndProc = proc, .lpszClassName = L"cb2_logo", .hInstance = GetModuleHandleW(NULL), .hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1)};
        k.hCursor = LoadCursorW(NULL, IDC_ARROW);
        there = RegisterClassW(&k);
    }
    note = c->kind == PANTS && where == LOGO_FRONT && c->rider != R_SNOW;
    RECT r = {0, 0, px(WIDE), px(184 + (note ? 38 : 0))}, b;
    AdjustWindowRect(&r, STYLE, FALSE);
    GetWindowRect(frame, &b); /* at the lower right, away from the rider */
    win = CreateWindowExW(0, L"cb2_logo", title, STYLE, b.right - (r.right - r.left) - px(30), b.bottom - (r.bottom - r.top) - px(50),
                          r.right - r.left, r.bottom - r.top, frame, NULL, GetModuleHandleW(NULL), NULL);
    if (!win)
        return;
    slider(LARGE_SMALL, L"Size", 0, LOGO_SMALLEST, LOGO_LARGEST);
    slider(ACROSS_IT, L"Left, right", 1, -32, 32);
    slider(DOWN_IT, L"Up, down", 2, -40, 40);
    make(L"BUTTON", CUT, L"Without its background", WS_TABSTOP | BS_AUTOCHECKBOX, 16, 116, 300, 24);
    if (note)
        make(L"STATIC", 0, L"Both legs have the same picture in the game: on the right one it is mirrored.", 0, 16, 144, WIDE - 32, 36);
    int y = note ? 184 : 146;
    make(L"BUTTON", OTHER_PICTURE, L"Other picture", WS_TABSTOP, 14, y, 118, 27);
    make(L"BUTTON", REMOVE, L"Remove", WS_TABSTOP, 138, y, 96, 27);
    make(L"BUTTON", CLOSE, L"Done", WS_TABSTOP | BS_DEFPUSHBUTTON, 240, y, 96, 27);
    show();
    ShowWindow(win, SW_SHOW);
    SetFocus(item(LARGE_SMALL));
}

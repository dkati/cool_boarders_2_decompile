/* The window of the workshop: tabs, and below them the page that was chosen */
#define UNICODE /* the macros of commctrl.h and the IDC_ names */
#include <windows.h>
#include <commctrl.h>
#include <objbase.h>
#include <stdio.h>
#include "editor.h"

enum { TABS = 1 };
static const wchar_t *const names[PAGES] = {L"Settings", L"Boards", L"Clothes", L"Controls", L"Guide"};

HWND frame;
static HWND tabs, pages[PAGES], focus[PAGES];
static HMENU menu;
static HFONT font;
static int dpi = 96, now;
static wchar_t board[MAX_PATH + 64];

static int px(int n) { return MulDiv(n, dpi, 96); }

static void title(void)
{
    wchar_t s[MAX_PATH + 128];
    _snwprintf(s, MAX_PATH + 128, L"%ls%lsCool Boarders 2 workshop", now == BOARDS ? board : L"", now == BOARDS ? L" - " : L"");
    s[MAX_PATH + 127] = 0;
    SetWindowTextW(frame, s);
}

void workshop_title(const wchar_t *text)
{
    _snwprintf(board, MAX_PATH + 64, L"%ls", text);
    board[MAX_PATH + 63] = 0;
    title();
}

/* One size: what is longer than the window has its own scroll bar */
#define STYLE (WS_OVERLAPPEDWINDOW & ~(WS_THICKFRAME | WS_MAXIMIZEBOX))

static void layout(void)
{
    RECT r;
    GetClientRect(frame, &r);
    RECT t = {0, 0, 0, 0};
    MoveWindow(tabs, px(10), px(8), r.right - px(20), px(60), TRUE);
    SendMessageW(tabs, TCM_GETITEMRECT, PAGES - 1, (LPARAM)&t); /* as high as their text needs */
    int high = t.bottom + px(3), top = px(8) + high;
    MoveWindow(tabs, px(10), px(8), r.right - px(20), high, TRUE);
    for (int i = 0; i < PAGES; i++)
        MoveWindow(pages[i], 0, top, r.right, r.bottom - top, TRUE);
}

static void look_again(void) /* the game may have changed the files */
{
    if (now == SETTINGS_PAGE)
        settings_page_show();
    if (now == CLOTHES_PAGE)
        clothes_page_show();
    if (now == CONTROLS_PAGE || now == GUIDE)
        controls_page_show(); /* the guide names the keys */
}

void workshop_page(int n)
{
    HWND f = GetFocus();
    if (f && IsChild(pages[now], f))
        focus[now] = f;
    if (n != SETTINGS_PAGE)
        music_page_show(0);
    now = n;
    TabCtrl_SetCurSel(tabs, n);
    look_again();
    for (int i = 0; i < PAGES; i++)
        ShowWindow(pages[i], i == n ? SW_SHOW : SW_HIDE);
    SetMenu(frame, n == BOARDS ? menu : NULL);
    title();
    SetFocus(focus[n] ? focus[n] : GetNextDlgTabItem(pages[n], NULL, FALSE));
}

static LRESULT CALLBACK proc(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    switch (m) {
    case WM_SIZE:
        if (wp != SIZE_MINIMIZED && tabs)
            layout();
        return 0;
    case WM_GETMINMAXINFO:
        ((MINMAXINFO *)lp)->ptMinTrackSize = (POINT){px(880), px(720)};
        return 0;
    case WM_ACTIVATE:
        if (LOWORD(wp) == WA_INACTIVE) {
            HWND f = GetFocus();
            if (f && IsChild(pages[now], f))
                focus[now] = f;
        } else if (tabs && pages[PAGES - 1]) {
            look_again();
            if (focus[now])
                SetFocus(focus[now]);
            return 0;
        }
        break;
    case WM_NOTIFY:
        if (((const NMHDR *)lp)->idFrom == TABS && ((const NMHDR *)lp)->code == TCN_SELCHANGE)
            workshop_page(TabCtrl_GetCurSel(tabs));
        return 0;
    case WM_COMMAND: /* the menu */
        return !lp && now == BOARDS ? SendMessageW(pages[BOARDS], m, wp, lp) : 0;
    case WM_MOUSEWHEEL:
        return 0;
    case WM_CLOSE:
        music_page_show(0);
        if (board_may_go())
            DestroyWindow(w);
        return 0;
    case WM_DESTROY:
        if (now != BOARDS)
            DestroyMenu(menu); /* the window only takes the one it has with it */
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(w, m, wp, lp);
}

int workshop_message(MSG *m)
{
    if (logo_message(m))
        return 1;
    if (GetActiveWindow() != frame)
        return 0;
    if (now == CONTROLS_PAGE && controls_message(m))
        return 1;
    if (now == SETTINGS_PAGE && settings_message(m))
        return 1;
    if (m->message == WM_KEYDOWN && m->wParam == VK_TAB && GetKeyState(VK_CONTROL) < 0) {
        workshop_page((now + (GetKeyState(VK_SHIFT) < 0 ? PAGES - 1 : 1)) % PAGES);
        return 1;
    }
    return (now == BOARDS && board_message(m)) || IsDialogMessageW(frame, m);
}

/* Buttons as in other programs of today: shell32 has the note for Windows that asks for them */
static void modern_look(void)
{
    static wchar_t shell[MAX_PATH];
    ACTCTXW a = {.cbSize = sizeof a, .dwFlags = ACTCTX_FLAG_RESOURCE_NAME_VALID};
    BOOL(WINAPI *init)(const INITCOMMONCONTROLSEX *);
    const INITCOMMONCONTROLSEX kinds = {sizeof kinds, ICC_TAB_CLASSES | ICC_BAR_CLASSES | ICC_LISTVIEW_CLASSES | ICC_STANDARD_CLASSES};
    ULONG_PTR cookie;
    UINT n = GetSystemDirectoryW(shell, MAX_PATH - 20);
    if (n && n <= MAX_PATH - 20) {
        wcscat(shell, L"\\shell32.dll");
        a.lpSource = shell;
        a.lpResourceName = MAKEINTRESOURCEW(124);
        HANDLE h = CreateActCtxW(&a);
        if (h != INVALID_HANDLE_VALUE)
            ActivateActCtx(h, &cookie);
    }
    HMODULE common = LoadLibraryW(L"comctl32.dll"); /* after that, so that it is the newer one */
    if (common && (init = (void *)GetProcAddress(common, "InitCommonControlsEx")))
        init(&kinds);
}

HWND workshop_open(const wchar_t *file)
{
    NONCLIENTMETRICSW metrics = {.cbSize = sizeof metrics};
    WNDCLASSW c = {.lpfnWndProc = proc, .lpszClassName = L"cb2_workshop"};
    CoInitializeEx(NULL, COINIT_APARTMENTTHREADED); /* for the file dialogs */
    SetProcessDPIAware();
    modern_look();
    HDC dc = GetDC(NULL);
    dpi = GetDeviceCaps(dc, LOGPIXELSX);
    ReleaseDC(NULL, dc);
    SystemParametersInfoW(SPI_GETNONCLIENTMETRICS, sizeof metrics, &metrics, 0);
    font = CreateFontIndirectW(&metrics.lfMessageFont);
    c.hInstance = GetModuleHandleW(NULL);
    c.hCursor = LoadCursorW(NULL, IDC_ARROW);
    c.hIcon = LoadIconW(c.hInstance, MAKEINTRESOURCEW(1)); /* tools/resource.sh */
    c.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    RegisterClassW(&c);

    RECT r = {0, 0, px(1032), px(821)}, desk;
    AdjustWindowRect(&r, STYLE, TRUE);
    SystemParametersInfoW(SPI_GETWORKAREA, 0, &desk, 0);
    int w = r.right - r.left, h = r.bottom - r.top, desk_w = desk.right - desk.left, desk_h = desk.bottom - desk.top;
    w = w > desk_w ? desk_w : w;
    h = h > desk_h ? desk_h : h;
    menu = board_menu();
    frame = CreateWindowExW(0, L"cb2_workshop", L"", STYLE | WS_CLIPCHILDREN, desk.left + (desk_w - w) / 2,
                            desk.top + (desk_h - h) / 2, w, h, NULL, menu, c.hInstance, NULL);
    if (!frame)
        return NULL;
    tabs = CreateWindowExW(0, WC_TABCONTROLW, L"", WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_TABSTOP, 0, 0, 10, 10, frame,
                           (HMENU)(INT_PTR)TABS, c.hInstance, NULL);
    SendMessageW(tabs, WM_SETFONT, (WPARAM)font, 0);
    SendMessageW(tabs, TCM_SETPADDING, 0, MAKELPARAM(px(18), px(5)));
    SendMessageW(tabs, TCM_SETITEMSIZE, 0, MAKELPARAM(0, px(30))); /* else the lower ends of the letters are cut off */
    for (int i = 0; i < PAGES; i++) {
        TCITEMW t = {.mask = TCIF_TEXT, .pszText = (wchar_t *)names[i]};
        SendMessageW(tabs, TCM_INSERTITEMW, (WPARAM)i, (LPARAM)&t);
    }
    pages[BOARDS] = board_page(frame);
    pages[CLOTHES_PAGE] = clothes_page(frame);
    pages[SETTINGS_PAGE] = settings_page(frame);
    pages[CONTROLS_PAGE] = controls_page(frame);
    pages[GUIDE] = guide_page(frame);
    for (int i = 0; i < PAGES; i++)
        if (!pages[i])
            return NULL;
    layout();
    ShowWindow(frame, SW_SHOW);
    workshop_page(file ? BOARDS : SETTINGS_PAGE);
    if (file)
        board_open(file);
    return frame;
}

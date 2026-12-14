/* The page of the clothes: choose a rider, and make jackets and pants for that one. Every piece is a
 * file in the folder clothes next to the game (port/clothes.h), written at each change; the game has them in its menu after
 * the original ones. At the left the rider wears what is chosen, as the game paints it. */
#define UNICODE
#include <windows.h>
#include <windowsx.h>
#include <commdlg.h>
#include <shellapi.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "editor.h"
#include "look.h"
#include "logo_window.h"

enum { RIDER = 10, VIEW = 20, OF_KIND = 100, /* and for each kind from there on: */
       PIECE = 0, NEW_ONE, COPY_ONE, DELETE_ONE, NAME, WHICH_PATTERN, HOW_LARGE, COLOUR = 10, HAS = 20, LOGO = 30 };
enum { MOST = 300, PANEL = 418 };

static const wchar_t *const riders[OWN_RIDERS] = {L"Yaggi", L"Jin", L"Cindy", L"Irin", L"Boss", L"Gray", L"Snowman", L"Jicchi", L"Nick", L"Kelly"};
static const uint8_t in_order[OWN_RIDERS] = {R_YAGGI, R_JIN, R_CINDY, R_IRIN, R_JICCHI, R_NICK, R_KELLY, R_BOSS, R_GRAY, R_SNOW}; /* on the page */
static const wchar_t *const kinds[KINDS] = {L"Jacket", L"Pants"};
static const wchar_t *const patterns[PATTERNS] = {L"Plain", L"Stripes across", L"Stripes down", L"Diagonal stripes", L"Checks", L"Chessboard",
                                                  L"Zigzag", L"Dots", L"Stars", L"Snowflakes", L"Camouflage", L"Flames", L"One colour into another"};
static const wchar_t *const sizes[SIZES] = {L"Small", L"Normal", L"Large"};
static const wchar_t *const extras[KINDS][3] = {{L"Sleeves in one colour", L"Collar, cuffs and lower edge", L"Zip"},
                                                {L"Stripe at the side", L"Belt", L"Knees"}};
static const wchar_t *const places[KINDS][LOGOS] = {{L"Chest", L"Back", L"Sleeves", L"All over"}, {L"Legs", L"Seat", L"", L"All over"}};

typedef struct { wchar_t name[OWN_NAME]; } Piece;
static HWND win, view;
static HFONT font, bold, large;
static int dpi = 96, rider, left, right, top, panel_at[KINDS], panel_high, view_right;
static Piece *pieces[KINDS];             /* of this rider, by name */
static int count[KINDS];
static int chosen[OWN_RIDERS][KINDS];    /* first the originals, then the pieces */
static Clothes now[KINDS];               /* what is chosen, if it is a piece */
static int turn = 700, filling, disc;    /* turn: 4096 = once round; filling: the page itself changes its boxes */
static uint16_t points[WEAR_W * WEAR_H], colours[WEAR_COLOURS];

static int px(int n) { return MulDiv(n, dpi, 96); }
static const wchar_t *place_name(int kind, int place)
{
    return rider == R_SNOW && kind == PANTS && place < LOGO_SLEEVES ? places[JACKET][place] : places[kind][place];
}
static HWND item(int kind, int id) { return GetDlgItem(win, OF_KIND * (kind + 1) + id); }
static int first(int kind) { return clothes_originals(rider, kind); } /* of the pieces */
static int own(int kind) { return chosen[rider][kind] >= first(kind); }
static wchar_t *name_of(int kind) { return own(kind) ? pieces[kind][chosen[rider][kind] - first(kind)].name : NULL; }

static void path_of(wchar_t *path, int kind, const wchar_t *name)
{
    _snwprintf(path, MAX_PATH, CLOTHES_FOLDER L"\\%ls%ls", name, clothes_ext(kind));
    path[MAX_PATH - 1] = 0;
}

static void sorry(const wchar_t *text) { MessageBoxW(frame, text, L"Clothes", MB_OK | MB_ICONWARNING); }

/* ---- the files ---------------------------------------------------------------------- */
static int by_name(const void *a, const void *b) { return _wcsicmp(((const Piece *)a)->name, ((const Piece *)b)->name); }

static void find_pieces(int kind, const wchar_t *choose) /* NULL: what was chosen stays, if it is there */
{
    WIN32_FIND_DATAW d;
    wchar_t path[MAX_PATH], keep[OWN_NAME] = L"";
    Clothes c;
    if (choose || (count[kind] && own(kind) && chosen[rider][kind] - first(kind) < count[kind]))
        wcscpy(keep, choose ? choose : name_of(kind));
    if (!pieces[kind] && !(pieces[kind] = calloc(MOST, sizeof(Piece))))
        return;
    count[kind] = 0;
    path_of(path, kind, L"*");
    HANDLE h = FindFirstFileW(path, &d);
    if (h != INVALID_HANDLE_VALUE) {
        do {
            size_t n = wcslen(d.cFileName) - wcslen(clothes_ext(kind));
            if (n >= OWN_NAME || (d.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
                continue;
            d.cFileName[n] = 0;
            path_of(path, kind, d.cFileName);
            if (clothes_read(&c, path, kind) && c.rider == rider)
                wcscpy(pieces[kind][count[kind]++].name, d.cFileName);
        } while (count[kind] < MOST && FindNextFileW(h, &d));
        FindClose(h);
    }
    qsort(pieces[kind], (size_t)count[kind], sizeof(Piece), by_name);
    if (keep[0] || own(kind)) {
        chosen[rider][kind] = 0;
        for (int i = 0; i < count[kind]; i++)
            if (!_wcsicmp(pieces[kind][i].name, keep))
                chosen[rider][kind] = first(kind) + i;
    }
    if (own(kind)) {
        path_of(path, kind, name_of(kind));
        clothes_read(&now[kind], path, kind);
    }
}

static void show(void);

static void save(int kind)
{
    wchar_t path[MAX_PATH];
    path_of(path, kind, name_of(kind));
    if (!clothes_write(&now[kind], path))
        sorry(L"The file in the folder clothes could not be written.");
}

static int is_there(int kind, const wchar_t *name)
{
    wchar_t path[MAX_PATH];
    path_of(path, kind, name);
    return GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES;
}

static void new_piece(int kind, const Clothes *c)
{
    wchar_t name[OWN_NAME], path[MAX_PATH];
    if (count[kind] >= MOST)
        return;
    for (int n = 1; n == 1 || is_there(kind, name); n++)
        _snwprintf(name, OWN_NAME, L"%ls %ls %d", riders[rider], kind == JACKET ? L"jacket" : L"pants", n);
    CreateDirectoryW(CLOTHES_FOLDER, NULL);
    path_of(path, kind, name);
    if (!clothes_write(c, path)) {
        sorry(L"The file in the folder clothes could not be written.");
        return;
    }
    find_pieces(kind, name);
}

static void delete_piece(int kind)
{
    wchar_t text[200], path[MAX_PATH + 2] = {0}, full[MAX_PATH + 2] = {0}; /* two zeros at the end */
    _snwprintf(text, 199, L"Delete \"%ls\"? The file goes to the recycle bin.", name_of(kind));
    text[199] = 0;
    if (MessageBoxW(frame, text, L"Clothes", MB_OKCANCEL | MB_ICONQUESTION) != IDOK)
        return;
    path_of(path, kind, name_of(kind));
    if (!GetFullPathNameW(path, MAX_PATH, full, NULL))
        return;
    SHFILEOPSTRUCTW s = {.hwnd = frame, .wFunc = FO_DELETE, .pFrom = full, .fFlags = FOF_ALLOWUNDO | FOF_NOCONFIRMATION | FOF_SILENT | FOF_NOERRORUI};
    if (SHFileOperationW(&s))
        sorry(L"The file could not be deleted.");
    chosen[rider][kind] = 0;
    find_pieces(kind, L"");
}

/* ---- the player's own pictures ------------------------------------------------------------ */
static int logo_kind;
static void logo_changed(void)
{
    save(logo_kind);
    show();
}

static void logo(int kind, int place)
{
    wchar_t title[60];
    _snwprintf(title, 60, L"Your picture: %ls", place_name(kind, place));
    if (place != LOGO_ALL) { /* look at that place */
        static const int look[KINDS][LOGO_ALL] = {{3584, 1536, 700}, {500, 1536, 0}};
        turn = rider == R_SNOW ? place * 2048 : look[kind][place];
        InvalidateRect(view, NULL, FALSE);
    }
    logo_kind = kind;
    logo_open(&now[kind], place, title, font, logo_changed);
}

enum { PER = 4 };
static uint8_t fine[CLOTHES_W * PER * WEAR_H * PER * 4];

/* ---- showing it ----------------------------------------------------------------------- */
static void dress(void)
{
    int worn[KINDS];
    for (int k = 0; k < KINDS; k++)
        worn[k] = own(k) ? 0 : chosen[rider][k];
    disc = rider_clothes(rider, worn[JACKET], worn[PANTS], points, colours);
    if (disc) {
        const Clothes *j = own(JACKET) ? &now[JACKET] : NULL, *t = own(PANTS) ? &now[PANTS] : NULL;
        clothes_dress(rider, worn[JACKET], j, t, points, colours);
        clothes_sharp(rider, worn[JACKET], j, t, 0, PER, fine);
    }
    InvalidateRect(view, NULL, FALSE);
}

static void show(void)
{
    filling = 1;
    for (int i = 0; i < OWN_RIDERS; i++)
        Button_SetCheck(GetDlgItem(win, RIDER + i), i == rider ? BST_CHECKED : BST_UNCHECKED);
    for (int k = 0; k < KINDS; k++) {
        HWND list = item(k, PIECE);
        int is_own = own(k);
        const Clothes *c = &now[k];
        SendMessageW(list, CB_RESETCONTENT, 0, 0);
        for (int i = 0; i < first(k); i++) {
            wchar_t s[40];
            _snwprintf(s, 40, first(k) > 1 ? L"The game's own, number %d" : L"The game's own", i + 1);
            SendMessageW(list, CB_ADDSTRING, 0, (LPARAM)s);
        }
        for (int i = 0; i < count[k]; i++)
            SendMessageW(list, CB_ADDSTRING, 0, (LPARAM)pieces[k][i].name);
        SendMessageW(list, CB_SETCURSEL, (WPARAM)chosen[rider][k], 0);
        SetWindowTextW(item(k, NAME), is_own ? name_of(k) : L"");
        for (int id = COPY_ONE; id < LOGO + LOGOS; id++)
            if (item(k, id))
                ShowWindow(item(k, id), is_own ? SW_SHOWNA : SW_HIDE);
        if (is_own) {
            SendMessageW(item(k, WHICH_PATTERN), CB_SETCURSEL, (WPARAM)c->pattern, 0);
            SendMessageW(item(k, HOW_LARGE), CB_SETCURSEL, (WPARAM)c->size, 0);
            EnableWindow(item(k, HOW_LARGE), c->pattern != PLAIN);
            for (int i = 0; i < LOGOS; i++) {
                wchar_t s[30];
                _snwprintf(s, 30, c->logo[i].picture ? L"\x2713 %ls" : L"%ls", place_name(k, i));
                SetWindowTextW(item(k, LOGO + i), s);
                ShowWindow(item(k, LOGO + i), clothes_has_logo(rider, k, i) ? SW_SHOWNA : SW_HIDE);
            }
            for (int i = 0; i < 3; i++) {
                int can = clothes_has_part(rider, k, 3 + i);
                ShowWindow(item(k, COLOUR + i), i < pattern_colours[c->pattern] ? SW_SHOWNA : SW_HIDE);
                Button_SetCheck(item(k, HAS + i), c->has >> i & 1 ? BST_CHECKED : BST_UNCHECKED);
                EnableWindow(item(k, HAS + i), can);
                ShowWindow(item(k, COLOUR + 3 + i), can && c->has >> i & 1 ? SW_SHOWNA : SW_HIDE);
            }
        }
        for (int i = 0; i < OWN_COLOURS; i++)
            InvalidateRect(item(k, COLOUR + i), NULL, FALSE);
    }
    filling = 0;
    dress();
    InvalidateRect(win, NULL, TRUE);
}

void clothes_page_show(void) /* the files may be others now */
{
    logo_close();
    for (int k = 0; k < KINDS; k++)
        find_pieces(k, NULL);
    show();
}

static void choose_rider(int n)
{
    logo_close();
    rider = n;
    count[JACKET] = count[PANTS] = 0; /* another one's */
    for (int k = 0; k < KINDS; k++) {
        int was = chosen[rider][k];
        find_pieces(k, NULL);
        chosen[rider][k] = was < first(k) + count[k] ? was : 0;
        if (own(k)) {
            wchar_t path[MAX_PATH];
            path_of(path, k, name_of(k));
            clothes_read(&now[k], path, k);
        }
    }
    show();
}

static void rename_piece(int kind)
{
    wchar_t name[OWN_NAME], from[MAX_PATH], to[MAX_PATH], *end;
    if (!own(kind) || filling)
        return;
    GetWindowTextW(item(kind, NAME), name, OWN_NAME);
    for (wchar_t *p = name; *p; p++)
        if (*p < 32 || wcschr(L"\\/:*?\"<>|", *p))
            *p = L'-';
    for (end = name + wcslen(name); end > name && (end[-1] == L' ' || end[-1] == L'.');)
        *--end = 0;
    wchar_t *start = name + wcsspn(name, L" ");
    if (!*start || !wcscmp(start, name_of(kind))) {
        SetWindowTextW(item(kind, NAME), name_of(kind));
        return;
    }
    path_of(from, kind, name_of(kind));
    path_of(to, kind, start);
    if ((_wcsicmp(start, name_of(kind)) && is_there(kind, start)) || !MoveFileW(from, to)) {
        SetWindowTextW(item(kind, NAME), name_of(kind)); /* first, as the box of the message takes the focus */
        sorry(L"There is a file with this name already, or the name cannot be used.");
        return;
    }
    find_pieces(kind, start);
    show();
}

static void choose_colour(int kind, int n)
{
    static COLORREF kept[16];
    int old = now[kind].colour[n];
    CHOOSECOLORW c = {.lStructSize = sizeof c, .hwndOwner = frame, .lpCustColors = kept, .Flags = CC_FULLOPEN | CC_RGBINIT};
    c.rgbResult = RGB(old >> 16 & 255, old >> 8 & 255, old & 255);
    if (!ChooseColorW(&c))
        return;
    now[kind].colour[n] = GetRValue(c.rgbResult) << 16 | GetGValue(c.rgbResult) << 8 | GetBValue(c.rgbResult);
    save(kind);
    show();
}

/* ---- the windows --------------------------------------------------------------------------- */
static void draw_colour(const DRAWITEMSTRUCT *d, int kind, int n)
{
    Canvas c;
    int rgb = now[kind].colour[n];
    RECT r = {0, 0, d->rcItem.right, d->rcItem.bottom};
    if (!canvas_begin(&c, d->hDC, d->rcItem))
        return;
    FillRect(c.dc, &r, GetSysColorBrush(COLOR_WINDOW));
    if ((d->itemState & ODS_FOCUS) && !(d->itemState & ODS_NOFOCUSRECT))
        box(&c, 0, 0, c.w, c.h, px(6), GetSysColor(COLOR_WINDOWTEXT));
    box(&c, px(2), px(2), c.w - px(2), c.h - px(2), px(5), quiet());
    box(&c, px(2) + 1, px(2) + 1, c.w - px(2) - 1, c.h - px(2) - 1, px(5) - 1, RGB(rgb >> 16 & 255, rgb >> 8 & 255, rgb & 255));
    canvas_end(&c);
}

static void paint_view(HDC to)
{
    Canvas c;
    RECT r;
    COLORREF b = mix(COLOR_HIGHLIGHT, COLOR_WINDOW, 10);
    GetClientRect(view, &r);
    if (r.right < 8 || r.bottom < 8 || !canvas_begin(&c, to, r))
        return;
    FillRect(c.dc, &r, GetSysColorBrush(COLOR_WINDOW));
    GdiFlush();
    if (!disc || !rider_dressed(c.p, c.w, c.h, rider, points, colours, fine, PER, turn,
                                (uint32_t)(GetRValue(b) << 16 | GetGValue(b) << 8 | GetBValue(b)))) {
        r.top = r.bottom / 2 - px(30);
        words(&c, L"The rider is shown here when the game's disc is there.\nChoose it in Settings, Game discs.", r, font, quiet(), DT_CENTER);
    }
    canvas_end(&c);
}

static LRESULT CALLBACK view_proc(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    static int from_x, from_turn;
    switch (m) {
    case WM_PAINT: {
        PAINTSTRUCT p;
        paint_view(BeginPaint(w, &p));
        EndPaint(w, &p);
        return 0;
    }
    case WM_PRINTCLIENT:
        paint_view((HDC)wp);
        return 0;
    case WM_ERASEBKGND:
        return 1;
    case WM_LBUTTONDOWN:
        SetCapture(w);
        from_x = GET_X_LPARAM(lp);
        from_turn = turn;
        return 0;
    case WM_MOUSEMOVE:
        if (GetCapture() == w) {
            turn = from_turn - (GET_X_LPARAM(lp) - from_x) * 4096 / px(500);
            InvalidateRect(w, NULL, FALSE);
        }
        return 0;
    case WM_LBUTTONUP:
        ReleaseCapture();
        return 0;
    }
    return DefWindowProcW(w, m, wp, lp);
}

static WNDPROC edit_proc;
static LRESULT CALLBACK name_proc(HWND w, UINT m, WPARAM wp, LPARAM lp) /* Enter is for the name */
{
    if (m == WM_GETDLGCODE && lp && ((const MSG *)lp)->message == WM_KEYDOWN && wp == VK_RETURN)
        return DLGC_WANTMESSAGE;
    if (m == WM_CHAR && wp == VK_RETURN)
        return 0;
    if (m == WM_KEYDOWN && wp == VK_RETURN) {
        rename_piece(GetDlgCtrlID(w) / OF_KIND - 1);
        return 0;
    }
    return CallWindowProcW(edit_proc, w, m, wp, lp);
}

static void label(Canvas *c, const wchar_t *s, int x, int y, int high)
{
    RECT r = {x, y, x + px(90), y + high};
    words(c, s, r, font, quiet(), DT_SINGLELINE | DT_VCENTER);
}

static int line_at(int kind, int n) /* of a panel: five lines, then three that are closer together */
{
    int room = panel_high - px(40) - px(6), line = room * 33 / (5 * 33 + 3 * 28); /* less in a low window */
    line = line > px(33) ? px(33) : line;
    return panel_at[kind] + px(38) + (n < 5 ? n * line : 5 * line + (n - 5) * line * 28 / 33);
}

static void paint(HDC to)
{
    Canvas c;
    RECT all, r;
    GetClientRect(win, &all);
    if (!canvas_begin(&c, to, all))
        return;
    FillRect(c.dc, &all, GetSysColorBrush(COLOR_BTNFACE));
    r = (RECT){left, px(14), right, px(44)};
    words(&c, L"Clothes", r, large, GetSysColor(COLOR_WINDOWTEXT), DT_SINGLELINE);
    r = (RECT){left, px(44), right, px(64)};
    words(&c, L"Make jackets and pants for a rider. You find them in the game when you choose the rider's clothes, after the original ones", r,
          font, quiet(), DT_SINGLELINE | DT_END_ELLIPSIS);
    for (int k = 0; k < KINDS; k++) {
        int x = right - px(PANEL), y = panel_at[k];
        box(&c, x, y, right, y + panel_high, px(8), line_colour());
        box(&c, x + 1, y + 1, right - 1, y + panel_high - 1, px(8) - 1, GetSysColor(COLOR_WINDOW));
        x += px(16);
        r = (RECT){x, y + px(8), right, y + px(34)};
        words(&c, kinds[k], r, bold, GetSysColor(COLOR_WINDOWTEXT), DT_SINGLELINE | DT_VCENTER);
        if (!own(k)) {
            r = (RECT){x, line_at(k, 1) + px(4), right - px(16), y + panel_high};
            words(&c, k == JACKET ? L"This one is from the game and cannot be changed. Press New for a white jacket of your own."
                                  : L"These are from the game and cannot be changed. Press New for white pants of your own.", r, font, quiet(), DT_WORDBREAK);
            continue;
        }
        label(&c, L"Name", x, line_at(k, 1), px(26));
        label(&c, L"Pattern", x, line_at(k, 2), px(26));
        label(&c, L"Colours", x, line_at(k, 3), px(28));
        label(&c, L"Pictures", x, line_at(k, 4), px(26));
    }
    r = (RECT){left, all.bottom - px(34), right, all.bottom - px(10)};
    words(&c, L"Drag the rider to turn around. Everything is saved at once, in the folder clothes", r, font, quiet(), DT_SINGLELINE | DT_VCENTER);
    canvas_end(&c);
}

static void layout(void)
{
    RECT r;
    GetClientRect(win, &r);
    left = px(24);
    right = r.right - px(24);
    top = px(78);
    if (right > left + px(1200))
        right = left + px(1200);
    view_right = right - px(PANEL) - px(16);
    int in_row = OWN_RIDERS / 2, wide = (view_right - left - (in_row - 1) * px(6)) / in_row, bottom = r.bottom - px(40);
    for (int i = 0; i < OWN_RIDERS; i++)
        MoveWindow(GetDlgItem(win, RIDER + in_order[i]), left + i % in_row * (wide + px(6)), top + i / in_row * px(36), wide, px(30), TRUE);
    MoveWindow(view, left, top + px(74), view_right - left, bottom - top - px(74), TRUE);
    panel_high = (bottom - top - px(12)) / KINDS;
    for (int k = 0; k < KINDS; k++) {
        panel_at[k] = top + k * (panel_high + px(12));
        int x = right - px(PANEL) + px(16), end = right - px(16), in = x + px(76), y = line_at(k, 0);
        MoveWindow(item(k, PIECE), x, y, end - x - 3 * px(62), px(300), TRUE);
        for (int i = 0; i < 3; i++)
            MoveWindow(item(k, NEW_ONE + i), end - (3 - i) * px(62) + px(4), y - 1, px(58), px(26), TRUE);
        MoveWindow(item(k, NAME), in, line_at(k, 1) + px(1), end - in, px(24), TRUE);
        MoveWindow(item(k, WHICH_PATTERN), in, line_at(k, 2), end - in - px(100), px(400), TRUE);
        MoveWindow(item(k, HOW_LARGE), end - px(94), line_at(k, 2), px(94), px(200), TRUE);
        for (int i = 0; i < 3; i++) {
            int low = line_at(k, 5 + i);
            MoveWindow(item(k, COLOUR + i), in + i * px(66), line_at(k, 3), px(60), px(28), TRUE);
            MoveWindow(item(k, HAS + i), x, low, px(220), px(26), TRUE);
            MoveWindow(item(k, COLOUR + 3 + i), x + px(230), low, px(60), px(26), TRUE);
        }
    }
    for (int k = 0; k < KINDS; k++)
        for (int i = 0, n = 0; i < LOGOS; i++) {
            int in = right - px(PANEL) + px(16) + px(76), step = (right - px(16) - in + px(6)) / LOGOS;
            if (!clothes_has_logo(R_YAGGI, k, i))
                continue;
            MoveWindow(item(k, LOGO + i), in + n++ * step, line_at(k, 4), step - px(6), px(26), TRUE);
        }
    InvalidateRect(win, NULL, FALSE);
}

static HWND make(const wchar_t *kind, int id, const wchar_t *text, DWORD style)
{
    HWND w = CreateWindowExW(wcscmp(kind, L"EDIT") ? 0 : WS_EX_CLIENTEDGE, kind, text, WS_CHILD | WS_VISIBLE | WS_TABSTOP | style, 0, 0, 10, 10, win,
                             (HMENU)(INT_PTR)id, GetModuleHandleW(NULL), NULL);
    SendMessageW(w, WM_SETFONT, (WPARAM)font, 0);
    return w;
}

static void create(void)
{
    WNDCLASSW c = {.lpfnWndProc = view_proc, .lpszClassName = L"cb2_dressed", .hInstance = GetModuleHandleW(NULL)};
    c.hCursor = LoadCursorW(NULL, IDC_SIZEWE);
    RegisterClassW(&c);
    for (int i = 0; i < OWN_RIDERS; i++)
        make(L"BUTTON", RIDER + in_order[i], riders[in_order[i]], BS_AUTORADIOBUTTON | BS_PUSHLIKE | (i ? 0 : WS_GROUP));
    view = CreateWindowExW(0, c.lpszClassName, L"", WS_CHILD | WS_VISIBLE, 0, 0, 10, 10, win, (HMENU)VIEW, c.hInstance, NULL);
    for (int k = 0; k < KINDS; k++) {
        int at = OF_KIND * (k + 1);
        make(L"COMBOBOX", at + PIECE, kinds[k], CBS_DROPDOWNLIST | WS_VSCROLL | WS_GROUP);
        make(L"BUTTON", at + NEW_ONE, L"New", 0);
        make(L"BUTTON", at + COPY_ONE, L"Copy", 0);
        make(L"BUTTON", at + DELETE_ONE, L"Delete", 0);
        HWND w = make(L"EDIT", at + NAME, L"", ES_AUTOHSCROLL);
        SendMessageW(w, EM_LIMITTEXT, OWN_NAME - 1, 0);
        edit_proc = (WNDPROC)SetWindowLongPtrW(w, GWLP_WNDPROC, (LONG_PTR)name_proc);
        w = make(L"COMBOBOX", at + WHICH_PATTERN, L"Pattern", CBS_DROPDOWNLIST | WS_VSCROLL);
        for (int i = 0; i < PATTERNS; i++)
            SendMessageW(w, CB_ADDSTRING, 0, (LPARAM)patterns[i]);
        w = make(L"COMBOBOX", at + HOW_LARGE, L"Size of the pattern", CBS_DROPDOWNLIST);
        for (int i = 0; i < SIZES; i++)
            SendMessageW(w, CB_ADDSTRING, 0, (LPARAM)sizes[i]);
        for (int i = 0; i < 3; i++)
            make(L"BUTTON", at + COLOUR + i, L"Colour", BS_OWNERDRAW);
        for (int i = 0; i < LOGOS; i++)
            make(L"BUTTON", at + LOGO + i, places[k][i], 0);
        for (int i = 0; i < 3; i++) {
            make(L"BUTTON", at + HAS + i, extras[k][i], BS_AUTOCHECKBOX);
            make(L"BUTTON", at + COLOUR + 3 + i, extras[k][i], BS_OWNERDRAW);
        }
    }
}

static void command(int id, int what)
{
    int kind = id / OF_KIND - 1, n = id % OF_KIND;
    if (kind < 0 && id >= RIDER && id < RIDER + OWN_RIDERS && what == BN_CLICKED && id - RIDER != rider)
        choose_rider(id - RIDER);
    if (kind < 0 || kind >= KINDS || filling)
        return;
    if (what == BN_CLICKED || what == CBN_SELCHANGE)
        logo_close();
    Clothes *c = &now[kind];
    if (what == EN_KILLFOCUS && n == NAME) {
        rename_piece(kind);
    } else if (what == CBN_SELCHANGE) {
        int to = (int)SendMessageW(item(kind, n), CB_GETCURSEL, 0, 0);
        if (n == PIECE && to >= 0 && to < first(kind) + count[kind]) {
            chosen[rider][kind] = to;
            find_pieces(kind, NULL);
        } else if (own(kind) && n == WHICH_PATTERN && to >= 0) {
            c->pattern = to;
            save(kind);
        } else if (own(kind) && n == HOW_LARGE && to >= 0) {
            c->size = to;
            save(kind);
        }
        show();
    } else if (what == BN_CLICKED && n == NEW_ONE) {
        Clothes white;
        clothes_new(&white, kind, rider);
        new_piece(kind, &white);
        show();
    } else if (what != BN_CLICKED || !own(kind)) {
        return;
    } else if (n == COPY_ONE) {
        Clothes same = *c;
        new_piece(kind, &same);
        show();
    } else if (n == DELETE_ONE) {
        delete_piece(kind);
        show();
    } else if (n >= COLOUR && n < COLOUR + OWN_COLOURS) {
        choose_colour(kind, n - COLOUR);
    } else if (n >= LOGO && n < LOGO + LOGOS) {
        logo(kind, n - LOGO);
    } else if (n >= HAS && n < HAS + 3) {
        c->has ^= 1 << (n - HAS);
        save(kind);
        show();
    }
}

static LRESULT CALLBACK proc(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    switch (m) {
    case WM_CREATE:
        win = w;
        create();
        return 0;
    case WM_SIZE:
        layout();
        return 0;
    case WM_ERASEBKGND:
        return 1;
    case WM_PAINT: {
        PAINTSTRUCT p;
        paint(BeginPaint(w, &p));
        EndPaint(w, &p);
        return 0;
    }
    case WM_PRINTCLIENT:
        paint((HDC)wp);
        return 0;
    case WM_CTLCOLORSTATIC: /* the check boxes */
        return (LRESULT)GetSysColorBrush(COLOR_WINDOW);
    case WM_CTLCOLORBTN:
        return (LRESULT)GetSysColorBrush(GetDlgCtrlID((HWND)lp) < OF_KIND ? COLOR_BTNFACE : COLOR_WINDOW);
    case WM_DRAWITEM: {
        const DRAWITEMSTRUCT *d = (const DRAWITEMSTRUCT *)lp;
        draw_colour(d, (int)d->CtlID / OF_KIND - 1, (int)d->CtlID % OF_KIND - COLOUR);
        return TRUE;
    }
    case WM_COMMAND:
        command(LOWORD(wp), HIWORD(wp));
        return 0;
    }
    return DefWindowProcW(w, m, wp, lp);
}

HWND clothes_page(HWND parent)
{
    NONCLIENTMETRICSW metrics = {.cbSize = sizeof metrics};
    WNDCLASSW c = {.lpfnWndProc = proc, .lpszClassName = L"cb2_clothes"};
    HDC dc = GetDC(NULL);
    dpi = GetDeviceCaps(dc, LOGPIXELSX);
    ReleaseDC(NULL, dc);
    SystemParametersInfoW(SPI_GETNONCLIENTMETRICS, sizeof metrics, &metrics, 0);
    font = CreateFontIndirectW(&metrics.lfMessageFont);
    metrics.lfMessageFont.lfWeight = FW_SEMIBOLD;
    bold = CreateFontIndirectW(&metrics.lfMessageFont);
    metrics.lfMessageFont.lfHeight = metrics.lfMessageFont.lfHeight * 5 / 3;
    large = CreateFontIndirectW(&metrics.lfMessageFont);
    c.hInstance = GetModuleHandleW(NULL);
    c.hCursor = LoadCursorW(NULL, IDC_ARROW);
    RegisterClassW(&c);
    return CreateWindowExW(WS_EX_CONTROLPARENT, L"cb2_clothes", L"", WS_CHILD | WS_CLIPCHILDREN, 0, 0, 10, 10, parent, NULL, c.hInstance, NULL);
}

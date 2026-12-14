/* The page of the boards: the board editor */
#define UNICODE /* the macros of windowsx.h and the IDC_ names */
#include <windows.h>
#include <windowsx.h>
#include <commdlg.h>
#include <shellapi.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "editor.h"

enum { PEN = 100, LINE, BOX, FULL_BOX, RING, DISC, FILL, TOOLS_END,
       STYLE = 120, TYPE, STYLE_LABEL, TYPE_LABEL, IMPORT, DESIGN, SAVE, PEN_SIZE, SIZE_LABEL, MORE,
       CANVAS = 140, COLOURS, TURNING, STATUS,
       WHERE = 150, FIT_COVER, FIT_WHOLE, FIT_STRETCH, QUARTER, DITHER, PUT, DROP_IT,
       NEW = 200, OPEN, SAVE_AS, EXPORT, QUIT, UNDO, REDO, MIRROR_TOP, MIRROR_BOTTOM, UPRIGHT_TOP, UPRIGHT_BOTTOM,
       TO_BOTTOM, TO_TOP, SWAP, GRID, TURN, FOLDER, CARD_FIRST = 300 };

enum { ALWAYS, DRAWING, PLACING };
#define TOOL_STYLE (BS_AUTORADIOBUTTON | BS_PUSHLIKE)
static const struct { int id; const wchar_t *kind, *text; DWORD style; int when, x, y, w, h; } items[] = {
    {STYLE_LABEL, L"STATIC", L"Style", SS_LEFT, ALWAYS, 112, 14, 36, 18},
    {STYLE, L"COMBOBOX", L"", CBS_DROPDOWNLIST | WS_TABSTOP, ALWAYS, 150, 10, 110, 200},
    {TYPE_LABEL, L"STATIC", L"Type", SS_LEFT, ALWAYS, 274, 14, 34, 18},
    {TYPE, L"COMBOBOX", L"", CBS_DROPDOWNLIST | WS_TABSTOP, ALWAYS, 308, 10, 82, 200},
    {IMPORT, L"BUTTON", L"&Import picture...", WS_TABSTOP, ALWAYS, 410, 9, 130, 26},
    {DESIGN, L"BUTTON", L"Start from a &design...", WS_TABSTOP, ALWAYS, 546, 9, 150, 26},
    {SAVE, L"BUTTON", L"&Save for the game", WS_TABSTOP, ALWAYS, 702, 9, 140, 26},
    {PEN, L"BUTTON", L"Pen", TOOL_STYLE | WS_GROUP | WS_TABSTOP, DRAWING, 8, 44, 96, 28},
    {LINE, L"BUTTON", L"Line", TOOL_STYLE, DRAWING, 8, 74, 96, 28},
    {BOX, L"BUTTON", L"Box", TOOL_STYLE, DRAWING, 8, 104, 96, 28},
    {FULL_BOX, L"BUTTON", L"Filled box", TOOL_STYLE, DRAWING, 8, 134, 96, 28},
    {RING, L"BUTTON", L"Ellipse", TOOL_STYLE, DRAWING, 8, 164, 96, 28},
    {DISC, L"BUTTON", L"Filled ellipse", TOOL_STYLE, DRAWING, 8, 194, 96, 28},
    {FILL, L"BUTTON", L"Fill", TOOL_STYLE, DRAWING, 8, 224, 96, 28},
    {SIZE_LABEL, L"STATIC", L"Pen size", SS_LEFT | WS_GROUP, DRAWING, 8, 264, 96, 18},
    {PEN_SIZE, L"COMBOBOX", L"", CBS_DROPDOWNLIST | WS_TABSTOP, DRAWING, 8, 284, 96, 200},
    /* below the board: y from the panel's top */
    {MORE, L"BUTTON", L"&More colours...", WS_TABSTOP, DRAWING, 112, 144, 120, 26},
    {WHERE, L"COMBOBOX", L"", CBS_DROPDOWNLIST | WS_TABSTOP, PLACING, 112, 8, 250, 200},
    {FIT_COVER, L"BUTTON", L"Cover the board", WS_TABSTOP, PLACING, 112, 42, 122, 26},
    {FIT_WHOLE, L"BUTTON", L"Whole picture", WS_TABSTOP, PLACING, 240, 42, 122, 26},
    {FIT_STRETCH, L"BUTTON", L"Stretch", WS_TABSTOP, PLACING, 112, 74, 122, 26},
    {QUARTER, L"BUTTON", L"Quarter &turn", WS_TABSTOP, PLACING, 240, 74, 122, 26},
    {DITHER, L"BUTTON", L"Mi&x dots of the colours (for photos)", BS_AUTOCHECKBOX | WS_TABSTOP, PLACING, 112, 106, 250, 22},
    {PUT, L"BUTTON", L"&Put it on the board", BS_DEFPUSHBUTTON | WS_TABSTOP, PLACING, 112, 138, 150, 28},
    {DROP_IT, L"BUTTON", L"Cancel", WS_TABSTOP, PLACING, 270, 138, 92, 28},
};
enum { ITEMS = sizeof items / sizeof items[0], PANEL = 182, STATUS_H = 24, NOTE_H = 22, PALETTE_W = 480 };

static const int sizes[] = {1, 2, 3, 4, 6, 8};

static HMENU menu;
static HWND win, canvas, palette, view3d, status, note;
static HFONT font;
static int dpi = 96;

static Picture pic, shown; /* as it is, and with what is being drawn or placed */
enum { STEPS = 100 };
static Picture history[STEPS];
static int at, last; /* in history */
static int changed;  /* not saved */
static wchar_t path[MAX_PATH];

static int tool = PEN, size = 2, colour = 31; /* red */
static int drawing, side, from_x, from_y, now_x, now_y;
static int grid = 1, turning = 1, turn_held;
static double turn = 0.5, tilt = -0.12;

static Image image;
static Place place = {ON_BOTH, 0, 0, 0, 0, 1};
static int placing;

static int px(int n) { return MulDiv(n, dpi, 96); }
static HWND item(int id) { return GetDlgItem(win, id); }
static uint32_t rgb_of(int c) { return (uint32_t)(red(c) << 16 | green(c) << 8 | blue(c)); }

static void say(const wchar_t *text) { SetWindowTextW(status, text); }

static void hint(void)
{
    wchar_t s[200];
    if (placing) {
        say(L"Drag the picture to move it; the mouse wheel changes its size. Only what is inside the outline will be seen.");
        return;
    }
    int n = count_colours(&pic);
    _snwprintf(s, 200, L"Left button draws, right button takes a colour from the board.   %d colour%ls%ls", n, n == 1 ? L"" : L"s",
               n > 255 ? L"; the game can show 255, saving takes the nearest ones" : L"");
    s[199] = 0;
    say(s);
}

static void title(void)
{
    wchar_t s[MAX_PATH + 64], name[MAX_PATH] = L"New board";
    if (path[0]) {
        const wchar_t *file = wcsrchr(path, L'\\');
        wcscpy(name, file ? file + 1 : path);
        wchar_t *dot = wcsrchr(name, L'.');
        if (dot)
            *dot = 0;
    }
    _snwprintf(s, MAX_PATH + 64, L"%ls%ls", name, changed ? L" *" : L"");
    s[MAX_PATH + 63] = 0;
    workshop_title(s);
}

static void refresh(void) /* shown is made anew */
{
    shown = pic;
    if (placing)
        image_put(&shown, &image, &place);
    else if (drawing && tool == LINE)
        draw_line(&shown, side, from_x, from_y, now_x, now_y, size, colour);
    else if (drawing && (tool == BOX || tool == FULL_BOX))
        draw_box(&shown, side, from_x, from_y, now_x, now_y, size, colour, tool == FULL_BOX);
    else if (drawing && (tool == RING || tool == DISC))
        draw_ellipse(&shown, side, from_x, from_y, now_x, now_y, size, colour, tool == DISC);
    InvalidateRect(canvas, NULL, FALSE);
    InvalidateRect(view3d, NULL, FALSE);
}

static void all_new(void) /* after a change of everything */
{
    ComboBox_SetCurSel(item(STYLE), pic.style);
    ComboBox_SetCurSel(item(TYPE), pic.type);
    refresh();
    title();
    hint();
}

static void keep(void) /* a change is done: a step for undo */
{
    if (memcmp(&pic, &history[at], sizeof pic)) {
        if (at == STEPS - 1)
            memmove(&history[0], &history[1], sizeof history[0] * (STEPS - 1));
        else
            at++;
        last = at;
        history[at] = pic;
        changed = 1;
    }
    all_new();
}

static void step(int way)
{
    if (drawing || placing || at + way < 0 || at + way > last)
        return;
    at += way;
    pic = history[at];
    changed = 1;
    all_new();
}

static void start_with(const Picture *p) /* another board */
{
    pic = *p;
    history[0] = pic;
    at = last = 0;
    changed = 0;
    all_new();
}

/* ---- placing an image ---------------------------------------------------------- */
static void show_panel(int on)
{
    placing = on;
    for (int i = 0; i < ITEMS; i++)
        if (items[i].when != ALWAYS)
            ShowWindow(item(items[i].id), (items[i].when == PLACING) == on ? SW_SHOW : SW_HIDE);
    ShowWindow(palette, on ? SW_HIDE : SW_SHOW);
    for (int id = IMPORT; id <= SAVE; id++)
        EnableWindow(item(id), !on);
    all_new();
}

static void import(const wchar_t *file)
{
    if (!image_load(&image, file, 1024)) {
        MessageBoxW(frame, L"This picture cannot be read. PNG, JPG, BMP, GIF and other pictures that Windows knows can be used.",
                    L"Import picture", MB_OK | MB_ICONWARNING);
        return;
    }
    if (image.h > image.w && place.where != ACROSS)
        image_turn(&image); /* upright: along the board */
    place_fit(&place, &image, COVER);
    ComboBox_SetCurSel(item(WHERE), place.where);
    Button_SetCheck(item(DITHER), place.dither);
    show_panel(1);
    SetFocus(canvas);
}

static void finish_placing(int take)
{
    if (take)
        image_put(&pic, &image, &place);
    image_free(&image);
    show_panel(0);
    keep();
}

/* ---- files --------------------------------------------------------------------- */
static void boards_folder(wchar_t *out) /* its whole path; it is made if it is not there */
{
    CreateDirectoryW(BOARD_FOLDER, NULL);
    if (!GetFullPathNameW(BOARD_FOLDER, MAX_PATH, out, NULL))
        out[0] = 0;
}

static int ask_file(int to_save, wchar_t *file, const wchar_t *filter, const wchar_t *ext, const wchar_t *folder)
{
    OPENFILENAMEW o = {0};
    o.lStructSize = sizeof o;
    o.hwndOwner = frame;
    o.lpstrFilter = filter;
    o.lpstrFile = file;
    o.nMaxFile = MAX_PATH;
    o.lpstrInitialDir = folder;
    o.lpstrDefExt = ext;
    o.Flags = OFN_HIDEREADONLY | OFN_NOCHANGEDIR | OFN_EXPLORER | (to_save ? OFN_OVERWRITEPROMPT : OFN_FILEMUSTEXIST);
    return to_save ? GetSaveFileNameW(&o) : GetOpenFileNameW(&o);
}

/* ---- the name of a board, the only question when one is saved ---- */
enum { NAME = 400, NAME_MOST = 60 };
static wchar_t board_name[NAME_MOST + 1];

static void name_file(wchar_t *out, const wchar_t *name) /* where this board is or will be */
{
    wchar_t folder[MAX_PATH];
    boards_folder(folder);
    _snwprintf(out, MAX_PATH, L"%ls\\%ls" BOARD_EXT, folder, name);
    out[MAX_PATH - 1] = 0;
}

static int name_good(HWND w) /* else it says why */
{
    wchar_t s[NAME_MOST + 1], file[MAX_PATH], *p = s;
    GetDlgItemTextW(w, NAME, s, NAME_MOST + 1);
    p += wcsspn(p, L" ");
    for (size_t n = wcslen(p); n && (p[n - 1] == L' ' || p[n - 1] == L'.'); n--)
        p[n - 1] = 0;
    if (!p[0] || wcspbrk(p, L"\\/:*?\"<>|")) {
        MessageBoxW(w, p[0] ? L"A name cannot have any of these in it:  \\ / : * ? \" < > |" : L"Give the board a name first.",
                    L"Save", MB_OK | MB_ICONINFORMATION);
        return 0;
    }
    name_file(file, p);
    if (GetFileAttributesW(file) != INVALID_FILE_ATTRIBUTES &&
        MessageBoxW(w, L"You already have a board with this name. Replace it?", L"Save", MB_YESNO | MB_ICONWARNING | MB_DEFBUTTON2) != IDYES)
        return 0;
    wcscpy(board_name, p);
    return 1;
}

static INT_PTR CALLBACK name_proc(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    (void)lp;
    if (m == WM_INITDIALOG) {
        static const struct { const wchar_t *kind, *text; int id; DWORD style, edge; int x, y, w, h; } part[] = {
            {L"STATIC", L"&Name of the board:", -1, 0, 0, 14, 12, 320, 18},
            {L"EDIT", L"", NAME, WS_TABSTOP | ES_AUTOHSCROLL, WS_EX_CLIENTEDGE, 14, 34, 320, 24},
            {L"BUTTON", L"Save", IDOK, WS_TABSTOP | BS_DEFPUSHBUTTON, 0, 144, 74, 90, 28},
            {L"BUTTON", L"Cancel", IDCANCEL, WS_TABSTOP, 0, 244, 74, 90, 28}};
        RECT r = {0, 0, px(348), px(114)}, own;
        for (size_t i = 0; i < sizeof part / sizeof part[0]; i++)
            SendMessageW(CreateWindowExW(part[i].edge, part[i].kind, part[i].text, WS_CHILD | WS_VISIBLE | part[i].style, px(part[i].x),
                                         px(part[i].y), px(part[i].w), px(part[i].h), w, (HMENU)(INT_PTR)part[i].id, GetModuleHandleW(NULL), NULL),
                         WM_SETFONT, (WPARAM)font, 0);
        SetWindowTextW(w, L"Save");
        AdjustWindowRect(&r, (DWORD)GetWindowLongW(w, GWL_STYLE), FALSE);
        GetWindowRect(frame, &own);
        SetWindowPos(w, NULL, (own.left + own.right - r.right + r.left) / 2, (own.top + own.bottom - r.bottom + r.top) / 2,
                     r.right - r.left, r.bottom - r.top, SWP_NOZORDER);
        SendDlgItemMessageW(w, NAME, EM_LIMITTEXT, NAME_MOST, 0);
        SetDlgItemTextW(w, NAME, board_name);
        SendDlgItemMessageW(w, NAME, EM_SETSEL, 0, -1);
        SetFocus(GetDlgItem(w, NAME));
        return FALSE;
    }
    if (m == WM_COMMAND && (LOWORD(wp) == IDCANCEL || (LOWORD(wp) == IDOK && name_good(w)))) {
        EndDialog(w, LOWORD(wp) == IDOK);
        return TRUE;
    }
    return FALSE;
}

static int ask_name(void)
{
    static const struct { DLGTEMPLATE t; WORD none[3]; } box = {{WS_POPUP | WS_CAPTION | WS_SYSMENU, 0, 0, 0, 0, 0, 0}, {0, 0, 0}};
    wchar_t file[MAX_PATH];
    if (path[0]) { /* the one that it has */
        const wchar_t *name = wcsrchr(path, L'\\');
        _snwprintf(board_name, NAME_MOST, L"%ls", name ? name + 1 : path);
        wchar_t *dot = wcsrchr(board_name, L'.');
        if (dot)
            *dot = 0;
    }
    for (int n = 1; !path[0] && n < 1000; n++) { /* or one that is free */
        _snwprintf(board_name, NAME_MOST, n > 1 ? L"My board %d" : L"My board", n);
        name_file(file, board_name);
        if (GetFileAttributesW(file) == INVALID_FILE_ATTRIBUTES)
            break;
    }
    return DialogBoxIndirectParamW(GetModuleHandleW(NULL), &box.t, frame, name_proc, 0) == 1;
}

/* Always into the game's folder. It asks for a name if the board is not there yet, or for a copy */
static int save(int new_name)
{
    wchar_t file[MAX_PATH], folder[MAX_PATH];
    int colours = count_colours(&pic);
    size_t n;
    Picture left_over;
    Board b;
    boards_folder(folder);
    n = wcslen(folder);
    if (!path[0] || !GetFullPathNameW(path, MAX_PATH, file, NULL) || _wcsnicmp(file, folder, n) || file[n] != L'\\' ||
        wcschr(file + n + 1, L'\\'))
        new_name = 1;
    if (new_name) {
        if (!ask_name())
            return 0;
        name_file(file, board_name);
    }
    picture_to_board(&pic, &b);
    if (!board_write(&b, file)) {
        MessageBoxW(frame, L"The file cannot be written.", L"Save", MB_OK | MB_ICONERROR);
        return 0;
    }
    wcscpy(path, file);
    picture_from_board(&b, &left_over); /* the colours it has in the game */
    for (int i = 0; i < BOARD_POINTS; i++)
        if (outlines[pic.style][i])
            pic.p[i] = left_over.p[i];
    keep();
    changed = 0;
    title();
    say(colours > 255 ? L"Saved, with the 255 colours that suit it best. It is in the game's board menu, under CUSTOM of its style."
                      : L"Saved. It is in the game's board menu, under CUSTOM of its style.");
    return 1;
}

int board_may_go(void)
{
    if (placing)
        finish_placing(0);
    if (!changed)
        return 1;
    int r = MessageBoxW(frame, L"Save the changes to this board?", L"Board editor", MB_YESNOCANCEL | MB_ICONQUESTION);
    return r == IDNO || (r == IDYES && save(0));
}

/* One of the boards on a memory card; -1 = none was chosen */
static int choose_board(const Board *b, int n)
{
    static const wchar_t *const style[] = {L"free style", L"all-around", L"alpine"};
    HMENU m = CreatePopupMenu();
    POINT mouse;
    for (int i = 0; i < n; i++) {
        wchar_t s[64];
        _snwprintf(s, 64, L"Board %d: %ls, TYPE-%d", i + 1, style[b[i].style], b[i].type + 1);
        s[63] = 0;
        AppendMenuW(m, MF_STRING, (UINT_PTR)(CARD_FIRST + i), s);
    }
    GetCursorPos(&mouse);
    int id = TrackPopupMenu(m, TPM_RETURNCMD, mouse.x, mouse.y, 0, win, NULL);
    DestroyMenu(m);
    return id ? id - CARD_FIRST : -1;
}

static void open_file(const wchar_t *file)
{
    static Board b[7];
    Picture p;
    const wchar_t *dot = wcsrchr(file, L'.');
    int own = dot && !_wcsicmp(dot, BOARD_EXT), i = 0;
    int n = own ? board_read(&b[0], file) : card_boards(file, b, 7);
    if (n < 0) { /* not a memory card: a picture? */
        import(file);
        return;
    }
    if (n == 0) {
        MessageBoxW(frame, L"There is no good board in this file.", L"Open", MB_OK | MB_ICONWARNING);
        return;
    }
    if (n > 1 && (i = choose_board(b, n)) < 0)
        return;
    picture_from_board(&b[i], &p);
    path[0] = 0;
    if (own)
        wcscpy(path, file);
    start_with(&p);
}

/* ---- a design to start from ---------------------------------------------------- */
enum { DESIGN_COLUMNS = 8 };
static int design_w, design_h, design_chosen;

static LRESULT CALLBACK design_proc(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    if (m == WM_PAINT) {
        static uint32_t q[BOARD_POINTS];
        BITMAPINFO info = {{sizeof info.bmiHeader, BOARD_W, -BOARD_H, 1, 32, BI_RGB, 0, 0, 0, 0, 0}, {{0, 0, 0, 0}}};
        PAINTSTRUCT s;
        HDC dc = BeginPaint(w, &s);
        SetStretchBltMode(dc, COLORONCOLOR);
        for (int d = 0; d < DESIGNS; d++) {
            for (int i = 0; i < BOARD_POINTS; i++)
                q[i] = rgb_of(designs->p[d][i]);
            StretchDIBits(dc, d % DESIGN_COLUMNS * design_w + px(4), d / DESIGN_COLUMNS * design_h + px(4), design_w - px(8),
                          design_h - px(8), 0, 0, BOARD_W, BOARD_H, q, &info, DIB_RGB_COLORS, SRCCOPY);
        }
        EndPaint(w, &s);
        return 0;
    }
    if (m == WM_LBUTTONUP) {
        int x = GET_X_LPARAM(lp) / design_w, y = GET_Y_LPARAM(lp) / design_h;
        if (x < DESIGN_COLUMNS && y < DESIGNS / DESIGN_COLUMNS)
            design_chosen = y * DESIGN_COLUMNS + x;
        return 0;
    }
    if (m == WM_CLOSE || (m == WM_KEYDOWN && wp == VK_ESCAPE)) {
        design_chosen = -2;
        return 0;
    }
    return DefWindowProcW(w, m, wp, lp);
}

static void choose_design(void)
{
    if (!designs) {
        MessageBoxW(frame, L"The designs are on the game's disc, and its image was not found. Start the game once, so that it "
                         L"keeps in cb2.ini where the image is, then open this program again.",
                    L"Designs", MB_OK | MB_ICONINFORMATION);
        return;
    }
    RECT r, own;
    MSG m;
    DWORD style = WS_POPUP | WS_CAPTION | WS_SYSMENU;
    design_w = px(BOARD_W + 8);
    design_h = px(BOARD_H + 8);
    SetRect(&r, 0, 0, design_w * DESIGN_COLUMNS, design_h * (DESIGNS / DESIGN_COLUMNS));
    AdjustWindowRect(&r, style, FALSE);
    GetWindowRect(frame, &own);
    HWND w = CreateWindowExW(0, L"cb2_designs", L"Choose a design (its upper half is the top of the board)", style,
                             own.left + px(20), own.top + px(90), r.right - r.left, r.bottom - r.top, frame, NULL,
                             GetModuleHandleW(NULL), NULL);
    design_chosen = -1;
    EnableWindow(frame, FALSE);
    ShowWindow(w, SW_SHOW);
    while (w && design_chosen == -1 && GetMessageW(&m, NULL, 0, 0) > 0) {
        TranslateMessage(&m);
        DispatchMessageW(&m);
    }
    EnableWindow(frame, TRUE);
    DestroyWindow(w);
    SetForegroundWindow(frame);
    if (design_chosen >= 0) {
        memcpy(pic.p, designs->p[design_chosen], sizeof pic.p);
        keep();
    }
}

/* ---- painting a window through a picture in memory ------------------------------ */
typedef struct { HDC dc, to; HBITMAP map; HGDIOBJ before; uint32_t *q; int w, h; PAINTSTRUCT s; HWND win; } Sheet;

static int sheet_open(Sheet *s, HWND w)
{
    RECT r;
    void *q = NULL;
    GetClientRect(w, &r);
    s->win = w;
    s->w = r.right;
    s->h = r.bottom;
    s->to = BeginPaint(w, &s->s);
    BITMAPINFO info = {{sizeof info.bmiHeader, s->w, -s->h, 1, 32, BI_RGB, 0, 0, 0, 0, 0}, {{0, 0, 0, 0}}};
    s->dc = CreateCompatibleDC(s->to);
    s->map = s->w > 0 && s->h > 0 ? CreateDIBSection(s->dc, &info, DIB_RGB_COLORS, &q, NULL, 0) : NULL;
    s->q = q;
    if (!s->map) {
        DeleteDC(s->dc);
        EndPaint(w, &s->s);
        return 0;
    }
    s->before = SelectObject(s->dc, s->map);
    SelectObject(s->dc, font);
    SetBkMode(s->dc, TRANSPARENT);
    return 1;
}

static void sheet_close(Sheet *s)
{
    GdiFlush();
    BitBlt(s->to, 0, 0, s->w, s->h, s->dc, 0, 0, SRCCOPY);
    SelectObject(s->dc, s->before);
    DeleteObject(s->map);
    DeleteDC(s->dc);
    EndPaint(s->win, &s->s);
}

static uint32_t paper(void) /* the colour of the window */
{
    COLORREF c = GetSysColor(COLOR_BTNFACE);
    return (uint32_t)(GetRValue(c) << 16 | GetGValue(c) << 8 | GetBValue(c));
}

static void rect(Sheet *s, int x0, int y0, int x1, int y1, uint32_t c)
{
    for (int y = y0 < 0 ? 0 : y0; y < y1 && y < s->h; y++)
        for (int x = x0 < 0 ? 0 : x0; x < x1 && x < s->w; x++)
            s->q[y * s->w + x] = c;
}

/* part/4 of a, the rest of b */
static uint32_t mix(uint32_t a, uint32_t b, uint32_t part)
{
    uint32_t out = 0;
    for (int i = 0; i < 24; i += 8)
        out |= ((a >> i & 255) * part + (b >> i & 255) * (4 - part)) / 4 << i;
    return out;
}

/* ---- the board, large ---------------------------------------------------------- */
static int zoom = 1, left, top[2];

static void measure(int w, int h)
{
    int line = px(20);
    int high = (h - 2 * line - px(8)) / BOARD_H;
    zoom = (w - px(8)) / BOARD_W;
    zoom = high < zoom ? high : zoom;
    zoom = zoom < 2 ? 2 : zoom;
    left = (w - BOARD_W * zoom) / 2;
    top[0] = line;
    top[1] = top[0] + SIDE_H * zoom + px(4) + line;
}

static void paint_canvas(HWND w)
{
    static const wchar_t *const names[2] = {L"Top", L"Bottom"};
    uint32_t back = paper();
    Sheet s;
    if (!sheet_open(&s, w))
        return;
    measure(s.w, s.h);
    rect(&s, 0, 0, s.w, s.h, back);
    for (int i = 0; i < BOARD_POINTS; i++) {
        int x = left + i % BOARD_W * zoom, y = top[i / BOARD_W / SIDE_H] + i / BOARD_W % SIDE_H * zoom;
        uint32_t c = rgb_of(shown.p[i]);
        if (!outlines[shown.style][i]) { /* faint: not on the board */
            rect(&s, x, y, x + zoom, y + zoom, mix(mix(c, back, 1), 0x808080, 3));
        } else if (grid && zoom >= 5) {
            rect(&s, x, y, x + zoom, y + zoom, mix(c, 0x808080, 2));
            rect(&s, x, y, x + zoom - 1, y + zoom - 1, c);
        } else {
            rect(&s, x, y, x + zoom, y + zoom, c);
        }
    }
    GdiFlush();
    SetTextColor(s.dc, GetSysColor(COLOR_BTNTEXT));
    for (int i = 0; i < 2; i++) {
        RECT r = {left, top[i] - px(20), left + BOARD_W * zoom, top[i]};
        DrawTextW(s.dc, L"\x2190 Nose", -1, &r, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
        DrawTextW(s.dc, names[i], -1, &r, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        DrawTextW(s.dc, L"Tail \x2192", -1, &r, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
    }
    sheet_close(&s);
}

/* The point under the mouse; while drawing the side stays. Returns if it is on the sheet */
static int point(LPARAM lp, int *x, int *y)
{
    int mx = GET_X_LPARAM(lp), my = GET_Y_LPARAM(lp);
    if (!drawing)
        side = my >= top[1] - px(12);
    *x = (int)floor((double)(mx - left) / zoom);
    *y = (int)floor((double)(my - top[side]) / zoom);
    return *x >= 0 && *x < BOARD_W && *y >= 0 && *y < SIDE_H;
}

static void canvas_down(HWND w, LPARAM lp)
{
    SetFocus(w);
    if (placing) {
        from_x = GET_X_LPARAM(lp);
        from_y = GET_Y_LPARAM(lp);
    } else {
        int on = point(lp, &from_x, &from_y);
        now_x = from_x;
        now_y = from_y;
        if (tool == FILL) {
            if (on) {
                draw_fill(&pic, side, from_x, from_y, colour);
                keep();
            }
            return;
        }
        if (tool == PEN)
            draw_dot(&pic, side, from_x, from_y, size, colour);
    }
    drawing = 1;
    SetCapture(w);
    refresh();
}

static void canvas_move(WPARAM wp, LPARAM lp)
{
    int x, y;
    if (placing) {
        place.x += (double)(GET_X_LPARAM(lp) - from_x) / zoom;
        place.y += (double)(GET_Y_LPARAM(lp) - from_y) / zoom;
        from_x = GET_X_LPARAM(lp);
        from_y = GET_Y_LPARAM(lp);
        refresh();
        return;
    }
    point(lp, &x, &y);
    if (tool == PEN) {
        draw_line(&pic, side, now_x, now_y, x, y, size, colour);
    } else if (wp & MK_SHIFT) { /* as high as wide; a line level or upright */
        int dx = abs(x - from_x), dy = abs(y - from_y);
        if (tool == LINE && dx >= dy)
            y = from_y;
        else if (tool == LINE)
            x = from_x;
        else if (dx < dy)
            y = from_y + (y < from_y ? -dx : dx);
        else
            x = from_x + (x < from_x ? -dy : dy);
    }
    now_x = x;
    now_y = y;
    refresh();
}

static LRESULT CALLBACK canvas_proc(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    int x, y;
    switch (m) {
    case WM_PAINT:
        paint_canvas(w);
        return 0;
    case WM_ERASEBKGND:
        return 1;
    case WM_LBUTTONDOWN:
        canvas_down(w, lp);
        return 0;
    case WM_MOUSEMOVE:
        if (drawing)
            canvas_move(wp, lp);
        return 0;
    case WM_LBUTTONUP:
        if (drawing) {
            refresh();
            drawing = 0;
            ReleaseCapture();
            if (!placing) {
                pic = shown;
                keep();
            }
        }
        return 0;
    case WM_CAPTURECHANGED:
        if (drawing) { /* taken away in the middle */
            drawing = 0;
            if (!placing)
                pic = history[at];
            refresh();
        }
        return 0;
    case WM_RBUTTONDOWN:
        if (!placing && !drawing && point(lp, &x, &y)) {
            colour = pic.p[(side * SIDE_H + y) * BOARD_W + x];
            InvalidateRect(palette, NULL, FALSE);
        }
        return 0;
    case WM_MOUSEWHEEL:
        if (placing) {
            double k = pow(1.08, GET_WHEEL_DELTA_WPARAM(wp) / 120.0);
            if (fmin(place.w, place.h) * k >= 2 && fmax(place.w, place.h) * k <= 4000) {
                place.w *= k;
                place.h *= k;
                refresh();
            }
        }
        return 0;
    }
    return DefWindowProcW(w, m, wp, lp);
}

/* ---- the colours --------------------------------------------------------------- */
enum { HUES = 15, SHADES = 5 }; /* and a column of greys */

static int palette_colour(int x, int y)
{
    static const double strong[SHADES] = {0.35, 0.65, 1, 1, 1}, light[SHADES] = {1, 1, 1, 0.62, 0.3};
    double h = x * 6.0 / HUES;
    int part[3];
    if (x == HUES) {
        int grey = 255 - y * 255 / (SHADES - 1);
        return colour_of(grey, grey, grey);
    }
    for (int i = 0; i < 3; i++) {
        double d = fabs(fmod(h - i * 2 + 9, 6) - 3); /* how far from this part's hue */
        double full = d < 1 ? 1 : d < 2 ? 2 - d : 0;
        part[i] = (int)(light[y] * (1 - strong[y] * (1 - full)) * 255);
    }
    return colour_of(part[0], part[1], part[2]);
}

static LRESULT CALLBACK palette_proc(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    RECT r;
    GetClientRect(w, &r);
    int now = r.bottom, cell = (r.right - now - px(8)) / (HUES + 1), high = r.bottom / SHADES;
    if (m == WM_PAINT) {
        Sheet s;
        if (!sheet_open(&s, w))
            return 0;
        rect(&s, 0, 0, s.w, s.h, paper());
        rect(&s, 0, 0, now - px(4), s.h, 0x808080);
        rect(&s, 1, 1, now - px(4) - 1, s.h - 1, rgb_of(colour)); /* the one in use */
        for (int y = 0; y < SHADES; y++)
            for (int x = 0; x <= HUES; x++) {
                int c = palette_colour(x, y), x0 = now + px(8) + x * cell, y0 = y * high, edge = c == colour ? 3 : 1;
                rect(&s, x0, y0, x0 + cell - 1, y0 + high - 1, c == colour ? 0 : 0x808080);
                rect(&s, x0 + edge, y0 + edge, x0 + cell - 1 - edge, y0 + high - 1 - edge, rgb_of(c));
            }
        sheet_close(&s);
        return 0;
    }
    if (m == WM_LBUTTONDOWN && cell > 0 && high > 0) {
        int x = GET_X_LPARAM(lp) - now - px(8), y = GET_Y_LPARAM(lp) / high;
        if (x >= 0 && x / cell <= HUES && y < SHADES) {
            colour = palette_colour(x / cell, y);
            InvalidateRect(w, NULL, FALSE);
        }
        return 0;
    }
    return m == WM_ERASEBKGND ? 1 : DefWindowProcW(w, m, wp, lp);
}

static void more_colours(void)
{
    static COLORREF own[16];
    CHOOSECOLORW c = {0};
    c.lStructSize = sizeof c;
    c.hwndOwner = frame;
    c.rgbResult = RGB(red(colour), green(colour), blue(colour));
    c.lpCustColors = own;
    c.Flags = CC_FULLOPEN | CC_RGBINIT;
    if (ChooseColorW(&c)) {
        colour = colour_of(GetRValue(c.rgbResult), GetGValue(c.rgbResult), GetBValue(c.rgbResult));
        InvalidateRect(palette, NULL, FALSE);
    }
}

/* ---- the board in 3D ------------------------------------------------------------ */
static LRESULT CALLBACK view3d_proc(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    static int x, y;
    switch (m) {
    case WM_PAINT: {
        Sheet s;
        if (!sheet_open(&s, w))
            return 0;
        int seen = preview_draw(&shown, s.q, s.w, s.h, turn, tilt, 0x2B3440);
        SetTextColor(s.dc, RGB(215, 220, 228));
        TextOutW(s.dc, px(8), px(6), seen ? L"Bottom" : L"Top", seen ? 6 : 3);
        sheet_close(&s);
        return 0;
    }
    case WM_ERASEBKGND:
        return 1;
    case WM_TIMER:
        if (turning && !turn_held && IsWindowVisible(w)) {
            turn = fmod(turn + 0.035, 6.283185307);
            InvalidateRect(w, NULL, FALSE);
        }
        return 0;
    case WM_LBUTTONDOWN:
        x = GET_X_LPARAM(lp);
        y = GET_Y_LPARAM(lp);
        turn_held = 1;
        SetCapture(w);
        return 0;
    case WM_MOUSEMOVE:
        if (turn_held) {
            tilt += (GET_X_LPARAM(lp) - x) * 0.004;
            turn -= (GET_Y_LPARAM(lp) - y) * 0.02;
            x = GET_X_LPARAM(lp);
            y = GET_Y_LPARAM(lp);
            InvalidateRect(w, NULL, FALSE);
        }
        return 0;
    case WM_LBUTTONUP:
        ReleaseCapture();
        return 0;
    case WM_CAPTURECHANGED:
        turn_held = 0;
        return 0;
    }
    return DefWindowProcW(w, m, wp, lp);
}

/* ---- the window ----------------------------------------------------------------- */
static void layout(void)
{
    RECT r;
    GetClientRect(win, &r);
    int w = r.right, h = r.bottom, panel = h - px(PANEL + NOTE_H + STATUS_H), view = 112 + PALETTE_W + 16;
    for (int i = 0; i < ITEMS; i++) {
        int below = items[i].id == MORE || items[i].when == PLACING;
        MoveWindow(item(items[i].id), px(items[i].x), px(items[i].y) + (below ? panel : 0), px(items[i].w), px(items[i].h), TRUE);
    }
    MoveWindow(canvas, px(112), px(42), w - px(120), panel - px(44), TRUE);
    MoveWindow(palette, px(112), panel + px(8), px(PALETTE_W), px(128), TRUE);
    MoveWindow(view3d, px(view), panel + px(8), w - px(view + 8), px(PANEL - 16), TRUE);
    MoveWindow(note, px(8), h - px(NOTE_H + STATUS_H) + px(2), w - px(16), px(NOTE_H - 4), TRUE);
    MoveWindow(status, px(8), h - px(STATUS_H) + px(2), w - px(16), px(STATUS_H - 4), TRUE);
    InvalidateRect(note, NULL, TRUE); /* its lines may break elsewhere */
}

HMENU board_menu(void)
{
    enum { MENU_ROWS = 10 };
    static const struct { const wchar_t *name; struct { int id; const wchar_t *text; } row[MENU_ROWS]; } menus[] = {
        {L"&File", {{NEW, L"&New\tCtrl+N"}, {OPEN, L"&Open a board or memory card...\tCtrl+O"}, {SAVE, L"&Save\tCtrl+S"},
                    {SAVE_AS, L"Save with a ne&w name..."}, {FOLDER, L"Open &boards folder"}, {0, NULL}, {IMPORT, L"&Import picture...\tCtrl+I"},
                    {EXPORT, L"&Export as a picture..."}, {0, NULL}, {QUIT, L"E&xit"}}},
        {L"&Edit", {{UNDO, L"&Undo\tCtrl+Z"}, {REDO, L"&Redo\tCtrl+Y"}, {0, NULL}, {TO_BOTTOM, L"Copy the top to the &bottom"},
                    {TO_TOP, L"Copy the bottom to the &top"}, {SWAP, L"&Swap top and bottom"}, {0, NULL}, {0, NULL}, {0, NULL}}},
        {L"&Turn", {{MIRROR_TOP, L"Top: &left to right"}, {UPRIGHT_TOP, L"Top: &up to down"}, {0, NULL},
                    {MIRROR_BOTTOM, L"Bottom: l&eft to right"}, {UPRIGHT_BOTTOM, L"Bottom: u&p to down"}, {0, NULL}, {0, NULL},
                    {0, NULL}, {0, NULL}}},
        {L"&View", {{GRID, L"&Grid\tCtrl+G"}, {TURN, L"&Turn the board in the preview"}, {0, NULL}, {0, NULL}, {0, NULL},
                    {0, NULL}, {0, NULL}, {0, NULL}, {0, NULL}}},
    };
    HMENU bar = CreateMenu();
    for (size_t i = 0; i < sizeof menus / sizeof menus[0]; i++) {
        HMENU m = CreatePopupMenu();
        for (int k = 0; k < MENU_ROWS; k++) {
            if (menus[i].row[k].text)
                AppendMenuW(m, MF_STRING, (UINT_PTR)menus[i].row[k].id, menus[i].row[k].text);
            else if (k < MENU_ROWS - 1 && menus[i].row[k + 1].text)
                AppendMenuW(m, MF_SEPARATOR, 0, NULL);
        }
        AppendMenuW(bar, MF_POPUP, (UINT_PTR)m, menus[i].name);
    }
    CheckMenuItem(bar, GRID, MF_CHECKED);
    CheckMenuItem(bar, TURN, MF_CHECKED);
    menu = bar;
    return bar;
}

static HWND child(const wchar_t *kind, int id, DWORD style)
{
    return CreateWindowExW(0, kind, L"", WS_CHILD | WS_VISIBLE | style, 0, 0, 10, 10, win, (HMENU)(INT_PTR)id,
                           GetModuleHandleW(NULL), NULL);
}

static void make_items(void)
{
    static const wchar_t *const styles[] = {L"Free style", L"All-around", L"Alpine"};
    static const wchar_t *const types[] = {L"TYPE-1", L"TYPE-2", L"TYPE-3"};
    static const wchar_t *const places[] = {L"On the top", L"On the bottom", L"The same on both sides",
                                            L"Half on the top, half on the bottom"};
    for (int i = 0; i < ITEMS; i++) {
        HWND w = CreateWindowExW(0, items[i].kind, items[i].text, WS_CHILD | (items[i].when != PLACING ? WS_VISIBLE : 0) | items[i].style,
                                 0, 0, 10, 10, win, (HMENU)(INT_PTR)items[i].id, GetModuleHandleW(NULL), NULL);
        SendMessageW(w, WM_SETFONT, (WPARAM)font, 0);
    }
    canvas = child(L"cb2_canvas", CANVAS, 0);
    palette = child(L"cb2_palette", COLOURS, 0);
    view3d = child(L"cb2_view3d", TURNING, 0);
    status = child(L"STATIC", STATUS, SS_LEFT | SS_NOPREFIX | SS_ENDELLIPSIS);
    SendMessageW(status, WM_SETFONT, (WPARAM)font, 0);
    note = child(L"STATIC", 0, SS_LEFT | SS_NOPREFIX | SS_ENDELLIPSIS);
    SendMessageW(note, WM_SETFONT, (WPARAM)font, 0);
    SetWindowTextW(note, L"The game's ring shows up to 12 of your boards in each style. If you have more, the others are not lost: "
                         L"keep pressing Left or Right under CUSTOM.");
    for (int i = 0; i < 3; i++) {
        ComboBox_AddString(item(STYLE), styles[i]);
        ComboBox_AddString(item(TYPE), types[i]);
    }
    for (int i = 0; i < 4; i++)
        ComboBox_AddString(item(WHERE), places[i]);
    for (size_t i = 0; i < sizeof sizes / sizeof sizes[0]; i++) {
        wchar_t s[8];
        _snwprintf(s, 8, L"%d", sizes[i]);
        ComboBox_AddString(item(PEN_SIZE), s);
    }
    ComboBox_SetCurSel(item(PEN_SIZE), 1);
    Button_SetCheck(item(PEN), BST_CHECKED);
    SetTimer(view3d, 1, 33, NULL);
}

static void command(int id, int note)
{
    wchar_t file[MAX_PATH] = L"", folder[MAX_PATH];
    Picture p = {0, 0, {0}};

    if (id >= PEN && id < TOOLS_END) {
        tool = id;
        return;
    }
    if (placing && id >= SAVE_AS && id != QUIT && id != FOLDER && id != GRID && id != TURN)
        return; /* first the picture */
    switch (id) {
    case STYLE:
    case TYPE:
        if (note != CBN_SELCHANGE)
            return;
        pic.style = ComboBox_GetCurSel(item(STYLE));
        pic.type = ComboBox_GetCurSel(item(TYPE));
        keep();
        break;
    case PEN_SIZE:
        if (note == CBN_SELCHANGE)
            size = sizes[ComboBox_GetCurSel(item(PEN_SIZE))];
        break;
    case MORE: more_colours(); break;
    case DESIGN: choose_design(); break;
    case NEW:
        if (board_may_go()) {
            picture_clear(&p, WHITE);
            path[0] = 0;
            start_with(&p);
        }
        break;
    case OPEN:
        boards_folder(folder);
        if (board_may_go() && ask_file(0, file, L"Boards and memory cards\0*.board;*.mcd;*.mcr;*.mc;*.mem;*.ddf\0All files\0*.*\0", NULL, folder))
            open_file(file);
        break;
    case SAVE:
        if (!placing)
            save(0);
        break;
    case SAVE_AS: save(1); break;
    case FOLDER:
        boards_folder(folder);
        ShellExecuteW(frame, L"open", folder, NULL, NULL, SW_SHOWNORMAL);
        break;
    case IMPORT:
        if (!placing && ask_file(0, file, L"Pictures\0*.png;*.jpg;*.jpeg;*.bmp;*.gif;*.tif;*.tiff;*.webp\0All files\0*.*\0", NULL, NULL))
            import(file);
        break;
    case EXPORT:
        if (ask_file(1, file, L"PNG picture (*.png)\0*.png\0", L"png", NULL))
            say(picture_export(&pic, file) ? L"The picture was written. To bring it back, import it with \"Half on the top, half on the bottom\"."
                                           : L"The picture cannot be written there.");
        break;
    case QUIT: SendMessageW(frame, WM_CLOSE, 0, 0); break;
    case UNDO: step(-1); break;
    case REDO: step(1); break;
    case MIRROR_TOP: flip_side(&pic, 0, 0); keep(); break;
    case MIRROR_BOTTOM: flip_side(&pic, 1, 0); keep(); break;
    case UPRIGHT_TOP: flip_side(&pic, 0, 1); keep(); break;
    case UPRIGHT_BOTTOM: flip_side(&pic, 1, 1); keep(); break;
    case TO_BOTTOM: copy_side(&pic, 0); keep(); break;
    case TO_TOP: copy_side(&pic, 1); keep(); break;
    case SWAP: swap_sides(&pic); keep(); break;
    case GRID:
        grid = !grid;
        CheckMenuItem(menu, GRID, grid ? MF_CHECKED : MF_UNCHECKED);
        refresh();
        break;
    case TURN:
        turning = !turning;
        CheckMenuItem(menu, TURN, turning ? MF_CHECKED : MF_UNCHECKED);
        break;
    case WHERE:
        if (note == CBN_SELCHANGE) {
            place.where = ComboBox_GetCurSel(item(WHERE));
            place_fit(&place, &image, COVER);
            refresh();
        }
        break;
    case FIT_COVER:
    case FIT_WHOLE:
    case FIT_STRETCH:
        place_fit(&place, &image, id - FIT_COVER);
        refresh();
        break;
    case QUARTER:
        if (image_turn(&image)) {
            place_fit(&place, &image, COVER);
            refresh();
        }
        break;
    case DITHER:
        place.dither = Button_GetCheck(item(DITHER)) == BST_CHECKED;
        refresh();
        break;
    case PUT: finish_placing(1); break;
    case DROP_IT: finish_placing(0); break;
    }
}

static void dropped(HDROP drop)
{
    wchar_t file[MAX_PATH];
    int n = (int)DragQueryFileW(drop, 0, file, MAX_PATH);
    DragFinish(drop);
    if (!n)
        return;
    const wchar_t *dot = wcsrchr(file, L'.');
    if (!dot || (_wcsicmp(dot, BOARD_EXT) && _wcsnicmp(dot, L".mc", 3)))
        import(file);
    else if (board_may_go())
        open_file(file);
}

static LRESULT CALLBACK proc(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    switch (m) {
    case WM_CREATE:
        win = w;
        make_items();
        DragAcceptFiles(w, TRUE);
        return 0;
    case WM_SIZE:
        if (wp != SIZE_MINIMIZED)
            layout();
        return 0;
    case WM_COMMAND:
        command(LOWORD(wp), HIWORD(wp));
        return 0;
    case WM_MOUSEWHEEL: /* from a child that does not take it */
        return placing ? SendMessageW(canvas, m, wp, lp) : 0;
    case WM_DROPFILES:
        dropped((HDROP)wp);
        return 0;
    }
    return DefWindowProcW(w, m, wp, lp);
}

int board_message(MSG *m)
{
    static HACCEL keys;
    if (!keys) {
        ACCEL a[] = {{FCONTROL | FVIRTKEY, 'N', NEW}, {FCONTROL | FVIRTKEY, 'O', OPEN}, {FCONTROL | FVIRTKEY, 'S', SAVE},
                     {FCONTROL | FVIRTKEY, 'I', IMPORT}, {FCONTROL | FVIRTKEY, 'Z', UNDO}, {FCONTROL | FVIRTKEY, 'Y', REDO},
                     {FCONTROL | FVIRTKEY, 'G', GRID}};
        keys = CreateAcceleratorTableW(a, sizeof a / sizeof a[0]);
    }
    if (placing && m->message == WM_KEYDOWN && (m->wParam == VK_ESCAPE || m->wParam == VK_RETURN)) {
        HWND f = GetFocus();
        int id = f && GetParent(f) == win ? GetDlgCtrlID(f) : 0;
        if (m->wParam == VK_RETURN && id >= FIT_COVER && id <= QUARTER)
            command(id, 0); /* the button with the focus */
        else
            finish_placing(m->wParam == VK_RETURN && id != DROP_IT);
        return 1;
    }
    return TranslateAcceleratorW(win, keys, m);
}

void board_open(const wchar_t *file) { open_file(file); }

HWND board_page(HWND parent)
{
    static const struct { const wchar_t *name, *cursor; WNDPROC proc; } kinds[] = {
        {L"cb2_editor", IDC_ARROW, proc}, {L"cb2_canvas", IDC_CROSS, canvas_proc}, {L"cb2_palette", IDC_ARROW, palette_proc},
        {L"cb2_view3d", IDC_SIZEALL, view3d_proc}, {L"cb2_designs", IDC_ARROW, design_proc}};
    NONCLIENTMETRICSW metrics = {0};
    Picture p = {0, 0, {0}};
    HDC dc = GetDC(NULL);
    dpi = GetDeviceCaps(dc, LOGPIXELSX);
    ReleaseDC(NULL, dc);
    metrics.cbSize = sizeof metrics;
    SystemParametersInfoW(SPI_GETNONCLIENTMETRICS, sizeof metrics, &metrics, 0);
    font = CreateFontIndirectW(&metrics.lfMessageFont);
    for (size_t i = 0; i < sizeof kinds / sizeof kinds[0]; i++) {
        WNDCLASSEXW c = {0};
        c.cbSize = sizeof c;
        c.style = CS_HREDRAW | CS_VREDRAW; /* all of it changes with the size, not only what is new */
        c.lpfnWndProc = kinds[i].proc;
        c.hInstance = GetModuleHandleW(NULL);
        c.hCursor = LoadCursorW(NULL, kinds[i].cursor);
        c.hIcon = LoadIconW(NULL, IDI_APPLICATION);
        c.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
        c.lpszClassName = kinds[i].name;
        RegisterClassExW(&c);
    }
    if (!CreateWindowExW(WS_EX_CONTROLPARENT, L"cb2_editor", L"", WS_CHILD | WS_CLIPCHILDREN, 0, 0, 10, 10, parent, NULL,
                         GetModuleHandleW(NULL), NULL))
        return NULL;
    picture_clear(&p, WHITE);
    start_with(&p);
    return win;
}

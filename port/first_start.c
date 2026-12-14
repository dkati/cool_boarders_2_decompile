/* The first start: no disc image of the US version was found. A window says what the game needs, opens the folder
 * for it, and looks there every second. The game starts by itself when the disc is complete. */
#include <windows.h>
#include <commdlg.h>
#include <stdio.h>
#include "settings.h"
#include "discs.h"
#include "first_start.h"

#define GUIDE L"https://github.com/dkati/cool_boarders_2_decompile/blob/main/docs/COPY_YOUR_DISC.md"
enum { FOLDER = 100, PICK, PLAY, STATE, HELP, WIDE = 640, HIGH = 236 };
static int done, waits, dpi = 96;
static wchar_t *result;
static HFONT font, bold;

static int px(int n) { return MulDiv(n, dpi, 96); }

/* not linked: at program start their DLLs would take the addresses the game needs */
static void *from_dll(const char *dll, const char *name)
{
    HMODULE m = LoadLibraryA(dll);
    return m ? (void *)GetProcAddress(m, name) : NULL;
}

static int ask(HWND w, wchar_t *path)
{
    OPENFILENAMEW o = {.lStructSize = sizeof o, .hwndOwner = w, .lpstrFile = path, .nMaxFile = PATH_LONG};
    BOOL(WINAPI *open)(OPENFILENAMEW *) = from_dll("comdlg32.dll", "GetOpenFileNameW");
    path[0] = 0;
    o.lpstrFilter = L"Disc image (*.cue, *.bin)\0*.cue;*.bin;*.img;*.iso\0All files\0*.*\0";
    o.lpstrTitle = L"Choose your Cool Boarders 2 disc image";
    o.Flags = OFN_FILEMUSTEXIST | OFN_HIDEREADONLY | OFN_NOCHANGEDIR;
    return open && open(&o);
}

static void open_it(HWND w, const wchar_t *what) /* a folder or a web page */
{
    HINSTANCE(WINAPI *open)(HWND, LPCWSTR, LPCWSTR, LPCWSTR, LPCWSTR, INT) = from_dll("shell32.dll", "ShellExecuteW");
    if (open)
        open(w, L"open", what, NULL, NULL, SW_SHOWNORMAL);
}

static void open_folder(HWND w)
{
    wchar_t path[PATH_LONG];
    CreateDirectoryW(IMAGES_FOLDER, NULL);
    if (GetFullPathNameW(IMAGES_FOLDER, PATH_LONG, path, NULL))
        open_it(w, path);
}

static void look(HWND w)
{
    const wchar_t *s = L"Waiting for the disc...";
    wchar_t now[200];
    discs_find(NULL);
    int there = discs[DISC_US].tracks && discs[DISC_US].track[0].there;
    if (there && !waits && disc_complete(DISC_US)) {
        done = FIRST_FOUND;
        return;
    }
    if (there)
        s = L"The disc is here, but its music is not complete yet. You can also play without it";
    else if (discs[DISC_US].tracks)
        s = L"The .bin file of track 1 is still missing";
    else if (discs[DISC_JAPAN].tracks || discs[DISC_EUROPE].tracks)
        s = L"Another version was found. The game needs the US version too";
    else if (discs_iso)
        s = L"This .iso has no music and only a part of the videos. A .cue with .bin is needed";
    else if (discs_packed)
        s = L"There is a packed file (.zip, .7z, .chd...). Unpack it to .cue and .bin first";
    if (there && waits)
        s = L"The disc image in the folder cannot be used. Choose another file";
    GetWindowTextW(GetDlgItem(w, STATE), now, 200);
    if (wcscmp(now, s))
        SetWindowTextW(GetDlgItem(w, STATE), s);
    ShowWindow(GetDlgItem(w, PLAY), there && !waits ? SW_SHOWNA : SW_HIDE);
}

static LRESULT CALLBACK proc(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    switch (m) {
    case WM_TIMER:
        look(w);
        return 0;
    case WM_CTLCOLORSTATIC:
        SetBkMode((HDC)wp, TRANSPARENT);
        return (LRESULT)GetSysColorBrush(COLOR_WINDOW);
    case WM_COMMAND:
        if (LOWORD(wp) == FOLDER)
            open_folder(w);
        if (LOWORD(wp) == HELP)
            open_it(w, GUIDE);
        if (LOWORD(wp) == PLAY)
            done = FIRST_FOUND;
        if (LOWORD(wp) == PICK) {
            KillTimer(w, 1);
            if (ask(w, result))
                done = FIRST_PICKED;
            else
                SetTimer(w, 1, 1000, NULL);
        }
        if (LOWORD(wp) == IDCANCEL)
            done = -1;
        return 0;
    case WM_CLOSE:
        done = -1;
        return 0;
    }
    return DefWindowProcW(w, m, wp, lp);
}

static void put(HWND w, const wchar_t *kind, int id, const wchar_t *text, DWORD style, int x, int y, int wide, int high)
{
    HWND c = CreateWindowExW(0, kind, text, WS_CHILD | style, px(x), px(y), px(wide), px(high), w, (HMENU)(INT_PTR)id,
                             GetModuleHandleW(NULL), NULL);
    SendMessageW(c, WM_SETFONT, (WPARAM)(id == 1 ? bold : font), 0);
}

int first_start(wchar_t *picked, int wait)
{
    NONCLIENTMETRICSW metrics = {.cbSize = sizeof metrics};
    WNDCLASSW c = {.lpfnWndProc = proc, .lpszClassName = L"cb2_first_start", .hInstance = GetModuleHandleW(NULL)};
    const DWORD style = WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, button = WS_TABSTOP | WS_VISIBLE;
    HDC dc = GetDC(NULL);
    MSG m;
    dpi = GetDeviceCaps(dc, LOGPIXELSX);
    ReleaseDC(NULL, dc);
    SystemParametersInfoW(SPI_GETNONCLIENTMETRICS, sizeof metrics, &metrics, 0);
    font = CreateFontIndirectW(&metrics.lfMessageFont);
    metrics.lfMessageFont.lfHeight = metrics.lfMessageFont.lfHeight * 3 / 2;
    metrics.lfMessageFont.lfWeight = FW_SEMIBOLD;
    bold = CreateFontIndirectW(&metrics.lfMessageFont);
    c.hCursor = LoadCursorW(NULL, (LPCWSTR)IDC_ARROW);
    c.hIcon = LoadIconW(c.hInstance, (LPCWSTR)MAKEINTRESOURCEA(1));
    c.hbrBackground = GetSysColorBrush(COLOR_WINDOW);
    RegisterClassW(&c);
    RECT r = {0, 0, px(WIDE), px(HIGH)};
    AdjustWindowRect(&r, style, FALSE);
    int wide = r.right - r.left, high = r.bottom - r.top;
    HWND w = CreateWindowExW(0, c.lpszClassName, L"Cool Boarders 2", style, (GetSystemMetrics(SM_CXSCREEN) - wide) / 2,
                             (GetSystemMetrics(SM_CYSCREEN) - high) / 2, wide, high, NULL, NULL, c.hInstance, NULL);
    if (!w)
        return FIRST_QUIT;
    put(w, L"STATIC", 1, L"Add your Cool Boarders 2 disc", WS_VISIBLE, 24, 20, WIDE - 48, 30);
    put(w, L"STATIC", 2, L"The game reads everything from your own disc image of the US version (SCUS-94358).\n\n"
                         L"Put its .cue and all its .bin files into the folder \"original_rom\", just as they are. "
                         L"The game starts by itself when they are there.", WS_VISIBLE, 24, 58, WIDE - 48, 84);
    put(w, L"STATIC", STATE, L"", WS_VISIBLE, 24, 152, WIDE - 48, 20);
    put(w, L"BUTTON", FOLDER, L"&Open the folder", button | BS_DEFPUSHBUTTON, 24, 188, 130, 28);
    put(w, L"BUTTON", PICK, L"&Choose a file...", button, 164, 188, 120, 28);
    put(w, L"BUTTON", HELP, L"&How do I get these files?", button, 294, 188, 170, 28);
    put(w, L"BUTTON", PLAY, L"&Play without music", WS_TABSTOP, WIDE - 24 - 150, 188, 150, 28);
    result = picked;
    waits = wait;
    done = 0;
    look(w);
    ShowWindow(w, SW_SHOWNORMAL);
    SetForegroundWindow(w);
    SetTimer(w, 1, 1000, NULL);
    while (!done && GetMessageW(&m, NULL, 0, 0) > 0)
        if (!IsDialogMessageW(w, &m)) {
            TranslateMessage(&m);
            DispatchMessageW(&m);
        }
    DestroyWindow(w);
    DeleteObject(font);
    DeleteObject(bold);
    return done > 0 ? done : FIRST_QUIT;
}

/* The page of the settings: cb2.ini without a text editor. A change is kept at once. The settings
 * themselves are in port/settings.c; one that has no text here is shown with its name */
#define UNICODE
#include <windows.h>
#include <windowsx.h>
#include <commdlg.h>
#include <stdio.h>
#include "editor.h"
#include "../port/settings.h"

enum { FIRST = 100, HINTS = 200, HEADS = 300, DISC_PATH = 400, DISC_PICK, STANDARD, NOTE, MOST = 40 };
enum { PICTURE, SECOND, GAME, START, OTHER, GROUPS };
static const wchar_t *const heads[GROUPS] = {L"Picture", L"Extra content", L"Game", L"At the start", L"Other"};

static const struct { const char *name; int group; const wchar_t *text, *choices, *hint; } texts[] = {
    {"graphics", PICTURE, L"Graphics", L"Modern, high resolution|As on a PS1", L"Drawn by the graphics card, or 320 x 240 pixels. F5 in the game"},
    {"resolution", PICTURE, L"Resolution", L"As the window|1 x PS1|2 x|3 x|4 x|5 x|6 x|7 x|8 x|9 x|10 x|11 x|12 x",
     L"For modern graphics: how many times finer than on a PS1"},
    {"smooth_textures", PICTURE, L"Smooth textures", NULL, L"For modern graphics: without it one sees the pixels of the pictures. F6"},
    {"screen_effect", PICTURE, L"Screen effect", L"None|Scanlines|Old television", L"Dark lines, or also bent glass and coloured dots. F7"},
    {"widescreen", PICTURE, L"Widescreen races", NULL, L"For modern graphics: more of the course at the left and the right. F8"},
    {"fullscreen", PICTURE, L"Full screen", NULL, L"F11 in the game"},
    {"killing_session_menus", SECOND, L"Graffiti menus", NULL, L"Other pictures for the title screen and the menus"},
    {"killing_session_voices", SECOND, L"Announcer names more tricks", NULL, L""},
    {"killing_session_movies", SECOND, L"Other videos", NULL, L""},
    {"menu_music", SECOND, L"Menu music", L"Original|European version|Both, in turns", L"If the playlist is on in the menus (Music tab), it plays instead"},
    {"race_music", SECOND, L"Race music", L"Original songs|New songs|All, in turns|European version only", L"If the playlist is on (Music tab), it plays instead"},
    {"killing_session_loading", SECOND, L"Loading screens", L"Original|New|Both, at random", L""},
    {"units", GAME, L"Units", L"Feet, miles per hour|Metres, km/h", L"For the length of a course and the speed in a race"},
    {"fast_forward", GAME, L"Fast forward", L"2 x|3 x|4 x|5 x|6 x",
     L"While you hold the touchpad button, the right stick's button or Tab"},
    {"extra_clothes", GAME, L"Extra clothes", NULL, L"Cindy and Irin have three more suits each, but not in competition"},
    {"unlock_players", GAME, L"All riders from the start", NULL, L"Boss, Gray, Snowman, Jicchi, Nick and Kelly; your save stays as it is"},
    {"skip_loading", START, L"No loading times", NULL, L"Without it the screens with the tricks stay as long as on a PS1"},
    {"skip_intro", START, L"Skip the intro video", NULL, L"The snowboard video before the title screen"},
    {"skip_uep_systems", START, L"Skip the UEP Systems logo", NULL, L""},
    {"skip_sony_presents", START, L"Skip \"Sony presents\"", NULL, L""},
};
/* these are on the page of the music */
static const char *const elsewhere[] = {"playlist", "playlist_in_menus", "playlist_shuffle"};

static HWND win;
static HFONT font, bold;
static int dpi = 96;
static int group_of[MOST];

static int px(int n) { return MulDiv(n, dpi, 96); }
static HWND item(int id) { return GetDlgItem(win, id); }

static int text_of(int setting) /* -1 = none */
{
    for (size_t i = 0; i < sizeof texts / sizeof texts[0]; i++)
        if (!strcmp(texts[i].name, settings[setting].name))
            return (int)i;
    return -1;
}

static HWND make(const wchar_t *kind, int id, const wchar_t *text, DWORD style)
{
    HWND w = CreateWindowExW(0, kind, text, WS_CHILD | WS_VISIBLE | style, 0, 0, 10, 10, win, (HMENU)(INT_PTR)id,
                             GetModuleHandleW(NULL), NULL);
    SendMessageW(w, WM_SETFONT, (WPARAM)font, 0);
    return w;
}

static void fill(HWND box, const wchar_t *choices, const char *plain)
{
    wchar_t all[400], *p = all;
    if (choices)
        _snwprintf(all, 400, L"%ls", choices);
    else
        _snwprintf(all, 400, L"%hs", plain);
    all[399] = 0;
    for (wchar_t end = 1; end; p++) {
        size_t n = wcscspn(p, choices ? L"|" : L",");
        end = p[n];
        p[n] = 0;
        ComboBox_AddString(box, p);
        p += n;
    }
}

static void create(void)
{
    for (int g = 0; g < GROUPS; g++)
        SendMessageW(make(L"STATIC", HEADS + g, heads[g], SS_LEFT), WM_SETFONT, (WPARAM)bold, 0);
    for (int i = 0; i < setting_count && i < MOST; i++) {
        int t = text_of(i), away = 0;
        wchar_t name[64];
        for (size_t k = 0; k < sizeof elsewhere / sizeof elsewhere[0]; k++)
            away |= !strcmp(elsewhere[k], settings[i].name);
        group_of[i] = away ? -1 : t < 0 ? OTHER : texts[t].group;
        if (away)
            continue;
        _snwprintf(name, 64, L"%hs", settings[i].name);
        name[63] = 0;
        const wchar_t *label = t < 0 ? name : texts[t].text;
        if (settings[i].choices == yes_no) {
            make(L"BUTTON", FIRST + i, label, BS_AUTOCHECKBOX | WS_TABSTOP);
        } else {
            make(L"STATIC", HINTS + MOST + i, label, SS_LEFT);
            fill(make(L"COMBOBOX", FIRST + i, L"", CBS_DROPDOWNLIST | WS_TABSTOP | WS_VSCROLL), t < 0 ? NULL : texts[t].choices,
                 settings[i].choices);
        }
        make(L"STATIC", HINTS + i, t < 0 ? L"" : texts[t].hint, SS_LEFT | SS_ENDELLIPSIS | SS_NOPREFIX);
    }
    if (!disc_find_second()) /* the extra content is on the second disc; the European one has songs too */
        for (int i = 0; i < setting_count && i < MOST; i++)
            if (group_of[i] == SECOND && !(strstr(settings[i].name, "_music") && disc_find_europe()))
                EnableWindow(item(FIRST + i), FALSE);
    SendMessageW(make(L"STATIC", HEADS + GROUPS, L"Your disc image", SS_LEFT), WM_SETFONT, (WPARAM)bold, 0);
    make(L"EDIT", DISC_PATH, L"", ES_READONLY | ES_AUTOHSCROLL | WS_BORDER);
    make(L"BUTTON", DISC_PICK, L"&Choose...", WS_TABSTOP);
    make(L"BUTTON", STANDARD, L"&Standard settings", WS_TABSTOP);
    make(L"STATIC", NOTE, L"Changes are kept at once, in cb2.ini. The game uses them the next time it starts.", SS_LEFT);
}

static void layout(void)
{
    RECT r;
    GetClientRect(win, &r);
    int edge = px(20), half = r.right / 2, wide = half - 2 * edge, row = px(47), y[2] = {px(16), px(16)};
    for (int g = 0; g < GROUPS; g++) {
        int side = g > SECOND, x = side * half + edge, any = 0;
        int head = y[side];
        for (int i = 0; i < setting_count && i < MOST; i++) {
            if (group_of[i] != g)
                continue;
            if (!any++)
                y[side] += px(28);
            if (settings[i].choices == yes_no) {
                MoveWindow(item(FIRST + i), x, y[side], wide, px(20), TRUE);
            } else {
                MoveWindow(item(HINTS + MOST + i), x, y[side] + px(3), px(140), px(20), TRUE);
                MoveWindow(item(FIRST + i), x + px(144), y[side] - px(1), px(200), px(300), TRUE);
            }
            wchar_t hint[2];
            int plain = !GetWindowTextW(item(HINTS + i), hint, 2);
            MoveWindow(item(HINTS + i), x + px(18), y[side] + px(23), wide - px(18), plain ? 0 : px(18), TRUE);
            y[side] += plain ? px(26) : row;
        }
        MoveWindow(item(HEADS + g), x, head, any ? wide : 0, px(20), TRUE);
        y[side] += any ? px(8) : 0;
    }
    int below = y[0] > y[1] ? y[0] : y[1];
    MoveWindow(item(HEADS + GROUPS), edge, below, wide, px(20), TRUE);
    MoveWindow(item(DISC_PATH), edge, below + px(27), r.right - 3 * edge - px(110), px(24), TRUE);
    MoveWindow(item(DISC_PICK), r.right - edge - px(110), below + px(26), px(110), px(26), TRUE);
    MoveWindow(item(NOTE), edge, r.bottom - px(30), r.right - 3 * edge - px(150), px(20), TRUE);
    MoveWindow(item(STANDARD), r.right - edge - px(150), r.bottom - px(36), px(150), px(26), TRUE);
}

static void show_values(void)
{
    for (int i = 0; i < setting_count && i < MOST; i++)
        if (group_of[i] < 0)
            continue;
        else if (settings[i].choices == yes_no)
            Button_SetCheck(item(FIRST + i), *settings[i].value ? BST_CHECKED : BST_UNCHECKED);
        else
            ComboBox_SetCurSel(item(FIRST + i), *settings[i].value);
}

void settings_page_show(void)
{
    wchar_t disc[PATH_LONG];
    if (!settings_read(disc)) {
        wcscpy(disc, GetFileAttributesW(DEFAULT_IMAGE) == INVALID_FILE_ATTRIBUTES
                         ? L"(none yet: choose the .cue or .bin file of your disc, the US version)" : DEFAULT_IMAGE);
    }
    settings_complete();
    show_values();
    SetWindowTextW(item(DISC_PATH), disc);
}

static void pick_disc(void)
{
    wchar_t path[PATH_LONG] = L"";
    OPENFILENAMEW o = {.lStructSize = sizeof o};
    o.hwndOwner = frame;
    o.lpstrFilter = L"Disc image (*.cue, *.bin)\0*.cue;*.bin;*.img\0All files\0*.*\0";
    o.lpstrFile = path;
    o.nMaxFile = PATH_LONG;
    o.lpstrTitle = L"Choose your Cool Boarders 2 disc image";
    o.Flags = OFN_FILEMUSTEXIST | OFN_HIDEREADONLY | OFN_NOCHANGEDIR | OFN_EXPLORER;
    if (!GetOpenFileNameW(&o))
        return;
    if (disc_good(path))
        settings_disc(path);
    else
        MessageBoxW(frame, L"This is not a complete image of the US version of Cool Boarders 2 (SCUS-94358). The old one stays.",
                    L"Disc image", MB_OK | MB_ICONWARNING);
    game_files(); /* the designs; and the list of the disc's files */
    music_page_disc();
    settings_page_show();
}

static void standard(void)
{
    if (MessageBoxW(frame, L"Put all settings on this page back to the standard ones? Your disc image and your music stay.",
                    L"Standard settings", MB_OKCANCEL | MB_ICONQUESTION) != IDOK)
        return;
    for (int i = 0; i < setting_count && i < MOST; i++)
        if (group_of[i] >= 0 && *settings[i].value != settings[i].standard) {
            *settings[i].value = settings[i].standard;
            setting_changed(settings[i].value);
        }
    show_values();
}

static LRESULT CALLBACK proc(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    int id = LOWORD(wp), i = id - FIRST, new_value;
    switch (m) {
    case WM_CREATE:
        win = w;
        create();
        return 0;
    case WM_SIZE:
        layout();
        return 0;
    case WM_CTLCOLORSTATIC:
        id = GetDlgCtrlID((HWND)lp);
        if ((id >= HINTS && id < HINTS + MOST) || id == NOTE) {
            SetTextColor((HDC)wp, GetSysColor(COLOR_GRAYTEXT));
            SetBkColor((HDC)wp, GetSysColor(COLOR_BTNFACE));
            return (LRESULT)GetSysColorBrush(COLOR_BTNFACE);
        }
        break;
    case WM_COMMAND:
        if (id == DISC_PICK)
            pick_disc();
        if (id == STANDARD)
            standard();
        if (i < 0 || i >= setting_count || i >= MOST)
            return 0;
        if (settings[i].choices == yes_no) {
            if (HIWORD(wp) != BN_CLICKED)
                return 0;
            new_value = Button_GetCheck(item(id)) == BST_CHECKED;
        } else {
            if (HIWORD(wp) != CBN_SELCHANGE)
                return 0;
            new_value = ComboBox_GetCurSel(item(id));
        }
        if (new_value >= 0 && new_value != *settings[i].value) {
            *settings[i].value = new_value;
            setting_changed(settings[i].value);
        }
        return 0;
    }
    return DefWindowProcW(w, m, wp, lp);
}

HWND settings_page(HWND parent)
{
    NONCLIENTMETRICSW metrics = {.cbSize = sizeof metrics};
    WNDCLASSW c = {.lpfnWndProc = proc, .lpszClassName = L"cb2_settings"};
    HDC dc = GetDC(NULL);
    dpi = GetDeviceCaps(dc, LOGPIXELSX);
    ReleaseDC(NULL, dc);
    SystemParametersInfoW(SPI_GETNONCLIENTMETRICS, sizeof metrics, &metrics, 0);
    font = CreateFontIndirectW(&metrics.lfMessageFont);
    metrics.lfMessageFont.lfWeight = FW_BOLD;
    bold = CreateFontIndirectW(&metrics.lfMessageFont);
    c.hInstance = GetModuleHandleW(NULL);
    c.hCursor = LoadCursorW(NULL, IDC_ARROW);
    c.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    RegisterClassW(&c);
    return CreateWindowExW(WS_EX_CONTROLPARENT, L"cb2_settings", L"", WS_CHILD | WS_CLIPCHILDREN, 0, 0, 10, 10, parent, NULL,
                           c.hInstance, NULL);
}

/* The page of the settings: cb2.ini without a text editor. A change is kept at once. The settings
 * themselves are in port/settings.c; one that has no text here is shown with its name.
 *
 * At the left is a list of groups, at the right the settings of the one that is chosen, each with what it does
 * and at its right end a switch or a list. The switches are ordinary check boxes that are drawn here */
#define UNICODE
#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <commdlg.h>
#include <math.h>
#include <stdio.h>
#include "editor.h"
#include "../port/settings.h"

extern int opt_graphics, opt_playlist, opt_playlist_menus; /* port/settings.c */

enum { NAV = 10, FIRST = 100, DISC_PICK = 400, STANDARD, MOST = 40 };
enum { PICTURE, GAME, SOUND, LOOKS, START, DISCS, OTHER, GROUPS };
static const struct { const wchar_t *name, *about; } groups[GROUPS] = {
    {L"Picture", L"How the game looks on your screen. The keys change it while you play"},
    {L"Gameplay", L"Riders, clothes and how the game plays"},
    {L"Music and voices", L"What you hear from the American, Japanese and European versions"},
    {L"Menus and videos", L"Pictures and videos that only the Japanese version has"},
    {L"Starting up", L"What to skip, so that you ride sooner"},
    {L"Game discs", L"Your own disc images, which the game reads everything from"},
    {L"Other", L""},
};

static const struct { const char *name; int group; const wchar_t *text, *choices, *hint; } texts[] = {
    {"graphics", PICTURE, L"Graphics", L"Modern|Like on a PS1",
     L"Modern is sharp and smooth, the other has the big pixels of 1997. Key: F5"},
    {"resolution", PICTURE, L"Resolution", L"As large as the window|1 x PS1|2 x|3 x|4 x|5 x|6 x|7 x|8 x|9 x|10 x|11 x|12 x",
     L"More is sharper, but also more work for your graphics card"},
    {"smooth_textures", PICTURE, L"Smooth textures", NULL,
     L"Softens the square pixels on the snow, the riders and the boards. Key: F6"},
    {"widescreen", PICTURE, L"Widescreen", NULL,
     L"Shows more of the course at the left and the right in a race. Key: F8"},
    {"screen_effect", PICTURE, L"Old television effect", L"Off|Dark lines|Dark lines and bent glass",
     L"Makes the picture look like on a television of the nineties. Key: F7"},
    {"fullscreen", PICTURE, L"Full screen", NULL, L"The game fills the whole screen when it starts. Key: F11"},
    {"units", GAME, L"Units", L"Feet and miles per hour|Metres and km/h", L"For the length of a course and your speed in a race"},
    {"fast_forward", GAME, L"Fast forward speed", L"2 times|3 times|4 times|5 times|6 times",
     L"How fast the game runs while you hold Tab, the touchpad button or the right stick's button"},
    {"unlock_players", GAME, L"Unlock all riders", NULL,
     L"Boss, Gray, Snowman, Jicchi, Nick and Kelly, without winning them in the game first"},
    {"extra_clothes", GAME, L"More clothes for Cindy and Irin", NULL,
     L"Three more suits for each of them, which needed a cheat code on the PS1. Not in the competition"},
    {"menu_music", SOUND, L"Music in the menus", L"American|European|Both, in turns", L"What plays in the main menu and the race menu"},
    {"race_music", SOUND, L"Music in races", L"American|Japanese and European|All, in turns|European only",
     L"Which version's songs play while you ride"},
    {"killing_session_voices", SOUND, L"Announcer calls more tricks", NULL,
     L"Names tricks at which the American version is silent, with the Japanese version's lines"},
    {"killing_session_menus", LOOKS, L"Japanese menu pictures", NULL,
     L"The title screen and the menus get the graffiti pictures of the Japanese version"},
    {"killing_session_loading", LOOKS, L"Loading pictures", L"American|Japanese|Both, at random",
     L"What you see while a race loads. The Japanese ones show a rider and how to do a trick"},
    {"killing_session_movies", LOOKS, L"Japanese videos", NULL,
     L"Other videos at the start of the game, in the competition and at the end"},
    {"skip_loading", START, L"Skip loading times", NULL, L"Races and menus open at once. Without it you wait as long as on a PS1"},
    {"skip_intro", START, L"Skip the opening video", NULL, L"The snowboard video before the title screen"},
    {"skip_sony_presents", START, L"Skip \"Sony Computer Entertainment presents\"", NULL, L"The first words on the screen when the game starts"},
    {"skip_uep_systems", START, L"Skip the UEP Systems logo", NULL, L"The logo of the team that made the game"},
};
/* these are on the page of the music */
static const char *const elsewhere[] = {"playlist", "playlist_in_menus", "playlist_shuffle"};

static HWND win;
static HFONT font, bold, large;
static int dpi = 96, now;
static int group_of[MOST], second, europe; /* the other versions' discs are there */
static wchar_t disc_path[PATH_LONG];

/* The lines of the group that is shown: a setting, or one of the three discs */
typedef struct {
    int setting, disc;
    const wchar_t *text, *hint;
    RECT at;
} Row;
static Row rows[MOST];
static int row_count;
static RECT card;

static int px(int n) { return MulDiv(n, dpi, 96); }
static HWND item(int id) { return GetDlgItem(win, id); }
static int is_switch(int i) { return settings[i].choices == yes_no; }

static int text_of(int setting) /* -1 = none */
{
    for (size_t i = 0; i < sizeof texts / sizeof texts[0]; i++)
        if (!strcmp(texts[i].name, settings[setting].name))
            return (int)i;
    return -1;
}

static int usable(int i) /* can this setting do anything now? */
{
    const char *name = settings[i].name;
    if (strstr(name, "_music"))
        return second || europe;
    if (!strncmp(name, "killing_session", 15))
        return second;
    if (!strcmp(name, "resolution") || !strcmp(name, "smooth_textures") || !strcmp(name, "widescreen"))
        return !opt_graphics;
    return 1;
}

/* ---- drawing ------------------------------------------------------------------- */
typedef struct {
    HDC dc, to;
    HBITMAP bitmap;
    HGDIOBJ old;
    uint32_t *p;
    int w, h, x, y;
} Canvas;

static int canvas_begin(Canvas *c, HDC to, RECT r) /* what is drawn on it comes to the screen at canvas_end */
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

static void canvas_end(Canvas *c)
{
    BitBlt(c->to, c->x, c->y, c->w, c->h, c->dc, 0, 0, SRCCOPY);
    SelectObject(c->dc, c->old);
    DeleteObject(c->bitmap);
    DeleteDC(c->dc);
}

static COLORREF mix(int a, int b, int percent) /* of two of Windows' colours */
{
    COLORREF p = GetSysColor(a), q = GetSysColor(b);
#define PART(get) ((get(p) * percent + get(q) * (100 - percent)) / 100)
    return RGB(PART(GetRValue), PART(GetGValue), PART(GetBValue));
#undef PART
}
static COLORREF quiet(void) { return mix(COLOR_WINDOWTEXT, COLOR_WINDOW, 62); }
static COLORREF line_colour(void) { return mix(COLOR_WINDOWTEXT, COLOR_WINDOW, 12); }

/* A box with round corners and smooth edges */
static void box(Canvas *c, double x0, double y0, double x1, double y1, double round, COLORREF colour)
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

static void words(Canvas *c, const wchar_t *s, RECT r, HFONT f, COLORREF colour, UINT how)
{
    SelectObject(c->dc, f);
    SetTextColor(c->dc, colour);
    DrawTextW(c->dc, s, -1, &r, how | DT_NOPREFIX);
}

static void paint(HDC to)
{
    Canvas c;
    RECT all, r;
    const wchar_t *about = groups[now].about;
    GetClientRect(win, &all);
    if (!canvas_begin(&c, to, all))
        return;
    FillRect(c.dc, &all, GetSysColorBrush(COLOR_BTNFACE));
    r = (RECT){card.left, px(18), card.right, px(48)};
    words(&c, groups[now].name, r, large, GetSysColor(COLOR_WINDOWTEXT), DT_SINGLELINE);
    if ((now == SOUND && !second && !europe) || (now == LOOKS && !second))
        about = L"Not available: this needs your disc image of another version. See Game discs";
    else if (now == SOUND && (opt_playlist || opt_playlist_menus))
        about = opt_playlist && opt_playlist_menus ? L"Your playlist is on (Music tab), so it plays in races and menus instead of this music"
                : opt_playlist ? L"Your playlist is on (Music tab), so it plays in races instead of this music"
                               : L"Your playlist is on (Music tab), so it plays in the menus instead of this music";
    r = (RECT){card.left, px(48), card.right, px(70)};
    words(&c, about, r, font, quiet(), DT_SINGLELINE | DT_END_ELLIPSIS);

    box(&c, card.left, card.top, card.right, card.bottom, px(8), line_colour());
    box(&c, card.left + 1, card.top + 1, card.right - 1, card.bottom - 1, px(8) - 1, GetSysColor(COLOR_WINDOW));
    for (int i = 0; i < row_count; i++) {
        const Row *q = &rows[i];
        int on = q->setting < 0 || usable(q->setting);
        if (i)
            box(&c, q->at.left, q->at.top, q->at.right, q->at.top + 1, 0, line_colour());
        r = q->at;
        r.top += px(11);
        r.left += px(16);
        r.right -= px(240);
        words(&c, q->text, r, bold, on ? GetSysColor(COLOR_WINDOWTEXT) : GetSysColor(COLOR_GRAYTEXT), DT_SINGLELINE | DT_END_ELLIPSIS);
        r.top += px(20);
        words(&c, q->hint, r, font, on ? quiet() : GetSysColor(COLOR_GRAYTEXT), q->disc == 1 ? DT_SINGLELINE | DT_PATH_ELLIPSIS : DT_WORDBREAK);
        if (q->disc > 1) {
            int there = q->disc == 2 ? second : europe;
            r = q->at;
            r.right -= px(16);
            words(&c, there ? L"Found" : L"Not found", r, bold, there ? RGB(16, 124, 16) : quiet(), DT_SINGLELINE | DT_VCENTER | DT_RIGHT);
        }
    }
    r = (RECT){card.left, all.bottom - px(38), card.right - px(170), all.bottom - px(12)};
    words(&c, L"Saved at once. The game uses changes the next time it starts", r, font, quiet(), DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
    canvas_end(&c);
}

static void draw_switch(const NMCUSTOMDRAW *d)
{
    Canvas c;
    int on = Button_GetCheck(d->hdr.hwndFrom) == BST_CHECKED, dead = !IsWindowEnabled(d->hdr.hwndFrom);
    RECT r = d->rc;
    if (!canvas_begin(&c, d->hdc, r))
        return;
    r = (RECT){0, 0, c.w, c.h};
    FillRect(c.dc, &r, GetSysColorBrush(COLOR_WINDOW));
    double high = px(20), wide = px(40), x = c.w - wide - px(3), y = (c.h - high) / 2, middle = on ? x + wide - high / 2 : x + high / 2;
    COLORREF edge = dead ? mix(COLOR_WINDOWTEXT, COLOR_WINDOW, 25) : on ? GetSysColor(COLOR_HIGHLIGHT) : quiet();
    COLORREF inside = on ? edge : GetSysColor(COLOR_WINDOW), knob = on ? GetSysColor(COLOR_WINDOW) : edge;
    if ((d->uItemState & CDIS_FOCUS) && !(SendMessageW(d->hdr.hwndFrom, WM_QUERYUISTATE, 0, 0) & UISF_HIDEFOCUS)) {
        box(&c, x - px(3), y - px(3), x + wide + px(3), y + high + px(3), high / 2 + px(3), GetSysColor(COLOR_WINDOWTEXT));
        box(&c, x - px(2), y - px(2), x + wide + px(2), y + high + px(2), high / 2 + px(2), GetSysColor(COLOR_WINDOW));
    }
    box(&c, x, y, x + wide, y + high, high / 2, edge);
    box(&c, x + px(1), y + px(1), x + wide - px(1), y + high - px(1), high / 2 - px(1), inside);
    double half = d->uItemState & (CDIS_HOT | CDIS_SELECTED) ? px(7) : px(6);
    box(&c, middle - half, c.h / 2.0 - half, middle + half, c.h / 2.0 + half, half, knob);
    r.right = (int)x - px(10);
    words(&c, on ? L"On" : L"Off", r, font, dead ? GetSysColor(COLOR_GRAYTEXT) : GetSysColor(COLOR_WINDOWTEXT),
          DT_SINGLELINE | DT_VCENTER | DT_RIGHT);
    canvas_end(&c);
}

static void draw_group(const DRAWITEMSTRUCT *d) /* a line of the list at the left */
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
    words(&c, groups[d->itemData].name, r, chosen ? bold : font, GetSysColor(COLOR_WINDOWTEXT), DT_SINGLELINE | DT_VCENTER);
    if ((d->itemState & ODS_FOCUS) && !(d->itemState & ODS_NOFOCUSRECT)) {
        r = (RECT){px(1), px(3), c.w - px(1), c.h - px(3)};
        SetTextColor(c.dc, GetSysColor(COLOR_WINDOWTEXT));
        DrawFocusRect(c.dc, &r);
    }
    canvas_end(&c);
}

/* ---- the controls ---------------------------------------------------------------- */
static HWND make(const wchar_t *kind, int id, const wchar_t *text, DWORD style)
{
    HWND w = CreateWindowExW(0, kind, text, WS_CHILD | style, 0, 0, 10, 10, win, (HMENU)(INT_PTR)id, GetModuleHandleW(NULL), NULL);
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
    int used[GROUPS] = {[DISCS] = 1};
    HWND nav = make(L"LISTBOX", NAV, L"Settings",
                    WS_VISIBLE | WS_TABSTOP | LBS_OWNERDRAWFIXED | LBS_HASSTRINGS | LBS_NOTIFY | LBS_NOINTEGRALHEIGHT);
    for (int i = 0; i < setting_count && i < MOST; i++) {
        int t = text_of(i), away = 0;
        for (size_t k = 0; k < sizeof elsewhere / sizeof elsewhere[0]; k++)
            away |= !strcmp(elsewhere[k], settings[i].name);
        group_of[i] = away ? -1 : t < 0 ? OTHER : texts[t].group;
    }
    for (size_t t = 0; t <= sizeof texts / sizeof texts[0]; t++) /* in the order of the texts, for the Tab key */
        for (int i = 0; i < setting_count && i < MOST; i++) {
            int own = text_of(i);
            wchar_t name[64];
            if (group_of[i] < 0 || (own < 0 ? sizeof texts / sizeof texts[0] : (size_t)own) != t)
                continue;
            used[group_of[i]] = 1;
            _snwprintf(name, 64, L"%hs", settings[i].name);
            name[63] = 0;
            if (is_switch(i))
                make(L"BUTTON", FIRST + i, own < 0 ? name : texts[own].text, BS_AUTOCHECKBOX | WS_TABSTOP);
            else
                fill(make(L"COMBOBOX", FIRST + i, L"", CBS_DROPDOWNLIST | WS_TABSTOP | WS_VSCROLL),
                     own < 0 ? NULL : texts[own].choices, settings[i].choices);
        }
    make(L"BUTTON", DISC_PICK, L"&Choose...", WS_TABSTOP);
    make(L"BUTTON", STANDARD, L"&Reset all settings", WS_TABSTOP | WS_VISIBLE);
    SendMessageW(nav, LB_SETITEMHEIGHT, 0, px(38));
    for (int g = 0; g < GROUPS; g++)
        if (used[g])
            SendMessageW(nav, LB_SETITEMDATA, (WPARAM)SendMessageW(nav, LB_ADDSTRING, 0, (LPARAM)groups[g].name), g);
    SendMessageW(nav, LB_SETCURSEL, 0, 0);
}

static void find_rows(void) /* of the group that is shown */
{
    static wchar_t names[MOST][64];
    row_count = 0;
    if (now == DISCS) {
        rows[row_count++] = (Row){-1, 1, L"American version, which the game needs", disc_path, {0}};
        rows[row_count++] = (Row){-1, 2, L"Japanese version, for more boards, voices, pictures and videos",
                                  second ? L"In the folder killing_session" :
                                  L"Put the .cue and all .bin files of \"Cool Boarders 2 - Killing Session\" into a folder killing_session next to the game", {0}};
        rows[row_count++] = (Row){-1, 3, L"European version, for its music",
                                  europe ? L"In the folder europe_rom" :
                                  L"Put the .cue and all .bin files into a folder europe_rom next to the game", {0}};
        return;
    }
    for (size_t t = 0; t < sizeof texts / sizeof texts[0]; t++)
        for (int i = 0; i < setting_count && i < MOST; i++)
            if (group_of[i] == now && text_of(i) == (int)t)
                rows[row_count++] = (Row){i, 0, texts[t].text, texts[t].hint, {0}};
    for (int i = 0; i < setting_count && i < MOST && now == OTHER; i++)
        if (group_of[i] == OTHER) {
            _snwprintf(names[i], 63, L"%hs", settings[i].name);
            rows[row_count++] = (Row){i, 0, names[i], L"", {0}};
        }
}

static void layout(void)
{
    RECT r;
    HDC dc = GetDC(win);
    GetClientRect(win, &r);
    int left = px(232), right = r.right - px(24), y = px(80);
    if (right > left + px(860))
        right = left + px(860);
    MoveWindow(item(NAV), px(16), px(18), px(192), r.bottom - px(36), TRUE);
    find_rows();
    SelectObject(dc, font);
    card = (RECT){left, y, right, y};
    for (int i = 0; i < row_count; i++) {
        RECT t = {0, 0, right - left - px(256), 0};
        DrawTextW(dc, rows[i].hint, -1, &t, DT_CALCRECT | DT_NOPREFIX | (rows[i].disc == 1 ? DT_SINGLELINE : DT_WORDBREAK));
        int high = px(11) + px(20) + t.bottom + px(13), s = rows[i].setting;
        rows[i].at = (RECT){left, y, right, y + high};
        if (s >= 0 && is_switch(s))
            MoveWindow(item(FIRST + s), right - px(16) - px(96), y + (high - px(28)) / 2, px(96), px(28), TRUE);
        else if (s >= 0)
            MoveWindow(item(FIRST + s), right - px(16) - px(204), y + (high - px(24)) / 2, px(204), px(340), TRUE);
        if (rows[i].disc == 1)
            MoveWindow(item(DISC_PICK), right - px(16) - px(110), y + (high - px(28)) / 2, px(110), px(28), TRUE);
        y += high;
    }
    card.bottom = y;
    ReleaseDC(win, dc);
    MoveWindow(item(STANDARD), right - px(150), r.bottom - px(40), px(150), px(28), TRUE);
    for (int i = 0; i < setting_count && i < MOST; i++)
        if (group_of[i] >= 0)
            ShowWindow(item(FIRST + i), group_of[i] == now ? SW_SHOWNA : SW_HIDE);
    ShowWindow(item(DISC_PICK), now == DISCS ? SW_SHOWNA : SW_HIDE);
    InvalidateRect(win, NULL, FALSE);
}

static void show_values(void)
{
    for (int i = 0; i < setting_count && i < MOST; i++) {
        if (group_of[i] < 0)
            continue;
        if (is_switch(i))
            Button_SetCheck(item(FIRST + i), *settings[i].value ? BST_CHECKED : BST_UNCHECKED);
        else
            ComboBox_SetCurSel(item(FIRST + i), *settings[i].value);
        EnableWindow(item(FIRST + i), usable(i));
    }
    InvalidateRect(win, NULL, FALSE);
}

void settings_page_show(void)
{
    if (!settings_read(disc_path)) {
        wcscpy(disc_path, GetFileAttributesW(DEFAULT_IMAGE) == INVALID_FILE_ATTRIBUTES
                              ? L"None yet: choose the .cue or .bin file of your disc image" : DEFAULT_IMAGE);
    }
    settings_complete();
    for (wchar_t *p = disc_path; *p; p++) /* only for the eye, and so that a long one can be shortened */
        *p = *p == L'/' ? L'\\' : *p;
    second = disc_find_second() != 0;
    europe = disc_find_europe() != 0;
    show_values();
    layout();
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
    if (MessageBoxW(frame, L"Put all settings, in every group, back to the standard ones? Your disc image and your music stay.",
                    L"Reset all settings", MB_OKCANCEL | MB_ICONQUESTION) != IDOK)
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
    case WM_CTLCOLORLISTBOX:
        if (GetDlgCtrlID((HWND)lp) == NAV)
            return (LRESULT)GetSysColorBrush(COLOR_BTNFACE);
        break;
    case WM_CTLCOLORSTATIC: /* the check boxes */
        return (LRESULT)GetSysColorBrush(COLOR_WINDOW);
    case WM_DRAWITEM:
        if (wp == NAV)
            draw_group((const DRAWITEMSTRUCT *)lp);
        return TRUE;
    case WM_NOTIFY: {
        const NMHDR *n = (const NMHDR *)lp;
        if (n->code == NM_CUSTOMDRAW && n->idFrom >= FIRST && n->idFrom < FIRST + MOST) {
            if (((const NMCUSTOMDRAW *)lp)->dwDrawStage == CDDS_PREERASE || ((const NMCUSTOMDRAW *)lp)->dwDrawStage == CDDS_PREPAINT)
                draw_switch((const NMCUSTOMDRAW *)lp);
            return CDRF_SKIPDEFAULT;
        }
        break;
    }
    case WM_LBUTTONDOWN: /* a switch can be pressed anywhere in its line */
        for (int k = 0; k < row_count; k++) {
            POINT at = {GET_X_LPARAM(lp), GET_Y_LPARAM(lp)};
            int s = rows[k].setting;
            if (s >= 0 && is_switch(s) && usable(s) && PtInRect(&rows[k].at, at)) {
                SetFocus(item(FIRST + s));
                SendMessageW(item(FIRST + s), BM_CLICK, 0, 0);
            }
        }
        return 0;
    case WM_COMMAND:
        if (id == NAV && HIWORD(wp) == LBN_SELCHANGE) {
            LRESULT n = SendMessageW(item(NAV), LB_GETCURSEL, 0, 0);
            now = n < 0 ? now : (int)SendMessageW(item(NAV), LB_GETITEMDATA, (WPARAM)n, 0);
            layout();
        }
        if (id == DISC_PICK)
            pick_disc();
        if (id == STANDARD)
            standard();
        if (i < 0 || i >= setting_count || i >= MOST)
            return 0;
        if (is_switch(i)) {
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
            if (settings[i].value == &opt_graphics)
                show_values(); /* some are only for modern graphics */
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
    metrics.lfMessageFont.lfWeight = FW_SEMIBOLD;
    bold = CreateFontIndirectW(&metrics.lfMessageFont);
    metrics.lfMessageFont.lfHeight = metrics.lfMessageFont.lfHeight * 5 / 3;
    large = CreateFontIndirectW(&metrics.lfMessageFont);
    c.hInstance = GetModuleHandleW(NULL);
    c.hCursor = LoadCursorW(NULL, IDC_ARROW);
    RegisterClassW(&c);
    return CreateWindowExW(WS_EX_CONTROLPARENT, L"cb2_settings", L"", WS_CHILD | WS_CLIPCHILDREN, 0, 0, 10, 10, parent, NULL,
                           c.hInstance, NULL);
}

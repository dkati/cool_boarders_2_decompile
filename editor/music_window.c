/* The playlist in the workshop, below the settings of the music: tick the songs, put them in order, add music files, listen to them.
 * Every change is kept at once, but a running game keeps the list it has read at its start. */
#define UNICODE /* the macros of commctrl.h */
#include <windows.h>
#include <commctrl.h>
#include <commdlg.h>
#include <shellapi.h>
#include <stdio.h>
#include <stdlib.h>
#include "../port/music.h"
#include "editor.h"

void setting_changed(const int *value); /* settings.c */

enum { LIST = 100, ADD, REMOVE, UP, DOWN, PLAY, RACES, MENUS, SHUFFLE, HINT, CHECK_PLAY = 1 };
enum { PATHS = 65536 }; /* room for what is picked at once */

static const struct { int id; const wchar_t *kind, *text; DWORD style; } items[] = {
    {LIST, WC_LISTVIEWW, L"", WS_BORDER | WS_TABSTOP | LVS_REPORT | LVS_SHOWSELALWAYS | LVS_NOSORTHEADER},
    {ADD, L"BUTTON", L"&Add songs...", WS_TABSTOP},
    {REMOVE, L"BUTTON", L"&Remove", WS_TABSTOP},
    {UP, L"BUTTON", L"Move &up", WS_TABSTOP},
    {DOWN, L"BUTTON", L"Move &down", WS_TABSTOP},
    {PLAY, L"BUTTON", L"&Listen", WS_TABSTOP},
    {RACES, L"BUTTON", L"Play this list in ra&ces", WS_TABSTOP | BS_AUTOCHECKBOX},
    {MENUS, L"BUTTON", L"Play it in the main &menus too", WS_TABSTOP | BS_AUTOCHECKBOX},
    {SHUFFLE, L"BUTTON", L"&Shuffle", WS_TABSTOP | BS_AUTOCHECKBOX},
    {HINT, L"STATIC", L"", SS_LEFT},
};
enum { ITEMS = sizeof items / sizeof items[0] };

static HWND win, list;
static HFONT font, bold;
static int dpi = 96;
static Song songs[MAX_SONGS];
static int count;
static int changed;        /* the list, and it is not kept yet */
static int old_game;       /* it runs, with the list from before a change */
static int filling;        /* the list is being filled: its messages are not the player's */

static UINT(WINAPI *drag_query)(HDROP, UINT, LPWSTR, UINT);
static void(WINAPI *drag_finish)(HDROP);

static int px(int n) { return MulDiv(n, dpi, 96); }
static HWND item(int id) { return GetDlgItem(win, id); }

/* ---- the list ------------------------------------------------------------------ */
static const wchar_t *file_part(const wchar_t *path)
{
    const wchar_t *a = wcsrchr(path, L'\\'), *b = wcsrchr(path, L'/');
    return a || b ? (a > b ? a : b) + 1 : path;
}

static void show_row(int i)
{
    wchar_t name[MAX_PATH], from[MAX_PATH];
    const Song *s = &songs[i];
    if (s->path) {
        const wchar_t *file = file_part(s->path), *dot = wcsrchr(file, L'.');
        _snwprintf(name, MAX_PATH, L"%.*ls", dot ? (int)(dot - file) : (int)wcslen(file), file);
        int end = (int)(file - s->path) - 1, begin = end;
        while (begin > 0 && s->path[begin - 1] != L'\\' && s->path[begin - 1] != L'/')
            begin--; /* only the name of its folder */
        if (GetFileAttributesW(s->path) == INVALID_FILE_ATTRIBUTES)
            wcscpy(from, L"(not found)");
        else
            _snwprintf(from, MAX_PATH, L"%.*ls", end > begin ? end - begin : 0, s->path + (begin > 0 ? begin : 0));
    } else {
        _snwprintf(name, MAX_PATH, L"%hs", music_track_name(s->track));
        wcscpy(from, s->track > 200 ? L"Cool Boarders 2, Europe" : s->track > 100 ? L"Cool Boarders 2, Japan" : L"Cool Boarders 2");
    }
    name[MAX_PATH - 1] = from[MAX_PATH - 1] = 0;
    filling++;
    ListView_SetItemText(list, i, 0, name);
    ListView_SetItemText(list, i, 1, from);
    ListView_SetCheckState(list, i, s->on);
    filling--;
}

static void new_row(int i)
{
    LVITEMW v = {.mask = LVIF_TEXT, .iItem = i, .pszText = (wchar_t *)L""};
    filling++;
    ListView_InsertItem(list, &v);
    filling--;
    show_row(i);
}

static int selected(int i) { return ListView_GetItemState(list, i, LVIS_SELECTED) != 0; }

static void select_row(int i, int on)
{
    ListView_SetItemState(list, i, on ? LVIS_SELECTED : 0, LVIS_SELECTED);
}

static void update_buttons(void)
{
    int own = 0, any = 0;
    for (int i = 0; i < count; i++)
        if (selected(i)) {
            any++;
            own |= songs[i].path != NULL;
        }
    EnableWindow(item(REMOVE), own);
    EnableWindow(item(UP), any && !selected(0));
    EnableWindow(item(DOWN), any && !selected(count - 1));
    EnableWindow(item(PLAY), any == 1 || music_previewing());
    SetWindowTextW(item(PLAY), music_previewing() ? L"S&top" : L"&Listen");
}

static int is_music(const wchar_t *path)
{
    static const wchar_t *const kinds[] = {L".mp3", L".m4a", L".aac", L".wma", L".flac", L".wav"};
    const wchar_t *dot = wcsrchr(file_part(path), L'.');
    for (unsigned i = 0; dot && i < sizeof kinds / sizeof kinds[0]; i++)
        if (!_wcsicmp(dot, kinds[i]))
            return 1;
    return 0;
}

static int add_song(const wchar_t *path)
{
    if (count >= MAX_SONGS || !is_music(path))
        return 0;
    for (int i = 0; i < count; i++)
        if (songs[i].path && !_wcsicmp(songs[i].path, path))
            return 0;
    songs[count] = (Song){_wcsdup(path), 0, 1};
    new_row(count++);
    changed = 1;
    return 1;
}

static void songs_added(int n)
{
    if (!n)
        return;
    SendMessageW(item(RACES), BM_SETCHECK, BST_CHECKED, 0); /* who adds songs wants to hear them */
    for (int i = 0; i < count; i++)
        select_row(i, i >= count - n);
    ListView_EnsureVisible(list, count - 1, FALSE);
    update_buttons();
}

static void pick_songs(void)
{
    static wchar_t paths[PATHS];
    wchar_t path[MAX_PATH * 4];
    OPENFILENAMEW o = {.lStructSize = sizeof o};
    int n = 0;
    paths[0] = 0;
    o.hwndOwner = win;
    o.lpstrFilter = L"Music (*.mp3, *.m4a, *.wma, *.flac, *.wav)\0*.mp3;*.m4a;*.aac;*.wma;*.flac;*.wav\0";
    o.lpstrFile = paths;
    o.nMaxFile = PATHS;
    o.lpstrTitle = L"Add songs to the playlist";
    o.Flags = OFN_FILEMUSTEXIST | OFN_HIDEREADONLY | OFN_NOCHANGEDIR | OFN_ALLOWMULTISELECT | OFN_EXPLORER;
    HMODULE m = LoadLibraryA("comdlg32.dll"); /* not linked, see disc.c */
    BOOL(WINAPI *open)(OPENFILENAMEW *) = m ? (void *)GetProcAddress(m, "GetOpenFileNameW") : NULL;
    DWORD(WINAPI *error)(void) = m ? (void *)GetProcAddress(m, "CommDlgExtendedError") : NULL;
    if (!open)
        return;
    if (!open(&o)) {
        if (error && error() == FNERR_BUFFERTOOSMALL)
            MessageBoxW(win, L"These are too many songs at once. Add them in smaller groups.", L"Music", MB_OK);
        return;
    }
    const wchar_t *name = paths + wcslen(paths) + 1;
    if (!*name) { /* one song: the whole path. Several: the folder, then their names */
        n = add_song(paths);
    } else {
        for (; *name; name += wcslen(name) + 1) {
            size_t end = wcslen(paths);
            _snwprintf(path, MAX_PATH * 4, L"%ls%ls%ls", paths, end && paths[end - 1] == L'\\' ? L"" : L"\\", name);
            path[MAX_PATH * 4 - 1] = 0;
            n += add_song(path);
        }
    }
    songs_added(n);
}

static void dropped(HDROP drop)
{
    wchar_t path[MAX_PATH * 4];
    int n = 0;
    UINT files = drag_query(drop, 0xFFFFFFFF, NULL, 0);
    for (UINT i = 0; i < files; i++)
        if (drag_query(drop, i, path, MAX_PATH * 4))
            n += add_song(path);
    drag_finish(drop);
    songs_added(n);
}

static void remove_songs(void) /* the game's own stay in the list */
{
    int at = -1;
    for (int i = count - 1; i >= 0; i--) {
        if (!selected(i) || !songs[i].path)
            continue;
        free(songs[i].path);
        memmove(&songs[i], &songs[i + 1], sizeof songs[0] * (size_t)(count - i - 1));
        count--;
        filling++;
        ListView_DeleteItem(list, i);
        filling--;
        changed = 1;
        at = i;
    }
    if (at >= 0 && count)
        select_row(at < count ? at : count - 1, 1);
    update_buttons();
}

static void move_songs(int by) /* -1 or 1 */
{
    if (!count || selected(by < 0 ? 0 : count - 1))
        return;
    for (int k = 0; k < count; k++) {
        int i = by < 0 ? k : count - 1 - k, to = i + by;
        if (!selected(i))
            continue;
        Song s = songs[i];
        songs[i] = songs[to];
        songs[to] = s;
        show_row(i);
        show_row(to);
        select_row(i, 0);
        select_row(to, 1);
        ListView_EnsureVisible(list, to, FALSE);
        changed = 1;
    }
    update_buttons();
}

static void try_song(void)
{
    int i = ListView_GetNextItem(list, -1, LVNI_SELECTED);
    if (music_previewing()) {
        music_preview(NULL);
    } else if (i >= 0) {
        music_preview(&songs[i]);
    }
    update_buttons();
}

/* ---- the window ------------------------------------------------------------------ */
static void arrange(void)
{
    RECT r;
    GetClientRect(win, &r);
    int gap = px(10), w = px(120), h = px(28), line = px(22);
    int below = r.bottom - 2 * line - px(8), x = r.right - w, y = 0;
    MoveWindow(list, 0, 0, x - gap, below, TRUE);
    ListView_SetColumnWidth(list, 1, LVSCW_AUTOSIZE_USEHEADER);
    for (int id = ADD; id <= PLAY; id++, y += h + px(6))
        MoveWindow(item(id), x, y, w, h, TRUE);
    MoveWindow(item(HINT), 0, below + px(8), r.right, line, TRUE);
    x = 0;
    for (int id = RACES; id <= SHUFFLE; x += px(id == RACES ? 180 : 220), id++) /* beside each other */
        MoveWindow(item(id), x, below + px(8) + line, px(id == RACES ? 170 : 210), line, TRUE);
}

static void set_option(int id, int *option)
{
    int on = SendMessageW(item(id), BM_GETCHECK, 0, 0) == BST_CHECKED;
    if (on == *option)
        return;
    *option = on;
    InvalidateRect(GetParent(win), NULL, FALSE); /* says whether the playlist is on */
    setting_changed(option);
    changed = 1;
}

static void keep(void)
{
    set_option(RACES, &opt_playlist);
    set_option(MENUS, &opt_playlist_menus);
    set_option(SHUFFLE, &opt_playlist_mix);
    if (changed)
        music_set_list(songs, count);
}

/* The game is open: a change only reaches it when it is started again */
static void hint(void)
{
    if (!FindWindowA("cb2", NULL))
        old_game = 0;
    SendMessageW(item(HINT), WM_SETFONT, (WPARAM)(old_game ? bold : font), 0);
    SetWindowTextW(item(HINT), old_game ? L"The game is running with the old music. Close it and start it again to hear the changes."
                                        : L"Only ticked songs are played. You can also drop music files here. The game takes the list when it starts.");
}

static void show_options(void)
{
    SendMessageW(item(RACES), BM_SETCHECK, (WPARAM)opt_playlist, 0);
    SendMessageW(item(MENUS), BM_SETCHECK, (WPARAM)opt_playlist_menus, 0);
    SendMessageW(item(SHUFFLE), BM_SETCHECK, (WPARAM)opt_playlist_mix, 0);
}

static void show_all(void)
{
    filling++;
    ListView_DeleteAllItems(list);
    for (int i = 0; i < count; i++)
        new_row(i);
    show_options();
    filling--;
    update_buttons();
}

static void create(void)
{
    LVCOLUMNW c = {.mask = LVCF_TEXT | LVCF_WIDTH};
    for (int i = 0; i < ITEMS; i++) {
        HWND h = CreateWindowExW(0, items[i].kind, items[i].text, WS_CHILD | WS_VISIBLE | items[i].style, 0, 0, 10, 10,
                                 win, (HMENU)(INT_PTR)items[i].id, GetModuleHandleW(NULL), NULL);
        SendMessageW(h, WM_SETFONT, (WPARAM)font, TRUE);
    }
    list = item(LIST);
    ListView_SetExtendedListViewStyle(list, LVS_EX_CHECKBOXES | LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER);
    c.pszText = (wchar_t *)L"Song";
    c.cx = px(230);
    ListView_InsertColumn(list, 0, &c);
    c.pszText = (wchar_t *)L"From";
    c.cx = px(200);
    ListView_InsertColumn(list, 1, &c);
    hint();
    show_all();
    arrange();
    SetTimer(win, CHECK_PLAY, 300, NULL); /* the song that is tried may end */
}

static LRESULT handle(HWND h, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg) {
    case WM_CREATE:
        win = h;
        filling++; /* nothing is the player's yet */
        create();
        filling--;
        return 0;
    case WM_SIZE:
        arrange();
        return 0;
    case WM_TIMER: {
        static int was;
        if (was != music_previewing())
            update_buttons();
        was = music_previewing();
        if (old_game && !FindWindowA("cb2", NULL))
            hint();
        return 0;
    }
    case WM_DROPFILES:
        if (drag_query && drag_finish)
            dropped((HDROP)wp);
        return 0;
    case WM_NOTIFY: {
        const NMLISTVIEW *n = (const NMLISTVIEW *)lp;
        if (n->hdr.idFrom != LIST || filling)
            break;
        if (n->hdr.code == LVN_ITEMCHANGED && n->iItem >= 0 && n->iItem < count) {
            int on = ListView_GetCheckState(list, n->iItem) != 0;
            if ((n->uNewState ^ n->uOldState) & LVIS_STATEIMAGEMASK && on != songs[n->iItem].on) {
                songs[n->iItem].on = on;
                changed = 1;
            }
            if ((n->uNewState ^ n->uOldState) & LVIS_SELECTED)
                update_buttons();
        } else if (n->hdr.code == LVN_KEYDOWN && ((const NMLVKEYDOWN *)lp)->wVKey == VK_DELETE) {
            remove_songs();
        }
        return 0;
    }
    case WM_COMMAND:
        switch (LOWORD(wp)) {
        case ADD: pick_songs(); break;
        case REMOVE: remove_songs(); break;
        case UP: move_songs(-1); break;
        case DOWN: move_songs(1); break;
        case PLAY: try_song(); break;
        }
        return 0;
    }
    return DefWindowProcW(h, msg, wp, lp);
}

static LRESULT CALLBACK wndproc(HWND h, UINT msg, WPARAM wp, LPARAM lp)
{
    LRESULT r = handle(h, msg, wp, lp);
    if (!filling && (msg == WM_COMMAND || msg == WM_NOTIFY || msg == WM_DROPFILES)) {
        keep();
        if (changed && FindWindowA("cb2", NULL)) {
            old_game = 1;
            hint();
        }
        changed = 0;
    }
    return r;
}

static void prepare(void)
{
    static int ready;
    HMODULE shell, common;
    BOOL(WINAPI *init)(const INITCOMMONCONTROLSEX *);
    const INITCOMMONCONTROLSEX kinds = {sizeof kinds, ICC_LISTVIEW_CLASSES | ICC_STANDARD_CLASSES};
    shell = LoadLibraryA("shell32.dll");
    common = LoadLibraryA("comctl32.dll");
    if (common && (init = (void *)GetProcAddress(common, "InitCommonControlsEx")))
        init(&kinds);
    if (shell) {
        drag_query = (void *)GetProcAddress(shell, "DragQueryFileW");
        drag_finish = (void *)GetProcAddress(shell, "DragFinish");
    }
    if (!ready) {
        NONCLIENTMETRICSW f = {.cbSize = sizeof f};
        WNDCLASSW c = {.lpfnWndProc = wndproc, .lpszClassName = L"cb2_music"};
        HDC dc = GetDC(NULL);
        dpi = GetDeviceCaps(dc, LOGPIXELSX);
        ReleaseDC(NULL, dc);
        if (SystemParametersInfoW(SPI_GETNONCLIENTMETRICS, sizeof f, &f, 0))
            font = CreateFontIndirectW(&f.lfMessageFont);
        f.lfMessageFont.lfWeight = FW_BOLD;
        bold = CreateFontIndirectW(&f.lfMessageFont);
        c.hInstance = GetModuleHandleW(NULL);
        c.hCursor = LoadCursorW(NULL, (LPCWSTR)IDC_ARROW);
        c.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
        RegisterClassW(&c);
        ready = 1;
    }
    count = music_get_list(songs);
}

HWND music_window(HWND parent)
{
    prepare();
    return CreateWindowExW(WS_EX_ACCEPTFILES | WS_EX_CONTROLPARENT, L"cb2_music", L"", WS_CHILD | WS_CLIPCHILDREN, 0, 0, 10, 10,
                           parent, NULL, GetModuleHandleW(NULL), NULL);
}

void music_page_show(int on) /* it is looked at, or not any more */
{
    if (on)
        show_options();
    else if (music_previewing())
        music_preview(NULL);
}

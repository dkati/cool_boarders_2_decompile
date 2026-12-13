/* The player's own boards, made with the board editor (editor/): the files boards/NAME.board. The one
 * in use is in the PS1's memory where its board editor left it: the game's menu and races
 * (src/ovl/main_sel.c, Course_Load) take the picture from there. */
#include "runtime.h"
#include "board_file.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

enum { MAX_BOARDS = 200 };
#define COLOURS_AT 0x801F1E00u
#define POINTS_AT 0x801F2000u
static struct { wchar_t name[MAX_PATH]; int style; } boards[MAX_BOARDS];
static int count, now = -1;
static wchar_t now_name[MAX_PATH];

static int in_order(const void *a, const void *b) { return _wcsicmp(a, b); }

static int load(int n, Board *b)
{
    wchar_t path[MAX_PATH + 16];
    _snwprintf(path, MAX_PATH + 16, BOARD_FOLDER L"\\%ls", boards[n].name);
    path[MAX_PATH + 15] = 0;
    return board_read(b, path);
}

/* Use board n. Returns 4 * style + type, or -1 if its file is not there any more */
s32 port_own_board_use(s32 n)
{
    Board b;
    if (n < 0 || n >= count || !load(n, &b))
        return -1;
    memcpy((void *)(uptr)COLOURS_AT, b.colours, sizeof b.colours);
    memcpy((void *)(uptr)POINTS_AT, b.points, sizeof b.points);
    now = n;
    wcscpy(now_name, boards[n].name);
    return b.style * 4 + b.type;
}

/* Look for the files; the board in use stays the same one if it is still there. Returns its kind, or
   -1 if there are no boards */
s32 port_own_boards_find(void)
{
    WIN32_FIND_DATAW d;
    Board b;
    HANDLE h = FindFirstFileW(BOARD_FOLDER L"\\*" BOARD_EXT, &d);
    count = 0;
    now = -1;
    if (h == INVALID_HANDLE_VALUE)
        return -1;
    do {
        wcscpy(boards[count].name, d.cFileName);
        if (load(count, &b))
            boards[count++].style = b.style;
    } while (count < MAX_BOARDS && FindNextFileW(h, &d));
    FindClose(h);
    qsort(boards, (size_t)count, sizeof boards[0], in_order);
    for (int i = 0; i < count; i++)
        if (!_wcsicmp(boards[i].name, now_name))
            return port_own_board_use(i);
    return port_own_board_use(0);
}

s32 port_own_board_now(void) { return now; }

/* The first board of a style, or -1 */
s32 port_own_board_first(s32 style)
{
    for (int i = 0; i < count; i++)
        if (boards[i].style == style)
            return i;
    return -1;
}

/* The next one of the same style (way 1 or -1), or -1 */
s32 port_own_board_next(s32 way)
{
    for (int i = now + way; now >= 0 && i >= 0 && i < count; i += way)
        if (boards[i].style == boards[now].style)
            return i;
    return -1;
}

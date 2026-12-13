/* Start of the board editor. It works in the same folder as the game (saves, settings, boards) */
#include <windows.h>
#include <shellapi.h>
#include <stdio.h>
#include "editor.h"

static int exists(const wchar_t *dir, const wchar_t *name)
{
    wchar_t p[MAX_PATH * 2];
    _snwprintf(p, MAX_PATH * 2, L"%ls\\%ls", dir, name);
    p[MAX_PATH * 2 - 1] = 0;
    return GetFileAttributesW(p) != INVALID_FILE_ATTRIBUTES;
}

/* The same rule as in port/disc.c: the current folder, or beside the exe or up to 3 folders above */
static int players_folder(const wchar_t *dir)
{
    return exists(dir, L"cb2.ini") || exists(dir, L"saves") || exists(dir, L"original_rom");
}

static void find_folder(void)
{
    wchar_t own[MAX_PATH], dir[MAX_PATH], *slash;
    if (players_folder(L".") || !GetModuleFileNameW(NULL, own, MAX_PATH - 1))
        return;
    own[MAX_PATH - 1] = 0;
    if (!(slash = wcsrchr(own, L'\\')))
        return;
    *slash = 0;
    wcscpy(dir, own);
    for (int i = 0; i < 4; i++) {
        if (players_folder(dir)) {
            SetCurrentDirectoryW(dir);
            return;
        }
        if (!(slash = wcsrchr(dir, L'\\')))
            break;
        *slash = 0;
    }
    SetCurrentDirectoryW(own);
}

int WINAPI WinMain(HINSTANCE i, HINSTANCE before, LPSTR line, int show)
{
    wchar_t path[MAX_PATH] = L"";
    int n = 0;
    MSG m;
    (void)i, (void)before, (void)line, (void)show;
    wchar_t **arg = CommandLineToArgvW(GetCommandLineW(), &n);
    if (arg && n > 1 && !GetFullPathNameW(arg[1], MAX_PATH, path, NULL)) /* before the folder changes */
        path[0] = 0;
    find_folder();
    outlines_make();
    game_files();
    if (!editor_open(path[0] ? path : NULL))
        return 1;
    while (GetMessageW(&m, NULL, 0, 0) > 0)
        if (!editor_message(&m)) {
            TranslateMessage(&m);
            DispatchMessageW(&m);
        }
    return 0;
}

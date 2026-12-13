/* Start of the workshop. It works in the same folder as the game (saves, settings, boards, playlist) */
#include <windows.h>
#include <shellapi.h>
#include "editor.h"
#include "../port/settings.h"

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
    if (!workshop_open(path[0] ? path : NULL))
        return 1;
    while (GetMessageW(&m, NULL, 0, 0) > 0)
        if (!workshop_message(&m)) {
            TranslateMessage(&m);
            DispatchMessageW(&m);
        }
    return 0;
}

/* Start-up: find the folder with the player's files and the disc image, and take the game's
 * program from the image. The image is, in this order: CB2_DISC, a file dropped on the exe, the
 * one named in cb2.ini, the one in original_rom/usa, or what the player picks (kept in cb2.ini). */
#include "runtime.h"
#include <windows.h>
#include <commdlg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void cd_set_image(FILE *f);                          /* cdrom.c */
void sound_set_tracks(wchar_t *const *paths, int count); /* sound.c */
int cd_read_file(const char *name, u8 *out, u32 max); /* size, or -1 */

#include "settings.h"
#include "killing_session.h"
enum { EXE_SIZE = 266240 };
#define EXE_HASH 0x49E5F3C0u /* FNV-1a of SCUS_943.58, the version this port was made from */

u8 disc_exe[EXE_SIZE];

/* Use this image. NULL = good, otherwise what is wrong with it */
static const char *use_image(const wchar_t *path)
{
    static const u8 sync[12] = {0, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 0};
    u8 head[12];
    u32 hash = 0x811C9DC5u;
    if (!disc_find_files(path))
        return "This .cue file does not name a track file.";
    path = disc_files[0];
    FILE *f = _wfopen(path, L"rb");
    if (!f)
        return "The disc image cannot be opened.";
    if (fread(head, 1, 12, f) != 12 || memcmp(head, sync, 12)) {
        fclose(f);
        return "This is not a complete copy of the disc's first track. Movies and music need a "
               ".bin with all data (usually with a .cue beside it).";
    }
    cd_set_image(f);
    int size = cd_read_file("\\SCUS_943.58;1", disc_exe, EXE_SIZE);
    for (int i = 0; i < size; i++)
        hash = (hash ^ disc_exe[i]) * 0x01000193u;
    if (size == EXE_SIZE && hash == EXE_HASH) {
        sound_set_tracks(disc_files, disc_file_count);
        return NULL;
    }
    cd_set_image(NULL);
    fclose(f);
    return size < 0 ? "This is not the US version of Cool Boarders 2 (SCUS-94358)."
                    : "The game's program in this image is not the known US version.";
}

static int ask(wchar_t *path)
{
    OPENFILENAMEW o = {0};
    path[0] = 0;
    o.lStructSize = sizeof o;
    o.lpstrFilter = L"Disc image (*.cue, *.bin)\0*.cue;*.bin;*.img\0All files\0*.*\0";
    o.lpstrFile = path;
    o.nMaxFile = PATH_LONG;
    o.lpstrTitle = L"Choose your Cool Boarders 2 disc image";
    o.Flags = OFN_FILEMUSTEXIST | OFN_HIDEREADONLY | OFN_NOCHANGEDIR;
    /* not linked: at program start its DLLs would take the addresses the game needs */
    HMODULE m = LoadLibraryA("comdlg32.dll");
    BOOL(WINAPI *open)(OPENFILENAMEW *) = m ? (void *)GetProcAddress(m, "GetOpenFileNameW") : NULL;
    return open && open(&o);
}

/* 1 = there is an image and disc_exe has the program */
int disc_start(const char *dropped)
{
    wchar_t path[PATH_LONG], ini[PATH_LONG];
    const char *env = getenv("CB2_DISC"), *wrong;
    int named = 1, save = 0;
    if (!env && dropped) { /* before the folder changes */
        wchar_t rel[PATH_LONG];
        if (!MultiByteToWideChar(CP_ACP, 0, dropped, -1, rel, PATH_LONG) ||
            !GetFullPathNameW(rel, PATH_LONG, path, NULL))
            return 0;
        save = 1;
    }
    find_folder();
    int in_ini = settings_read(ini);
    if (env)
        MultiByteToWideChar(CP_ACP, 0, env, -1, path, PATH_LONG);
    else if (!dropped) {
        wcscpy(path, in_ini ? ini : DEFAULT_IMAGE);
        named = in_ini;
    }
    while ((wrong = use_image(path))) {
        fprintf(stderr, "disc image %ls: %s\n", path, wrong);
        if (getenv("CB2_HEADLESS"))
            return 0;
        if (named)
            MessageBoxA(NULL, wrong, "Cool Boarders 2", MB_OK | MB_ICONWARNING);
        if (!ask(path))
            return 0;
        named = save = 1;
    }
    if (save)
        settings_disc(path);
    else
        settings_complete();
    ks_start();
    return 1;
}

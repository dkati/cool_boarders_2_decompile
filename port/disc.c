/* Start-up: find the folder with the player's files and the disc image, and take the game's
 * program from the image. The image is, in this order: CB2_DISC, a file dropped on the exe, the
 * one named in cb2.ini, one that discs.c finds, or what the player puts into the folder or picks
 * at the first start (first_start.c). One that was dropped or picked is kept in cb2.ini. */
#include "runtime.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "discs.h"

void cd_set_image(FILE *f);                          /* cdrom.c */
void sound_set_tracks(const Disc *d);                /* sound.c */
int cd_read_file(const char *name, u8 *out, u32 max); /* size, or -1 */

#include "settings.h"
#include "killing_session.h"
#include "first_start.h"
enum { EXE_SIZE = 266240 };
#define EXE_HASH 0x49E5F3C0u /* FNV-1a of SCUS_943.58, the version this port was made from */

u8 disc_exe[EXE_SIZE];

/* Is this file the disc that the game needs? NULL = yes, otherwise what is wrong with it */
static const char *look_at(const wchar_t *path)
{
    Disc d = {0};
    int kind = disc_open(&d, path), there = d.tracks && d.track[0].there;
    disc_forget(&d);
    return kind == DISC_US && there ? NULL
         : kind == DISC_JAPAN ? "This is the Japanese version, Killing Session. The game needs the US version of Cool Boarders 2 (SCUS-94358) too."
         : kind == DISC_EUROPE ? "This is the European version. The game needs the US version of Cool Boarders 2 (SCUS-94358) too."
         : kind == DISC_US ? "The .bin file of the first track, which this .cue names, is not there."
         : "This is not a complete image of the US version of Cool Boarders 2 (SCUS-94358). It has to be a .cue with its "
           ".bin files, or one .bin. An .iso usually has no music and only a part of the videos, so it cannot be used.";
}

/* Use the image that discs.c has found */
static const char *use_disc(void)
{
    u32 hash = 0x811C9DC5u;
    FILE *f = disc_data(DISC_US);
    if (!f)
        return "The disc image cannot be opened.";
    cd_set_image(f);
    int size = cd_read_file("\\SCUS_943.58;1", disc_exe, EXE_SIZE);
    for (int i = 0; i < size; i++)
        hash = (hash ^ disc_exe[i]) * 0x01000193u;
    if (size == EXE_SIZE && hash == EXE_HASH) {
        sound_set_tracks(&discs[DISC_US]);
        return NULL;
    }
    cd_set_image(NULL);
    fclose(f);
    return "The game's program in this image is not the known US version, or the image is damaged.";
}

/* 1 = there is an image and disc_exe has the program */
int disc_start(const char *dropped)
{
    wchar_t path[PATH_LONG] = L"", ini[PATH_LONG];
    const char *env = getenv("CB2_DISC"), *wrong = NULL;
    int save = 0, headless = getenv("CB2_HEADLESS") != NULL;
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
    else if (!dropped && in_ini)
        wcscpy(path, ini); /* if it is no longer there, another is looked for */
    if (env || dropped)
        wrong = look_at(path);
    if (!wrong) {
        discs_find(path[0] ? path : NULL);
        wrong = discs[DISC_US].tracks && discs[DISC_US].track[0].there ? use_disc() : "";
    }
    while (wrong) {
        fprintf(stderr, "disc image %ls: %s\n", path, wrong[0] ? wrong : "none was found");
        if (headless)
            return 0;
        if (wrong[0])
            MessageBoxA(NULL, wrong, "Cool Boarders 2", MB_OK | MB_ICONWARNING);
        int how = first_start(path, wrong[0] != 0);
        if (how == FIRST_QUIT)
            return 0;
        save = how == FIRST_PICKED;
        if (!save || !(wrong = look_at(path))) {
            discs_find(save ? path : NULL);
            wrong = use_disc();
        }
    }
    if (save)
        settings_disc(path);
    else
        settings_complete();
    ks_start();
    return 1;
}

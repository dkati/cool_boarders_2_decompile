/* Test of the playlist (port/music.c) without the game: plays the files that are named, and
 * tries the list. The window is in boardtest.c. See musictest.sh */
#include "runtime.h"
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "music.h"

const OverlayInfo *rt_current_overlay(void)
{
    static const OverlayInfo race = {.name = "free"};
    return &race;
}
int sound_has_track(int track) { return track == 4 || track == 5; }
int sound_read_track(int track, u32 sector, void *out) /* half a second: a sound of 100 * track a second */
{
    s16 *p = out;
    if (!sound_has_track(track) || sector >= 150 + 38)
        return 0;
    for (u32 i = 0; i < 588; i++)
        p[i * 2] = p[i * 2 + 1] = (s16)(8000 * sin(((sector - 150) * 588 + i) * 6.283185307 * 100 * track / 44100));
    return 1;
}

/* how often a second it goes up through 0, from what is ready */
static void hear(const char *what, double seconds)
{
    s32 before = 0, top = 0;
    int ups = 0, n = (int)(seconds * 44100), idle = 0;
    for (int i = 0; i < n;) {
        s32 l = 0x7FFFFF, r = 0;
        if (!music_next(&l, &r)) {
            printf("%-34s cannot be played\n", what);
            return;
        }
        if (l == 0x7FFFFF) { /* nothing ready */
            if (++idle > 3000)
                break;
            Sleep(1);
            continue;
        }
        l -= 0x7FFFFF;
        if (l < -1000) /* not the noise in an encoder's silence */
            before = l;
        if (l > 1000) {
            ups += before < 0;
            before = l;
        }
        top = abs(l) > top ? abs(l) : top;
        i++;
    }
    printf("%-34s %5.0f Hz, as loud as %d\n", what, ups / seconds, (int)top);
}

int main(int argc, char **argv)
{
    static Song list[MAX_SONGS];
    wchar_t path[1024];
    int n = 0;
    setvbuf(stdout, NULL, _IONBF, 0);
    music_init();
    printf("%d songs at first\n", music_get_list(list));
    for (int i = 1; i < argc; i++) {
        MultiByteToWideChar(CP_ACP, 0, argv[i], -1, path, 1024);
        Song s = {path, 0, 1};
        music_preview(&s);
        hear(argv[i], 0.9);
        list[n++] = (Song){_wcsdup(path), 0, 1};
    }
    music_preview(NULL);
    list[n++] = (Song){NULL, 4, 1};
    list[n++] = (Song){NULL, 5, 0};
    opt_playlist = 1;
    music_set_list(list + n - 2, 2);
    printf("takes 4: %d, the finish: %d\n", music_takes(4), music_takes(17));
    music_start(0);
    hear("track 4, over and over", 1.5);
    list[n - 1].on = 1;
    music_set_list(list, n);
    printf("%d songs in the end\n", music_get_list(list));
    return 0;
}

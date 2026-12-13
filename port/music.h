/* music.c: the player's own playlist, in place of the disc's music. The game only plays it; the workshop
 * (editor/music_window.c) changes it, and the game must be started again to have the changes */
#pragma once
#include "runtime.h"
#include <wchar.h>

typedef struct {
    wchar_t *path; /* a music file, or NULL: a track of the disc */
    int track;
    int on;        /* ticked: it is played */
} Song;
enum { MAX_SONGS = 1000 };

extern int opt_playlist, opt_playlist_menus, opt_playlist_mix; /* cb2.ini: playlist, ..._in_menus, ..._shuffle */

void music_init(void);
int music_get_list(Song *out);                /* a copy, for the window; how many */
void music_set_list(const Song *list, int n); /* and back: it is kept in playlist.m3u8 */
const char *music_track_name(int track);

int music_takes(int track);      /* does the playlist play instead of this track of the disc now? */
void music_start(int go_on);     /* go_on: the song that was stopped, else the next one */
void music_preview(const Song *s); /* this song only; NULL = silence */
int music_previewing(void);
int music_next(s32 *left, s32 *right); /* one sample for sound.c; 0 = not one song can be played */

/* sound.c */
int sound_read_track(int track, u32 sector, void *out); /* 2352 bytes of a track of the disc; 0 = its end */
int sound_has_track(int track);

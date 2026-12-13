/* music.c: the player's own playlist, in place of the disc's music; music_window.c: its window */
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
int music_reload(void);                       /* 1 = the file was another one */
const char *music_track_name(int track);

int music_takes(int track);      /* does the playlist play instead of this track of the disc now? */
void music_start(int go_on);     /* go_on: the song that was stopped, else the next one */
void music_preview(const Song *s); /* this song only; NULL = silence */
int music_previewing(void);
int music_next(s32 *left, s32 *right); /* one sample for sound.c; 0 = not one song can be played */

/* sound.c */
int sound_read_track(int track, u32 sector, void *out); /* 2352 bytes of a track of the disc; 0 = its end */
int sound_has_track(int track);
void sound_hold(int on);         /* the game waits: only the window's song is heard */
void sound_list_changed(void);

/* music_window.c */
void music_window_open(void *owner);
int music_window_wait(void); /* waits while the window is open; 1 = it was */
/* the same as a page of the workshop's window: every change is kept at once */
void *music_page_open(void *parent);
void music_page_show(int on); /* it is looked at, or not any more */

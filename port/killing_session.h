/* killing_session.c: what a second disc has, Cool Boarders 2 - Killing Session (the Japanese edition), when the
 * player has put its image into the folder killing_session */
#pragma once
#include "runtime.h"
#include <wchar.h>

/* Its sectors come after those of the game's own disc, for the game like one long disc: first its track of
 * data, then the songs that are not on the other. 449999 is the last place the PS1's format can say */
enum { KS_FIRST = 310000, KS_LAST = 449999 };
enum { KS_SONGS = 4, KS_TUNE = 22, KS_TRACK = 100 }; /* the game's tunes 22 to 25; tracks 102, 103, 115, 116 */
extern const u8 ks_songs[KS_SONGS];                  /* their tracks on it */

extern int opt_metres; /* cb2.ini */
extern int opt_ks_music, opt_ks_voices, opt_ks_loading, opt_ks_menus, opt_ks_movies; /* cb2.ini */

void ks_start(void);              /* disc.c: look for the disc */
int ks_there(void);
const char *ks_name(const char *name); /* cdrom.c: the file of that disc to use for this one, NULL = none */

/* cdrom.c */
void cd_set_second(FILE *f);
int cd_read_second(const char *name, u8 *out, u32 max); /* size, or -1 */
/* sound.c: adds one, returns the sector after it */
u32 sound_add_track(const wchar_t *path, int number, u32 start);

/* discs.c: the player's disc images, found by what is on them. The game and the workshop (editor/) share it. */
#pragma once
#include <stdint.h>
#include <stdio.h>
#include <wchar.h>

enum { DISC_US, DISC_JAPAN, DISC_EUROPE, DISC_COUNT };
enum { DISC_TRACKS = 21, DISC_MOST = 99, DISC_SECTOR = 2352 };

typedef struct { uint32_t sectors, crc; } DiscKnown; /* CRC-32 */
extern const DiscKnown disc_known[DISC_COUNT][DISC_TRACKS]; /* the tracks of good copies */
extern const int disc_known_tracks[DISC_COUNT];

typedef struct {
    wchar_t *path;        /* its file, which can have other tracks too */
    int there;            /* the file is */
    uint32_t from, count; /* sectors: where it begins in the file; how many, with the silent ones */
    uint32_t silent;      /* so many at its beginning are not in the file */
} DiscTrack;
typedef struct {
    int tracks; /* 0 = there is no such disc */
    DiscTrack track[DISC_MOST]; /* the first has the game's data, the others music */
} Disc;
extern Disc discs[DISC_COUNT];
extern int discs_packed; /* discs_find has seen a .zip, .chd or the like in IMAGES_FOLDER */
extern int discs_iso;    /* or an .iso with 2048 bytes a sector: without the music and a part of the movies */

/* Look for all three, in IMAGES_FOLDER and beside the game. us: the image that the player has chosen, or NULL */
void discs_find(const wchar_t *us);
int disc_open(Disc *d, const wchar_t *path); /* a .cue or .bin; returns which of the three it is, -1 = none */
void disc_forget(Disc *d);
FILE *disc_data(int which); /* its first track, NULL = not there */
int disc_complete(int which); /* all tracks are there, and nobody is still writing them */
int disc_read(FILE *f, const DiscTrack *t, uint32_t sector, void *out); /* 2352 bytes; 1 = good */

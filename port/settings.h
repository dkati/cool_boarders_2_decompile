/* settings.c: cb2.ini, the player's folder and the files of the disc image. The game and the workshop
 * (editor/) share it. */
#pragma once
#include <wchar.h>

enum { PATH_LONG = 1024 };
typedef struct {
    const char *name;
    int *value;
    const char *choices; /* value 0, 1, 2, ... */
    int in_ini, standard;
} Setting;
extern Setting settings[];
extern const int setting_count;
extern const char yes_no[]; /* the choices of a setting that is on or off */

void find_folder(void);            /* go to the folder with the player's files */
int settings_read(wchar_t *disc);  /* PATH_LONG characters; 1 = cb2.ini names a disc image */
void settings_complete(void);      /* add to the file what is missing in it */
void setting_changed(const int *value);
void settings_disc(const wchar_t *path); /* keep this image in the file */

extern wchar_t *disc_files[100];   /* in the disc's order: the first has the game's data, the others music */
extern int disc_file_count;
int disc_find_files(const wchar_t *path); /* a .cue or a .bin; returns how many */
extern wchar_t *second_files[100]; /* the same of the disc in JAPAN_FOLDER */
int disc_find_second(void);        /* returns how many, 0 = there is none */
extern wchar_t *europe_files[100]; /* the same of the disc in EUROPE_FOLDER */
int disc_find_europe(void);
/* where the player's disc images are, each in its folder */
#define IMAGES_FOLDER L"original_rom"
#define JAPAN_FOLDER IMAGES_FOLDER L"\\japan"
#define EUROPE_FOLDER IMAGES_FOLDER L"\\europe"
#define DEFAULT_IMAGE IMAGES_FOLDER L"\\usa\\Cool Boarders 2 (Track 01).bin"

/* settings.c: cb2.ini and the player's folder. The game and the workshop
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

#define IMAGES_FOLDER L"original_rom" /* for the player's disc images (discs.c) */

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
extern const char volume_steps[]; /* those of a volume: 0 to 100 percent in steps of 5 */
enum { VOLUME_STEPS = 20 };

void find_folder(void);            /* go to the folder with the player's files */
int settings_read(wchar_t *disc);  /* PATH_LONG characters; 1 = cb2.ini names a disc image */
void settings_complete(void);      /* add to the file what is missing in it */
void setting_changed(const int *value);
extern int opt_high_quality;       /* sets the five below with settings_quality */
void settings_quality(void);       /* smooth textures, smooth edges, HD pictures, smooth moves, half turn = opt_high_quality */
/* The player's name for the records: 4 of the game's letters, '?' = no letter there. "" = not chosen here yet, then
 * the one on the memory card is taken; "-" = no name */
enum { NAME_LETTERS = 4 };
extern char opt_name[NAME_LETTERS + 1];
extern const char name_letters[]; /* as in the game, which has pictures for the signs */
void settings_name(const char *name);

/* The graphics card to draw with, by its name from Windows (UTF-8); "" = Windows chooses, "auto" in the file */
enum { CARD_TEXT = 128 * 3 };
extern char opt_card[CARD_TEXT];
void settings_card(const char *name);

void settings_disc(const wchar_t *path); /* keep this image in the file */

#define IMAGES_FOLDER L"original_rom" /* for the player's disc images (discs.c) */

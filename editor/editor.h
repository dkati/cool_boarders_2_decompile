/* The workshop, a program of its own with a page for each part: boards (draw one for the game or make it
 * from a picture), clothes (jackets and pants for the riders), settings (cb2.ini, and the playlist of the music),
 * controls (keys and controllers) and a guide.
 * shell.c is the window with the tabs; window.c, clothes_page.c, settings_page.c, controls_page.c and guide_page.c are its pages, music_window.c is a part of the settings. All is tested
 * by tools/port/boardtest.c. */
#pragma once
#include "../port/board_file.h"
#include <stddef.h>

enum { SIDE_H = BOARD_H / 2, STYLES = 3, DESIGNS = 32, WHITE = 0x7FFF };

/* A board while it is edited: every point has a colour of its own (5 bits red, green, blue) */
typedef struct {
    int style, type;
    uint16_t p[BOARD_POINTS];
} Picture;

static inline int red(int c) { return (c & 31) * 255 / 31; }
static inline int green(int c) { return (c >> 5 & 31) * 255 / 31; }
static inline int blue(int c) { return (c >> 10 & 31) * 255 / 31; }
static inline uint16_t colour_of(int r, int g, int b) /* 0 to 255 each */
{
    return (uint16_t)((r * 31 + 127) / 255 | (g * 31 + 127) / 255 << 5 | (b * 31 + 127) / 255 << 10);
}

/* picture.c: side 0 is the top, 1 the bottom; y is 0 to 31 in a side. Nothing is drawn outside a side */
void picture_clear(Picture *p, int colour);
void draw_dot(Picture *p, int side, int x, int y, int size, int colour);
void draw_line(Picture *p, int side, int x0, int y0, int x1, int y1, int size, int colour);
void draw_box(Picture *p, int side, int x0, int y0, int x1, int y1, int size, int colour, int filled);
void draw_ellipse(Picture *p, int side, int x0, int y0, int x1, int y1, int size, int colour, int filled);
void draw_fill(Picture *p, int side, int x, int y, int colour);
void flip_side(Picture *p, int side, int upright); /* left to right, or up to down */
void copy_side(Picture *p, int from);
void swap_sides(Picture *p);
int count_colours(const Picture *p);               /* on the board, not outside its outline */

void picture_to_board(const Picture *p, Board *b); /* more than 255 colours: the nearest ones */
void picture_from_board(const Board *b, Picture *p);

/* The outlines of the three styles: 1 = a point of the board */
extern uint8_t outlines[STYLES][BOARD_POINTS];
void outlines_make(void); /* simple ones; game_files() puts the game's in their place */

/* A picture of any size: 4 bytes each, blue, green, red, how solid */
typedef struct { uint8_t *bgra; int w, h; } Image;
void image_free(Image *m);
int image_turn(Image *m); /* a quarter to the right */

/* Where an image is put on the board */
enum { ON_TOP, ON_BOTTOM, ON_BOTH, ACROSS }; /* ACROSS: one image, its upper half on the top */
typedef struct {
    int where;
    double x, y;     /* its middle, in points of the board (of the side) */
    double w, h;     /* its size in points */
    int dither;      /* mix dots of the colours there are, for photos */
} Place;
enum { COVER, WHOLE, STRETCH };
void place_fit(Place *a, const Image *m, int how);
void image_put(Picture *p, const Image *m, const Place *a);

/* image.c: Windows reads PNG, JPG, BMP, GIF and so on */
int image_load(Image *m, const wchar_t *path, int max); /* at most max points wide and high */
int picture_export(const Picture *p, const wchar_t *path); /* a PNG, 8 times as large */

/* files.c */
typedef struct { uint16_t p[DESIGNS][BOARD_POINTS]; } Designs;
void find_discs(void);            /* where the player's disc images are, port/discs.c */
void game_files(void);            /* that, and the outlines and the 32 designs, from the player's disc image */
/* a file of the game's disc, or (other 1) of the Japanese, (2) of the European one, if it is there and has this size.
 * The caller frees it */
uint8_t *game_file(int other, const char *folder, const char *name, unsigned size);
int disc_good(const wchar_t *path); /* is this image the US version of the game? */
extern Designs *designs;          /* NULL: no disc image was found */
int card_boards(const wchar_t *path, Board *out, int max); /* the boards on a PS1 memory card; -1 = no card */

/* shots.c: the title screen, the main menu or a loading picture of the American or (other 1) the Japanese version,
 * or (2) the title screen of the European one, 4 bytes a point: blue, green, red, nothing. 0 = that disc is not there */
enum { SHOT_TITLE, SHOT_MENU, SHOT_LOADING, SHOTS, SHOT_W = 320, SHOT_H = 240 };
/* the game's large letters, 16 x 16 each, 16 beside each other, from '0' on; 0 = nothing there. 0 = no disc */
enum { LETTER = 16, LETTERS_W = 256, LETTERS_H = 48 };
int shot_letters(uint32_t *out);
int shot_make(uint32_t *out, int what, int other, int random);

/* rider.c: a rider who does a trick, from the game's own files. The grabs are the numbers of their movements */
enum { SHIFTY = 0x17, SHUFFLE_GRAB, MUTE, INDY, METHOD, LIEN, STALEFISH, STIFFIE, NOSEBONE, TWEAK, MELANCHOLY, NOSE_GRAB, TAIL_GRAB };
enum { JAPAN_AIR = 101, ROCKET_AIR, ROAST_BEEF, CRAIL, NOSE_PRESS, TAIL_PRESS, BUTTER_SPIN }; /* the new grabs and presses (port/new_grabs.c) */
enum { TRICK_NONE, TRICK_JUMP, TRICK_BACKSIDE, TRICK_ROUND, TRICK_RAIL, /* backside: to the left when fakie */
       TRICK_SNOW, /* on the snow: a press (grab), the butter turns round once (spin 2 or -2) */
       TRICK_PIPE, TRICK_PIPE_LEFT, TRICK_PIPE_RIGHT };                  /* in the half pipe, on both walls or on one */
typedef struct {
    int kind, grab, second;
    int spin, flip; /* half turns to the right; turns over forwards. In the pipe: half turns more than are needed to
                       ride down again, < 0 = to the uphill side. There `second` is the grab on the other wall */
} Trick;
int rider_load(void); /* 0 = no disc */
void rider_draw(uint32_t *out, int w, int h, const Trick *trick, int n); /* picture n of 30 a second */

/* For the page of the clothes: a rider of port/clothes.h in the game's own jacket and trousers (from 0), as clothes_dress of
 * port/clothes.h wants the picture; and the rider in such a picture. 0 = no disc */
/* rivals.c: the last three of them, n from 0 */
int rival_clothes(int n, int jacket, int trousers, uint16_t *points, uint16_t *colours);
const uint8_t *rival_body(int n, const uint8_t *board); /* with the board of that model */

int rider_clothes(int rider, int jacket, int trousers, uint16_t *points, uint16_t *colours);
int rider_dressed(uint32_t *out, int w, int h, int rider, const uint16_t *points, const uint16_t *colours, const uint8_t *fine, int per, int turn, uint32_t behind); /* fine: as clothes_sharp, or NULL */

/* preview.c: the board in 3D; turn and tilt in radians. Returns the side that is seen */
int preview_draw(const Picture *p, uint32_t *out, int w, int h, double turn, double tilt, uint32_t behind);

#ifdef _WINDEF_
/* shell.c */
enum { SETTINGS_PAGE, BOARDS, CLOTHES_PAGE, CONTROLS_PAGE, GUIDE, PAGES }; /* in the order of the tabs */
extern HWND frame;
HWND workshop_open(const wchar_t *file); /* a board to begin with, or NULL */
int workshop_message(MSG *m);            /* 1 = it was a key of the window */
void workshop_page(int n);               /* look at this one */
void workshop_title(const wchar_t *board);

/* window.c: the page of the boards */
HWND board_page(HWND parent);
HMENU board_menu(void);
void board_open(const wchar_t *file);
int board_message(MSG *m);
int board_may_go(void);                  /* asks about a board that is not saved */

/* clothes_page.c */
HWND clothes_page(HWND parent);
void clothes_page_show(void);            /* with the files that are there now */

/* logo_window.c, see also logo_window.h */
int logo_take(const wchar_t *file);      /* this picture for the place that logo_open had */
void logo_close(void);
int logo_message(MSG *m);                /* 1 = it was a key for that window */

/* settings_page.c */
HWND settings_page(HWND parent);
void settings_page_show(void);           /* with what is in cb2.ini now */
int settings_message(MSG *m);            /* 1 = the wheel over a setting, which scrolls the page */

/* controls_page.c; a control is a CONTROL_ of port/controls.h */
HWND controls_page(HWND parent);
void controls_page_show(void);           /* with what is in cb2.ini now */
int controls_message(MSG *m);            /* 1 = it was the key that a line waits for */
void controls_pad_now(uint32_t pad);     /* these buttons are pressed on the controllers */
int is_control(int setting);             /* is it on that page? */
const wchar_t *control_key_text(int control), *control_pad_text(int control); /* what is chosen, in short */

/* disc_check.c: are the disc images complete and undamaged? */
enum { DISC_NEWS = 0x8000 + 20 /* the message to the page, from WM_APP on */ };
typedef enum { DISC_NONE, DISC_FOUND, DISC_GOOD, DISC_BAD } DiscState;
void disc_look(void);             /* which files are there, and their sizes */
void disc_check(HWND page);       /* read them all, beside the program's other work */
int disc_checking(void);
const wchar_t *disc_state(int which, DiscState *state);

/* name_box.c: the player's name, in the game's letters */
HWND name_box(HWND parent, int id, HFONT font);
void name_box_show(HWND w); /* it or the disc may have changed */

/* guide_page.c */
HWND guide_page(HWND parent);

/* music_window.c and, for its sound, music_page.c: the playlist, below the settings of the music */
HWND music_page(HWND parent);
HWND music_window(HWND parent);
void music_page_show(int on);
void music_page_disc(void);              /* another disc image was chosen */
#endif

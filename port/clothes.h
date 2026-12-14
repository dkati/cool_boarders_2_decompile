/* Jackets and trousers of one's own, made with the workshop (editor/clothes_page.c): files in the folder clothes,
 * NAME.jacket and NAME.pants, each for one rider. A file is text: it says the colours and the pattern
 * and has the player's pictures (cloth_picture.c), and the clothes are painted from that (clothes.c) over the folds of the game's own, by the workshop and by the game
 * (own_clothes.c). The first lines of rival_clothes.h say how the picture of a rider is cut. */
#pragma once
#include <stdint.h>
#include <stdio.h>
#include <wchar.h>

#define CLOTHES_FOLDER L"clothes"

/* ---- how a rider's picture is cut: the same for the first four riders and the rivals ---- */
enum { BODY, SLEEVES, HIPS, LEGS };
enum { CLOTH_PARTS = 10, HIPS_AT = 45 /* rows below the shoulder */, NICK_HEM = 15 };
typedef struct { uint8_t x, y, w, h, colours, kind, back; } ClothPart; /* back: of a sleeve the inner half */
extern const ClothPart cloth_at[CLOTH_PARTS];

/* A point of the clothes. Jacket: x from the middle (of the body -24 to 24, of a sleeve -8 to 8), y down from the
   shoulder. Trousers: y down from the hem, on the legs goes on from the hips; out: points from the outer seam.
   round: points round the body, sleeve or leg, size: how many there are */
typedef struct { float x, y, out, round, size; int kind, back; float per; /* how many are painted in one, in a row */ } Cloth;

float step(float from, float to, float x); /* 0 to 1, softly */
float wave(float x, float period);         /* 1 at 0, 0 half a period further */
float spots(float x, float y, float size, float wide, int seed); /* soft, the same again after `size` points */
int star(float x, float y, float size);    /* four long points */
int snowflake(float x, float y, float size);

/* 16 colours for count points: each new one is the point worst served so far, then all move to the middle of theirs */
void few_colours(const float (*p)[3], int count, int *which, float (*c)[3]);

/* The folds, 1 on the whole, are those of Nick's clothes: his colours are in ENEMY1.FBD (DATA/CHR), his picture in ENEMY2.FBD */
enum { ENEMY1_SIZE = 0x1A014, ENEMY2_SIZE = 0x8014 };
int cloth_folds(const uint8_t *enemy1, const uint8_t *enemy2); /* 1 = they are there */
float cloth_fold(int part, int x, int y);

/* ---- one's own ------------------------------------------------------------------------- */
enum { JACKET, PANTS, KINDS };
/* the riders, numbered as in the game's menu */
enum { R_YAGGI, R_JIN, R_CINDY, R_IRIN, R_BOSS, R_GRAY, R_SNOW, R_JICCHI, R_NICK, R_KELLY, OWN_RIDERS };
enum { OWN_COLOURS = 6, OWN_NAME = 64, ORIGINALS = 3 /* of the first four */ };
int clothes_originals(int rider, int kind); /* how many the game has */
enum { PLAIN, HOOPS, STRIPES, DIAGONAL, CHECKS, CHESS, ZIGZAG, DOTS, STARS, FLAKES, CAMOUFLAGE, FLAMES, FADE, PATTERNS };
enum { SMALL, NORMAL, LARGE, SIZES };

/* The player's own pictures. For trousers LOGO_FRONT is the outer side of the legs and LOGO_BACK the seat; Snowman has the
   front and the back of his body */
enum { LOGO_FRONT, LOGO_BACK, LOGO_SLEEVES, LOGO_ALL /* again and again, all over */, LOGOS };
enum { LOGO_MOST = 256 /* points wide and high */, LOGO_SMALLEST = 4, LOGO_LARGEST = 64 };
typedef struct ClothPicture { int w, h; uint8_t *bgra, *cut; struct ClothPicture *next, *half; } ClothPicture; /* cut: how solid without
   its ground; half: the same at half the size */
typedef struct {
    const ClothPicture *picture;     /* NULL: none */
    int x, y, size;                  /* in points of the cloth: from the middle of the place, and the longer side */
    int cut;                         /* without its ground */
} Logo;
const ClothPicture *cloth_picture(const uint8_t *bgra, int w, int h); /* stays there for good; NULL = no memory */
int cloth_picture_ground(const ClothPicture *m); /* 1 = it has one colour all around */
void cloth_logo(const Logo *l, float x, float y, float per, float *c); /* over the colour c (0 to 255), x and y
   from the middle of the place; per: as in Cloth */
void cloth_logo_all(const Logo *l, float x, float y, float around, float per, float *c);
typedef struct { int place, w, h, n; Logo logo; uint8_t *bgra; } ClothPictureRead; /* from zeros on: begin, its lines, end */
int cloth_picture_begin(ClothPictureRead *r, const char *line); /* 1 = such a line */
void cloth_picture_line(ClothPictureRead *r, const char *line, Logo *logos);
void cloth_picture_end(ClothPictureRead *r);
void cloth_picture_write(FILE *f, int place, const Logo *l);

typedef struct {
    int kind, rider, pattern, size;
    int colour[OWN_COLOURS]; /* 0xRRGGBB: three for the pattern, then of a jacket sleeves, collar and cuffs, zip;
                                of trousers stripe at the side, belt, knees */
    int has;                 /* a bit for each of the last three: without it the pattern goes on there */
    Logo logo[LOGOS];
} Clothes;

extern const uint8_t pattern_colours[PATTERNS]; /* how many it uses */
int clothes_has_part(int rider, int kind, int n); /* can colour n be seen on this rider? (a belt under a long jacket) */
int clothes_has_logo(int rider, int kind, int place); /* is there such a place? */
Logo clothes_new_logo(const Clothes *c, int place, const ClothPicture *m); /* in the middle of it */
void clothes_new(Clothes *c, int kind, int rider); /* white */
const wchar_t *clothes_ext(int kind);
int clothes_read(Clothes *c, const wchar_t *path, int kind); /* 1 = good */
int clothes_write(const Clothes *c, const wchar_t *path);

/* A picture of riders 0 to 6 on the disc (clothes_folder in DATA/CHR/FR): a header, 2 x 256 colours, then 128 x 256 points of 4 bits */
enum { WEAR_HEAD = 20, WEAR_W = 32, WEAR_H = 256, WEAR_COLOURS = 512, WEAR_SIZE = WEAR_HEAD + 2 * (WEAR_COLOURS + WEAR_W * WEAR_H) };
const char *clothes_folder(int rider);
void clothes_sheet(char *name, int rider, int jacket, int trousers); /* its name, 16 letters at most */

/* Paint them over a rider's picture, which has the original jacket `worn`. NULL = the original stays. After cloth_folds */
void clothes_dress(int rider, int worn, const Clothes *jacket, const Clothes *trousers, uint16_t *points, uint16_t *colours);

/* The same once more for the graphics card (video_clothes), without the PS1's 16 colours: `per` points in the place of one,
   so CLOTHES_W * per wide and WEAR_H * per high: red, green, blue, 255, or all 0 where there are no own clothes.
   menu: where the picture of the menu has them */
enum { CLOTHES_W = 4 * WEAR_W };
void clothes_sharp(int rider, int worn, const Clothes *jacket, const Clothes *trousers, int menu, int per, uint8_t *out);

/* From there into the picture of the menu and the awards: 128 x 256 points of 8 bits. Those of the first four have
   their first 256 colours for the upper 144 lines and the second for the others, the rest have only 256 */
void clothes_to_menu(int rider, const uint16_t *points, const uint16_t *colours, int jacket, int trousers, uint8_t *menu, uint16_t *menu_colours);

/* Grabs that the PS1 game does not have. Each is made from one of the game's own grabs: the same movement, with
 * some joints turned further, frame by frame, so that the hands end up on another place of the board. The game and the
 * workshop's guide use the same movements. */
#ifndef NEW_GRABS_H
#define NEW_GRABS_H
#include <stddef.h>
#include <stdint.h>
#include <wchar.h>

/* The movements are numbered after the game's 100: 101 to 104, and 42 further on when the rider rides fakie */
enum { NEW_GRABS = 4, NEW_GRAB_MOVE = 101, NEW_GRAB_FAKIE = 0x2A, GAME_MOVES = 101, GAME_GRABS = 13 };

/* Tricks on the snow, after the grabs: movements 105 to 107.
 * Front and back are those of the way he rides, so in fakie the Nose Press stands on the board's tail */
enum { NEW_PRESS = NEW_GRABS, NEW_NOSE_PRESS = NEW_PRESS, NEW_TAIL_PRESS, NEW_BUTTER, NEW_TRICKS, NEW_MOVES = NEW_TRICKS };

const char *new_grab_name(int k);      /* k: 0 to NEW_TRICKS - 1 */
int new_grab_points(int k);
const wchar_t *new_grab_keys(int k);   /* the buttons, for the guide */
int new_grab_base(int k, int fakie);   /* the game's movement it is made from; k < NEW_MOVES */

/* The movement n (NEW_GRAB_MOVE...) made from the game's movement `base` (Sony's TOD, as in the files: a header,
 * the number of frames and their places from its start, or, moved: their places in the memory). Snowman's body is
 * another, so he does the base grab. The result has the layout of the files; NULL if alloc gives no memory */
uint8_t *new_grab_make(const uint8_t *base, int moved, int n, void *(*alloc)(size_t));

/* Big air tricks, prepared in the crouch with X and Circle held, as fast as the game's flips and spins and as long as the
 * jump: the whole rider turns over on an axis of its own while the grabs go on. The Rodeo flips backwards, one and a
 * half times round for each flip; the Cork spins while it leans over and back up in every 720. In the jump's record
 * (src/ovl/rider.h): v = the trick, 1 or 2, + 16 x the grabs held while it turned, which multiply its points 1.5 and 2
 * times; count = the Rodeo's flips or the Cork's half turns */
enum { NEW_AIR_RODEO = 1, NEW_AIR_CORK, NEW_AIRS = NEW_AIR_CORK };
const char *new_air_name(int v, int count); /* "Double Rodeo 1080"; "" if none */
int new_air_points(int v, int count);
const wchar_t *new_air_keys(int k);         /* k: 1 to NEW_AIRS */
#endif

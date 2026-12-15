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

/* Big air tricks, prepared in the crouch with X and Circle held: the whole rider turns over on an axis of its own while
 * the grabs go on. The Rodeo is a flip backwards with one and a half turns, so he lands the other way round; the Cork two turns
 * on an axis leaned over by 45 degrees. 1 and 2 in the jump's record (TRICK_PORT_AIR in src/ovl/rider.h) */
enum { NEW_AIR_RODEO = 1, NEW_AIR_CORK, NEW_AIRS = NEW_AIR_CORK };
/* Held longer in the crouch, it turns 360 degrees more, up to NEW_AIR_MORE times; grabs held while it turns multiply its
 * points: 1.5 times with one, twice with two. The record's byte: the trick, + 4 x the turns added, + 16 x the grabs */
enum { NEW_AIR_MORE = 2, NEW_AIR_TURN_POINTS = 300 };
const char *new_air_name(int v);      /* "Rodeo 900"; "" if none */
int new_air_points(int v);
const wchar_t *new_air_keys(int k);   /* k: 1 to NEW_AIRS */
int new_air_frames(int k, int more);  /* how long it turns: frames of 1/30 s */
#endif

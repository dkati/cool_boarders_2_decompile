#ifndef OVL_RIDER_H
#define OVL_RIDER_H

/* A jump with its tricks and points: Rider.jump and each entry of
   Rider.tricks (the struct is ShTrick in shared.h). The names are those of
   the game's own debug display. */
#define TRICK_SPEED 0x0         /* [u8] points for the speed at the take-off */
#define TRICK_FAKIE 0x1         /* [u8] taken off the other way round */
#define TRICK_BACKSIDE 0x2      /* [u8] */
#define TRICK_HOLD 0x3          /* [u8] how long the grab was held */
#define TRICK_GRABS 0x4         /* [u8 x 2] the second grab counts half as much again */
#define TRICK_LANDING 0x6       /* [u8] how straight he landed */
#define TRICK_ALLEYOOP 0x7      /* [u8] half pipe */
#define TRICK_TO_FAKIE 0x8      /* [u8] half pipe */
#define TRICK_SPIN 0xA          /* [s16] */
#define TRICK_FLIP 0xC          /* [s16] */
#define TRICK_BOTH 0xE          /* [s16] "3D": a spin and a flip together */
#define TRICK_LENGTH 0x10       /* [s16] of the jump; in the half pipe its height */
#define TRICK_TOTAL 0x14        /* [s32] all these together */
#define TRICK_TAKEOFF 0x18      /* [s32] speed at the take-off */
#define TRICK_GRAB1 0x1C        /* [s16] number of the grab, -1 = none */
#define TRICK_GRAB2 0x1E        /* [s16] */
#define TRICK_HALF_TURNS 0x20   /* [s16] < 0 = to the left */
#define TRICK_FLIPS 0x22        /* [s16] < 0 = back */
#define TRICK_WOUND_UP 0x24     /* [s16] -1 = he turned from the take-off on */
#define TRICK_MADE 0x26         /* [s16] -1 = yes, 0 = he only rode past the place */
#define TRICK_FROM_X 0x28       /* [s32] place of the take-off; half pipe: height */
#define TRICK_FROM_Z 0x2C       /* [s32] half pipe: angle of the landing */
#define TRICK_LIP 0x30          /* [s16] half pipe: which wall */
#define TRICK_SIZE 0x34

#ifdef PORT
/* Grabs that the PS1 game does not have (port/new_grabs.c): their movements are 101 to 104, and 42 further on for
   one who rides fakie. Their numbers in TRICK_GRAB1 and 2 come after the game's 13 */
#define PORT_GRABS 4
#define PORT_GRAB_MOVE 101
#define GAME_GRABS 13
#define IS_PORT_GRAB(move) ((u32)((move) - PORT_GRAB_MOVE) < PORT_GRABS)
/* Tricks on the snow, with Circle: Nose Press, Tail Press, Butter 360 (movements 105 to 107) */
#define PORT_SNOW 4             /* the first, after the grabs */
#define PORT_MOVES 7            /* the new movements */
#define IS_PORT_MOVE(move) ((u32)((move) - PORT_GRAB_MOVE) < PORT_MOVES)
/* The run keeps one trick for each jump of the course (Rider.tricks, 6 of them), so a trick on the snow has none of
   its own: its points go to the jump before it, or wait for the first jump */
typedef struct {
    s16 trick;  /* 0 = none, else PORT_SNOW... */
    s16 frames; /* held so long */
    s16 turn;   /* Butter 360: how far round, < 0 = to the left */
    s16 shown;  /* its points are on the screen (Hud_Draw) */
    s16 back;   /* frames left to go back to riding, playing the movement backwards */
    s16 move;   /* that movement */
    s32 waiting;
    u8 sign[TRICK_SIZE]; /* what the screen shows: only the points */
    s16 air;             /* a big air trick turning him now: PORT_RODEO or PORT_CORK, 0 = none */
    s16 airFrame;        /* how far */
    s16 airSide;         /* 1 = to the right, -1 to the left */
    s16 airBack;         /* the sign of a flip backwards: the other way when he rides fakie */
    s16 crash;           /* landed with it not upright: he falls */
    s16 airGrabs;        /* grabs held while it turned: 0 to 2 */
    s16 airGrab;         /* the first of them */
    s16 pad;
    s32 airSpin;         /* how far: the Rodeo's flip, the Cork's spin; 0x1000 = once round */
    s16 wind;            /* frames X and Circle were held with the direction in the crouch: the faster it turns */
    s16 windKind;        /* the trick they prepare: PORT_RODEO or PORT_CORK, 0 = none */
    s16 windSide;        /* 1 = to the right, -1 to the left */
} PortSnow;
/* Big air tricks with Triangle (port/new_grabs.c): the one of the jump is in a byte the game does not use */
#define TRICK_PORT_AIR 0x9 /* [u8] 0 = none; + 16 x grabs held while it turned */
#define TRICK_PORT_COUNT 0x12 /* [s16] its flips (Rodeo) or half turns (Cork) */
#define PORT_RODEO 1
#define PORT_CORK 2
const char *port_air_name(s32 k, s32 count);
s32 port_air_points(s32 k, s32 count);
PortSnow *port_snow(const void *rider, s32 size);
void *port_grab_commands(const void *rider, s32 size); /* room for their button sequences, by rider */
s32 *port_grab_move(s32 **lists, s32 move);             /* the movement for a figure with these lists */
const char *port_grab_name(s32 k);
s32 port_grab_points(s32 k);
#endif

#endif /* OVL_RIDER_H */

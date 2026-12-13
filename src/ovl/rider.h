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

#endif /* OVL_RIDER_H */

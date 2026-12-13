#ifndef OVL_RIDER_H
#define OVL_RIDER_H

/* Where things are in a rider's data (g_Riders[i], RIDER_SIZE bytes). The
   data is laid out a little differently in some overlays (RO() in shared.h),
   so the code reads it as bytes plus one of these places. The type of each is
   in brackets: s8, s16, s32, or what it holds. */

/* where he is */
#define RIDER_PIECE 0x0         /* [ptr] the course piece he is on */
#define RIDER_JUMPING 0x1A      /* [s16] 1 = crouching, 2 = ready, 3 and 4 = off, 5 = trick */
#define RIDER_LEAN_SIDE 0x24    /* [s32] how the ground slopes to the side */
#define RIDER_KEYS 0x28         /* [s32] buttons now */
#define RIDER_POS 0x2C          /* [s32 x 3] where he is now */
#define RIDER_AIR 0x3E          /* [s16] 0 = on the ground */
#define RIDER_LAST 0x80         /* the same 0x58 bytes as from RIDER_KEYS on, a frame ago */
#define RIDER_LAST_POS 0x84
#define RIDER_LAST_PIECE 0x94   /* [s16] number of the course piece */
#define RIDER_LAST_AIR 0x96
#define RIDER_LAST2 0xD8        /* and two frames ago */

/* the model */
#define RIDER_COORD 0x188       /* [GsCOORDINATE2] the body */
#define RIDER_MATRIX 0x18C
#define RIDER_ROLL 0x1D8        /* [s16] */
#define RIDER_YAW 0x1DA         /* [s16] the way he faces */
#define RIDER_PITCH 0x1DC       /* [s16] */
#define RIDER_MOVED 0x1E0       /* [s32] how far in the last frame */
#define RIDER_FIGURE 0x1E4      /* [S80065428] the model and its animations */
#define RIDER_FRAMES_LEFT 0x6C0 /* [s32] -1 = the animation is over */
#define RIDER_POSE 0x6C4        /* [s32] the animation shown */
#define RIDER_FRAME 0x6C8       /* [s32] */
#define RIDER_PLAY 0x6CC        /* [s32] 1 = on, 2 = in a loop, 3 = backwards */
#define RIDER_CAMERA 0x6D8      /* [ptr] */

/* the board: what Board_SetSpeeds works out */
#define RIDER_BOARD 0x6DC       /* [s32] its number, then speeds */
#define RIDER_TOP_SPEED 0x6FC   /* [s32] */
#define RIDER_FAST 0x704        /* [s32] from here on he is fast */

/* riding and falling */
#define RIDER_TURN_HELD 0x720   /* [s32] frames turning, < 0 = left */
#define RIDER_EDGE_HELD 0x724   /* [s32] the same with the edge button */
#define RIDER_SNOW 0x72C        /* [s16] kind of ground, set by lines of the course */
#define RIDER_SNOW_NOW 0x72E    /* [s16] the one the speeds are for */
#define RIDER_ZONE 0x730        /* [s16] zones of the course, set by its lines */
#define RIDER_ZONE2 0x732       /* [s16] */
#define RIDER_FALL_KIND 0x734   /* [s32] 1 and 2 = dives left and right, 3 and 4 = hard */
#define RIDER_FALL 0x738        /* [s32] 0 = standing, else how bad the fall is */
#define RIDER_LAST_FALL 0x73C   /* [s32] a frame ago */
#define RIDER_WOBBLE 0x740      /* [s16] frames left before a dive, its sign the side */
#define RIDER_WOBBLE_FROM 0x742 /* [s16] what the wobble started with */
#define RIDER_FLIP 0x744        /* [s32] wound up: > 0 forwards, < 0 back */
#define RIDER_SPIN 0x748        /* [s32] wound up: > 0 right, < 0 left */
#define RIDER_FLIPS 0x74C       /* [s32] whole flips done */
#define RIDER_HALF_TURNS 0x750  /* [s32] done */
#define RIDER_CROUCHED 0x754    /* [s32] frames */
#define RIDER_TRICK_HELD 0x758  /* [s32] frames */
#define RIDER_FLIP_LEFT 0x75C   /* [s16] frames the flip pose stays, -1 = over */
#define RIDER_SPIN_LEFT 0x75E   /* [s16] */
#define RIDER_BACKWARDS 0x760   /* [s16] counts down while he rides backwards */
#define RIDER_POST_WAIT 0x762   /* [s16] frames the last post does not count */
#define RIDER_LAST_POST 0x764   /* [s32] */
#define RIDER_WAITING 0x768     /* [s16] 1 = at the start */
#define RIDER_PUSH_OFF 0x76A    /* [s16] frames left of pushing off */
#define RIDER_BONUS 0x76C       /* [s16] trick points, or speed left from them */
#define RIDER_LAST_HIT 0x76E    /* [s16] a wall was hit a frame ago */
#define RIDER_HIT 0x770         /* [s16] a wall was hit */
#define RIDER_SLIDE_WAIT 0x772  /* [s16] */
#define RIDER_SPIN_ANGLE 0x7A4  /* [s32] turned in the air so far */
#define RIDER_FLIP_ANGLE 0x7A8  /* [s32] */
#define RIDER_DARK 0x7AC        /* [u8] how far the picture has faded out */
#define RIDER_FAKIE 0x7C0       /* [s16] -1 = the other way round than at the start */

/* frames of the panels on the screen (-1 = not shown) */
#define RIDER_START_SIGN 0x7C8  /* [s32] */
#define RIDER_BIG_WORD 0x7CC    /* [s32] */
#define RIDER_BIG_WORD_KIND 0x7D0 /* [s32] */
#define RIDER_SIGN 0x7D4        /* [s32] at some places of the course */
#define RIDER_JUMP_POINTS 0x7D8 /* [s32] */
#define RIDER_JUMP_RESULT 0x7DC /* [s32] 1 = points, 0 = none, -1 = he fell */
#define RIDER_CHECKPOINT_SIGN 0x7E0 /* [s32] */
#define RIDER_GAP 0x7E4         /* [s32] */
#define RIDER_GAP_TIME 0x7E8    /* [s32] ms */
#define RIDER_END_SIGN 0x7EC    /* [s32] */
#define RIDER_RESULT_SIGN 0x7F0 /* [s32] */
#define RIDER_NEAR 0x7FC        /* [s32, s16, s16] for each other rider: frames, how near, who */
#define RIDER_FALLS_SIGN RO(0x804) /* [s32] */
#define RIDER_TIME_LEFT RO(0x808) /* [s32] ms */
#define RIDER_TURNS_SIGN RO(0x80C) /* [s32] */
#define RIDER_TURNS_LEAVE RO(0x810) /* [s32] -1 = he is in the air, it stays */
#define RIDER_TRICK_NAME RO(0x814) /* [s32] */
#define RIDER_ARROW_GROW RO(0x818) /* [s32] */
#define RIDER_ARROW_LEFT RO(0x81C) /* [s32] frames it still shows */
#define RIDER_ARROW_DIR RO(0x820) /* [s32] */
#define RIDER_ARROW RO(0x824)   /* [ptr] its object */
#define RIDER_LINES_USED RO(0x828) /* [s16 each] lines of the course crossed before */
#define RIDER_LINE_COUNT RO(0x840) /* [s16] */
#define RIDER_CROWDS_USED RO(0x842) /* [s16 x 5] */
#define RIDER_CROWD_COUNT RO(0x84C) /* [s16] */

/* jumps and tricks */
#define RIDER_TRICK_LIST RO(0x850) /* [ptr] the tricks of the run, TRICK_SIZE bytes each */
#define RIDER_JUMP RO(0x854)    /* the jump being made, TRICK_SIZE bytes */
#define RIDER_TRICK_MAX RO(0x888) /* [s16] */
#define RIDER_TRICK_COUNT RO(0x88A) /* [s16] */
#define RIDER_IN_JUMP RO(0x88C) /* [s32] a jump is not counted yet */
#define RIDER_COMMANDS RO(0x890) /* the 13 button sequences, 0x48 bytes each */
#define RIDER_SKILLS RO(0xC38)  /* [ptr] 16 bytes of g_RiderSkills */
#define RIDER_SIDE_HELD RO(0xC3C) /* [s16] frames left (< 0) or right is held */
#define RIDER_AIR_FRAMES RO(0xC3E) /* [s16] */
#define RIDER_SOFT_LANDING RO(0xC40) /* [s16] */
#define RIDER_TRICKS RO(0xC42)  /* [s16 x 2 x 2] of this jump: each with a second part */
#define RIDER_TRICK_PART RO(0xC4A) /* [s16 x 2] the part shown */
#define RIDER_TRICK_NOW RO(0xC4E) /* [s16] which of the two */
#define RIDER_LET_GO RO(0xC50)  /* [s16] */
#define RIDER_TRICK_NEW RO(0xC52) /* [s16] */
#define RIDER_SWITCH RO(0xC54)  /* [s16] 0, or 0x2A = the other foot in front */
#define RIDER_START_SWITCH RO(0xC58) /* [s32] the same at the start */
#define RIDER_LEAN RO(0xC5C)    /* [s32] frames leaning forward, < 0 = back */
#define RIDER_BOARD_COORD RO(0xC60) /* [GsCOORDINATE2] */
#define RIDER_BOARD_MATRIX RO(0xC64)
#define RIDER_TILT RO(0xCB0)    /* [s16] turned by the flips, then two more angles */

/* A jump with its tricks and points: RIDER_JUMP and each entry of
   RIDER_TRICK_LIST (the struct is ShTrick in shared.h). The names are those of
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

/* the run */
#define RIDER_CHECKPOINT RO(0xCB6) /* [s16] the next one */
#define RIDER_LAST_CHECKPOINT RO(0xCB8) /* [s16] a frame ago */
#define RIDER_TIME RO(0xCBC)    /* [s32] frames since the start */
#define RIDER_FRAMES RO(0xCC0)  /* [s32] */
#define RIDER_RECORD RO(0xCC4)  /* the run record: REC_SIZE bytes, begins with a name */
#define RIDER_FINISH RO(0xCD2)  /* [s16] frame he was through */
#define RIDER_RECORD_END RO(0xCD4) /* [s16] frames in the record */
#define RIDER_FALLS RO(0xCD6)   /* [s16] */
#define RIDER_SPLITS RO(0xE10)  /* [s32 x 4] ms at each checkpoint */
#define RIDER_RECORD_KEYS RO(0xE20) /* [u16 each] buttons of every frame */

/* moving */
#define RIDER_OUTSIDE RO(0x48B8) /* [s32] -1 = beyond the course's line */
#define RIDER_OUT_LEFT RO(0x48BC) /* [s32] frames until he is put back */
#define RIDER_GONE RO(0x48C0)   /* [s16] -1 = he has left the course */
#define RIDER_GONE_POS RO(0x48C4) /* [s32 x 3] where */
#define RIDER_GONE_PIECE RO(0x48D4) /* [s32] */
#define RIDER_PUSH RO(0x48D8)   /* [s32 x 3] added to the speed in this frame */
#define RIDER_VELOCITY RO(0x48E8) /* [s32 x 3] */
#define RIDER_SPEED RO(0x48F8)  /* [s32] */
#define RIDER_FALL_SPEED RO(0x48FC) /* [s32] when the fall began */
#define RIDER_WIDTH RO(0x4900)  /* [s32] for bumping into others */
#define RIDER_SLIDING RO(0x4904) /* [s16] -1 = along a wall */
#define RIDER_RAIL RO(0x4906)   /* [s16] 3 = on a rail, 1 and 2 = turning off it */
#define RIDER_LAST_RAIL RO(0x4908) /* [s16] a frame ago */
#define RIDER_RAIL_YAW RO(0x490A) /* [s16] */
#define RIDER_RAIL_TILT RO(0x490C) /* [s16] degrees, he slips off when it is too much */
#define RIDER_RAIL_SIDE RO(0x490E) /* [s16] */
#define RIDER_RAIL_POSE RO(0x4910) /* [s16] */
#define RIDER_RAIL_TABLE RO(0x4912) /* [s8] which of g_Rails */
#define RIDER_RAIL_PART RO(0x4913) /* [s8] */
#define RIDER_SPRAY RO(0x4914)  /* [ptr] the snow behind the board */
#define RIDER_COUNT_FALLS RO(0x4918) /* [s16] */
#define RIDER_TURNING RO(0x491A) /* [s16] turning the board round: 1 to 4 */
#define RIDER_PLACE RO(0x491C)  /* [s16] in the race, from 1 */
#define RIDER_WHO RO(0x491E)    /* [s8] 0 = the player, > 0 = the computer, < 0 = a replay */
#define RIDER_SOUND RO(0x491F)  /* [u8] how loud his sounds are, 0 = silent */
#define RIDER_START RO(0x4920)  /* [ptr] his start record */
#define RIDER_SIZE RO(0x4924)

#endif /* OVL_RIDER_H */

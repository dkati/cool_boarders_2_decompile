#ifndef OVL_RIDER_TYPES_H
#define OVL_RIDER_TYPES_H

/* The rider, his camera and his start record. The rider's data is laid out a little differently in
   some overlays (BY_RIDER in shared.h). The numbers are places in COMB, FREE and VS on the PS1. */

/* A rider at one moment */
typedef struct {
    s32 keys;      /* the buttons */
    s32 pos[3];
    s32 pad10;
    s16 piece;     /* number of the course piece, -1 = none */
    s16 air;       /* 0 = on the ground */
    s32 slope;     /* 0 = what the ground is like has not been worked out */
    SVECTOR corners[4]; /* 0x1C, of the triangle under him; the last = the first */
    s32 normal[4]; /* 0x3C, the way it faces, 0 = there is none */
    s32 height;    /* 0x4C, of the course here */
    s32 overRail;    /* the rail here: -2 = above it, -1 = beside it, 0 = none */
    s32 face;    /* only set */
} RiderStep; /* 0x58 */

/* What Board_SetSpeeds works out for a board, and how long he has been turning */
typedef struct {
    s32 board;
    s32 speeds[7];   /* a twelfth to eleven twelfths of the top speed */
    s32 topSpeed;    /* 0x20 */
    s32 veryFast;
    s32 fast;        /* from here on he is fast */
    s32 turn[4];     /* 0x2C */
    s32 tiltMax;     /* 0x3C */
    s32 bothWays;    /* 0x40, the board is the same at both ends */
    s32 turnHeld;    /* 0x44, frames turning, < 0 = left */
    s32 edgeHeld;    /* 0x48, the same with the edge button */
    s32 sound;       /* 0x4C */
} BoardSpeeds; /* 0x50 */

typedef struct {
    s32 timer, dir;     /* frames left; what was wound up */
    s16 state, boosted; /* -2 = wound the other way; -1 = it gave half as much more */
} RiderWind;

/* One of the button sequences of the tricks */
typedef struct {
    u8 done, frames, step, count;
    s16 complete;       /* -1 = every button was pressed */
    s16 trick;
    s32 keys[16];
} RiderCommand; /* 0x48 */

/* For each other rider: how near he is */
typedef struct {
    s32 frames;
    s16 distance;
    s16 who;
} RiderNear;

/* The record of a run: it begins like GhostInfo (game.h). HP has room for far more tracks */
#define REC_TRACKS BY_RIDER(6, 6, 6, 0x31)
#define REC_SUMS (0x14 + REC_TRACKS * 0x34)
#define REC_SIZE (REC_SUMS + 0x3AA8)
typedef struct {
    s32 active;      /* 0 = nothing has been recorded */
    s32 rule;
    s8 mirror;
    u8 course;
    s16 rider;
    s16 boardType;
    s16 finish;      /* frame he was through */
    s16 frames;      /* in the record */
    s16 falls;
    ShTrick tracks[REC_TRACKS];
    s32 splits[4];   /* ms at each checkpoint */
    u16 keys[7500];  /* buttons of every frame */
} RunRecord; /* 0x3BF4, HP 0x44B0 */

/* A camera */
typedef struct {
    s32 pos[3];
    s16 unusedC, unusedE, unused10;
    s32 unused14;
} CameraPoint;
typedef struct Camera {
    s16 view;
    s16 lastView, viewBack; /* viewBack: the one to return to after a jump */
    s16 viewAway, viewStep; /* -1 = he is off the course; frames of changing the view, -1 = none */
    u16 projection;
    s32 from[3];        /* 0xC, GsRVIEW2 */
    s32 at[3];
    s32 roll;
    s32 super;          /* 0x28, the coordinate system it hangs on (4-byte pointer), 0 = none */
    s16 turnX, turnY, turnZ, pad32;
    Coord2 coord;       /* 0x34 */
    s16 dist, height;   /* 0x84 */
    s32 slopesAhead[16];
    s32 slopesSide[16];
    s16 heights[4];     /* 0x108 */
    s16 *heightNow;
    s16 pitch;          /* 0x114 */
    s16 pad116;
    s32 yaw;
    s32 back;
    s32 savedPiece;     /* 0x120 */
    s32 unused124, unused128; /* only cleared */
    CameraPoint points[4]; /* 0x12C, where the rider has been */
    s32 newest;
    s32 close;          /* 0x190 */
    s32 bouncing, bounceLeft, bounceWait, bounceState; /* the view nods after a landing */
    s32 piece;          /* 0x1A4, the course is drawn around it */
    s32 eye[3];
    s32 pad1B4;
} Camera; /* 0x1B8 */

/* A rider at the start. The 8 riders of the championship only have this */
typedef struct {
    s16 piece;          /* of the course */
    u8 unused2;
    u8 who;
    BoardSpeeds speeds;
    u8 *skills;         /* 0x54, 16 bytes of g_RiderSkills */
    s16 place;          /* from 1 */
    u8 control, sound;  /* Rider.who and sound */
    s16 end;            /* 0x5C, the piece of the finish */
    s16 path;           /* takes the other way where the course forks */
    s16 pace;           /* 0x60, frames per piece */
    s16 count;          /* frames on this piece */
    s16 delay;          /* frames until the start, below 0 in the race */
    s16 time;           /* frame of the finish; not above 0: still racing */
    s32 total;          /* 0x68, time he needs for the course, in ms */
    s32 unused6C;
    PartList list;      /* 0x70 */
    u8 *model;
    u8 parts[0x300];    /* 0x80 */
    u8 coords[0xA00];
    u8 params[0x500];
    Coord2 *root;        /* 0x1280 */
    u16 rootHeight;
} RiderStart; /* 0x1288 */

typedef struct Rider {
    /* where he is */
    CoursePiece *piece; /* the course piece he is on */
    s32 piecePos[3];
    s32 pad10;
    s16 pieceTurn[3];   /* 0x14 */
    s16 jumping;        /* 0x1A, 1 = crouching, 2 = ready, 3 and 4 = off, 5 = trick */
    s16 jumpMade;       /* 0 = the jump is due, -1 = made */
    s32 roll;           /* 0x20 */
    s32 leanSide;       /* 0x24, how the ground slopes to the side */
    RiderStep now;      /* 0x28 */
    RiderStep last;     /* 0x80, a frame ago */
    RiderStep last2;    /* 0xD8, and two frames ago */
    RiderStep slide;    /* 0x130, where he slides to */

    /* the model */
    Coord2 coord;       /* 0x188, the body */
    SVECTOR turn;       /* 0x1D8, vy = the way he faces */
    s32 moved;          /* how far in the last frame */
    Figure figure;   /* 0x1E4, the model and its animations */
    Camera *camera;     /* 0x6D8 */
    BoardSpeeds speeds;

    /* riding and falling */
    s16 snow;           /* 0x72C, kind of ground, set by lines of the course */
    s16 snowNow;        /* the one the speeds are for */
    s16 zone, zone2;    /* zones of the course, set by its lines */
    s32 fallKind;       /* 0x734, 1 and 2 = dives left and right, 3 and 4 = hard */
    s32 fall;           /* 0 = standing, else how bad the fall is */
    s32 lastFall;       /* a frame ago */
    s16 wobble;         /* 0x740, frames left before a dive, its sign the side */
    s16 wobbleFrom;     /* what the wobble started with */
    s32 flip;           /* wound up: > 0 forwards, < 0 back */
    s32 spin;           /* wound up: > 0 right, < 0 left */
    s32 flips;          /* whole flips done */
    s32 halfTurns;      /* 0x750, done */
    s32 crouched;       /* frames */
    s32 trickHeld;      /* frames */
    s16 flipLeft;       /* frames the flip pose stays, -1 = over */
    s16 spinLeft;
    s16 backwards;      /* 0x760, counts down while he rides backwards */
    s16 postWait;       /* frames the last post does not count */
    s32 lastPost;
    s16 waiting;        /* 1 = at the start */
    s16 pushOff;        /* frames left of pushing off */
    s16 bonus;          /* 0x76C, trick points, or speed left from them */
    s16 lastHit;        /* a wall was hit a frame ago */
    s16 hit;            /* a wall was hit */
    s16 slideWait;
    RiderWind winds[2][2]; /* 0x774 */
    s32 spinAngle;      /* 0x7A4, turned in the air so far */
    s32 flipAngle;
    u8 dark;            /* how far the picture has faded out */
    s32 unused7B0;         /* the unused ones are set but never read */
    s16 unused7B4, unused7B6, unused7B8;
    s16 fakieSign;      /* 0x7BA, where the sign is */
    s16 unused7BC, unused7BE;
    s16 fakie;          /* 0x7C0, -1 = the other way round than at the start */
    s16 unused7C2, unused7C4, unused7C6;

    /* frames of the panels on the screen (-1 = not shown) */
    s32 startSign;      /* 0x7C8 */
    s32 bigWord, bigWordKind;
    s32 sign;           /* at some places of the course */
    s32 jumpPoints;
    s32 jumpResult;     /* 1 = points, 0 = none, -1 = he fell */
    s32 checkpointSign; /* 0x7E0 */
    s32 gap;
    s32 gapTime;        /* ms */
    s32 endSign;
    s32 resultSign;     /* 0x7F0 */
    s32 parkEndSign, parkEndItem;
#if OVL_RIDER == 0 || OVL_RIDER == 2
    RiderNear near[RIDERS - 1]; /* 0x7FC */
#endif
    s32 fallsSign;      /* 0x804 */
    s32 timeLeft;       /* ms */
    s32 turnsSign;
    s32 turnsLeave;     /* 0x810, -1 = he is in the air, it stays */
    s32 trickName;
    s32 arrowGrow;
    s32 arrowLeft;      /* frames it still shows */
    s32 arrowDir;       /* 0x820 */
    void *arrow;        /* its object */
    s16 linesUsed[BY_RIDER(12, 12, 12, 98)]; /* lines of the course crossed before */
    s16 lineCount;      /* 0x840 */
    s16 crowdsUsed[5];
    s16 crowdCount;

    /* jumps and tricks */
    ShTrick *tricks;    /* 0x850, of the run */
    ShTrick jump;       /* the jump being made */
    s16 trickMax, trickCount;
    s32 inJump;         /* a jump is not counted yet */
    RiderCommand commands[13]; /* 0x890 */
    u8 *skills;         /* 0xC38, 16 bytes of g_RiderSkills */
    s16 sideHeld;       /* frames left (< 0) or right is held */
    s16 airFrames;
    s16 softLanding;    /* 0xC40 */
    s16 grabs[2][2];    /* of this jump: each with a second part */
    s16 grabPart[2];    /* the part shown */
    s16 grabNow;        /* which of the two */
    s16 letGo;          /* 0xC50 */
    s16 grabNew;
    s16 switched;       /* 0, or 0x2A = the other foot in front */
    s32 startSwitched;  /* the same at the start */
    s32 lean;           /* frames leaning forward, < 0 = back */
    Coord2 boardCoord;  /* 0xC60 */
    s16 tilt;           /* 0xCB0, turned by the flips */
    s16 tiltRoll, tiltYaw;

    /* the run */
    s16 checkpoint;     /* the next one */
    s16 lastCheckpoint; /* a frame ago */
    s32 time;           /* 0xCBC, frames since the start */
    s32 frames;
    RunRecord record;   /* 0xCC4 */

    /* moving */
    s32 outside;        /* 0x48B8, -1 = beyond the course's line */
    s32 outLeft;        /* frames until he is put back */
    s16 gone;           /* 0x48C0, -1 = he has left the course */
    s32 gonePos[3];     /* where */
    s32 pad48D0;
    s32 gonePiece;
    s32 push[3];        /* 0x48D8, added to the speed in this frame */
    s32 pad48E4;
    s32 velocity[3];    /* 0x48E8 */
    s32 pad48F4;
    s32 speed;
    s32 fallSpeed;      /* when the fall began */
    s32 width;          /* 0x4900, for bumping into others */
    s16 sliding;        /* -1 = along a wall */
    s16 rail;           /* 3 = on a rail, 1 and 2 = turning off it */
    s16 lastRail;       /* a frame ago */
    s16 railYaw;
    s16 railTilt;       /* degrees, he slips off when it is too much */
    s16 railSide;
    s16 railPose;       /* 0x4910 */
    s8 railTable;       /* which of g_Rails */
    s8 railPart;
    SnowSpray *spray;   /* the snow behind the board */
    s16 countFalls;
    s16 turning;        /* turning the board round: 1 to 4 */
    s16 place;          /* in the race, from 1 */
    s8 who;             /* 0 = the player, > 0 = the computer, < 0 = a replay */
    u8 sound;           /* how loud his sounds are, 0 = silent */
    RiderStart *start;  /* 0x4920, his start record */
} Rider;

#ifndef _WIN64
/* the size on the PS1: no field is missing or too long */
typedef char RiderSizeCheck[sizeof(Rider) == RO(0x4924) && sizeof(Camera) == 0x1B8 && sizeof(RiderStart) == 0x1288 ? 1 : -1];
#endif

#endif /* OVL_RIDER_TYPES_H */

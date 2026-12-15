#ifndef OVL_SHARED_H
#define OVL_SHARED_H

/* Included by every overlay C file (src/ovl/<overlay>.c). Functions written
   once for several overlays are in src/ovl/shared/NAME.c; tools/use_shared.py
   puts `#include "ovl/shared/NAME.c"` in each overlay that has them. Their
   names (s_<overlay>_<address>, variables sd_...) are the same in every
   overlay (tools/align_shared.py). */

#include "common.h"
#include "psyq.h"
#include "game.h"

/* A busy-wait loop that waits for an interrupt (a callback setting a flag)
   calls PORT_WAIT() each round: nothing on the PS1, and in the PC port
   (port/runtime.c) it lets emulated time pass so the callback can run. */
#ifdef PORT
void _port_wait(void);
#define PORT_WAIT() _port_wait()
#else
#define PORT_WAIT()
#endif

/* The rider structure is not the same size in every overlay: some have
   fields the others lack. Offsets are written as they are in COMB, FREE and
   VS, and RO() turns them into this overlay's. BY_RIDER picks a value (or a
   name) the same way. Each overlay C file defines OVL_<its name>. */
#if defined(OVL_BP) || defined(OVL_OMT) || defined(OVL_SBC1) || defined(OVL_TM)
#define OVL_RIDER 1
#elif defined(OVL_SBC2)
#define OVL_RIDER 2
#elif defined(OVL_HP)
#define OVL_RIDER 3
#else
#define OVL_RIDER 0
#endif
#if OVL_RIDER == 1
#define RO(o) ((o) < 0x804 ? (o) : (o) - 8)
#define BY_RIDER(comb, bp, sbc2, hp) bp
#elif OVL_RIDER == 2
#define RO(o) ((o) < 0x804 ? (o) : (o) + 8)
#define BY_RIDER(comb, bp, sbc2, hp) sbc2
#elif OVL_RIDER == 3
#define RO(o) ((o) < 0x804 ? (o) : (o) < 0x840 ? (o) - 8 : (o) < 0xD00 ? (o) + 0xA4 : (o) + 0x960)
#define BY_RIDER(comb, bp, sbc2, hp) hp
#else
#define RO(o) (o)
#define BY_RIDER(comb, bp, sbc2, hp) comb
#endif
#define RIDERS BY_RIDER(2, 1, 3, 1) /* riders in a race */
#include "ovl/rider.h"

/* a text colour, and a font's place in video memory */
typedef struct { u8 b[4]; } RgbBytes;
typedef struct { u8 b[8]; } FontBytes;

/* libgte types */
typedef struct {
    s16 m[3][3];
    s32 t[3];
} MATRIX;
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;
extern MATRIX *RotMatrixX(long r, MATRIX *m);
extern MATRIX *RotMatrixY(long r, MATRIX *m);
extern MATRIX *RotMatrixZ(long r, MATRIX *m);
extern void SetRotMatrix(MATRIX *m);
extern long RotTransPers(SVECTOR *v0, long *sxy, long *p, long *flag);
extern MATRIX *RotMatrix(SVECTOR *r, MATRIX *m);
extern SVECTOR *ApplyMatrixSV(MATRIX *m, SVECTOR *v0, SVECTOR *v1);
extern void PushMatrix(void);
extern void PopMatrix(void);
extern MATRIX g_IdentityMatrix; /* the identity matrix */
extern VECTOR *ApplyMatrixLV(MATRIX *m, VECTOR *v0, VECTOR *v1);
extern int strlen();
extern int sprintf();
extern void *memset();
s32 Vector_LengthRounded(s16 x, s16 y);
void World_SetTurn(SVECTOR *r);

/* The world rotation (World_SetTurn sets it): g_WorldMatrix rotates by
   it, g_WorldInverse by its inverse; g_MatrixTurn is the angle they
   were last made from. */
extern SVECTOR g_WorldTurn;
extern SVECTOR g_MatrixTurn;
extern MATRIX g_WorldMatrix;
extern MATRIX g_WorldInverse;

/* Primitives copied whole into the packet buffer */
typedef struct {
    u32 w[3];
} ShPrim3;
typedef struct {
    u32 w[5];
} ShPrim5;

/* The next free primitive in the current packet buffer (main program) */
extern u32 *g_NextPrim;

/* 10 sets of up to 58 points (0xC bytes each), ended by piece < 0 */
typedef struct {
    s16 piece;   /* where he left the course */
    s16 next;    /* where he is put */
    s16 snow;    /* low byte: the kind of snow; high byte: not 0 = pushed off */
    s16 angle;
    s16 x;
    s16 z;
} ShPoint;
typedef struct {
    ShPoint p[58];
} ShPointSet; /* 0x2B8 */
extern ShPointSet g_AllRespawnSpots[10];
extern ShPointSet *g_RespawnSpots;
typedef struct {
    u8 b[0xC];
} ShSet12;
extern ShSet12 *g_SectionTimes;
extern ShSet12 g_AllSectionTimes[10];

/* how far along the course: piece * 255 / div up to piece len (Course_Progress) */
typedef struct {
    s32 len;
    s32 div;
} ProgressLength;
extern ProgressLength g_ProgressLengths[10];

/* the cameras beside the course of each course, for replays (TrackCamera_Start) */
typedef struct {
    s32 count;
    s32 list;
} TrackCameras;
extern TrackCameras g_TrackCameras[];

/* 8 coloured entries of 0x34 bytes */
typedef struct {
    u8 pad0[4];
    u8 r, g, b;
    u8 flags; /* bit 1: Font_SetColorMode */
    s16 x;  /* 0x8, text position */
    s16 y;
    u8 u;   /* 0xC, font cell */
    u8 v;
    u8 padE[2];
    s16 charW; /* character width */
    s16 charH; /* character height */
    ShPrim3 prim; /* 0x14 */
    s16 stepX;
    s16 stepY;
    s32 texX;
    s32 texY;
    s32 clutX;
    s32 clutY;
} ShFont;
extern s32 g_FontCount;
extern ShFont g_Fonts[8];

/* heap blocks of the Hud_AllocDigits group */
extern void *g_DigitSprites;
extern void *g_DigitModes;
extern void *g_DigitSizes;

/* A drawing table: what the 3D library calls a GsOT. org + 3 is its entry 3, org + 0x7FF
   the last of 0x800 */
typedef struct {
    u32 length; /* 1 << length entries */
    u32 *org;
    u32 offset;
    u32 point;
    u32 *tag;   /* the last entry: what is drawn first */
} DrawTable;

/* Race settings block (pointer at g_Race) */
typedef struct {
    s16 rider;
    s16 board;
    u8 pad4[0x10];
    s16 course;
    s16 pad16;
    s32 mode;
    s16 rule; /* 0 boost, 1 time, 2 trick, 3 total */
} ShRace;
extern ShRace *g_Race;

/* Texture cell: position in the texture page, size, palette and page */
typedef struct {
    u8 u, v;
    s16 w;
    s16 h;
    u16 clut;
    u16 tpage;
} TexCell;

/* The 3D library's coordinate system (GsCOORDINATE2). Its pointers are 4 bytes (TO32, FROM32) */
typedef struct {
    s32 flag;      /* 0 = work out `work` again */
    MATRIX coord;
    MATRIX work;
    s32 param, super, sub;
} Coord2; /* 0x50 */

/* One object of a model file (the 3D library's TMD). GsMapModelingData makes the offsets
   pointers of 4 bytes */
typedef struct {
    s32 points; u32 pointCount;
    s32 normals; u32 normalCount;
    s32 faces; u32 faceCount;
    s32 scale;
} ModelObject; /* 0x1C */
/* An object in the scene (the 3D library's GsDOBJ2). Its pointers are 4 bytes */
typedef struct {
    u32 attribute;
    s32 coord;     /* Coord2 */
    s32 model;     /* ModelObject */
    s32 id;        /* -1 = free */
} SceneObject; /* 0x10 */
/* A list of them (Parts_Find2 and friends) */
typedef struct {
    SceneObject *items;
    s32 count, max;
} SceneList;
/* One piece of a course, as in the file. Its pointers are 4 bytes */
typedef struct {
    s32 pos[3];
    s16 next[3];   /* 0xC, the pieces it touches, -1 = none */
    s16 pad12;
    u16 wallCount, lineCount;
    s32 walls, lines; /* 0x18, u16 numbers in g_WallLines: offsets from the piece, made pointers */
    s32 objects[6];   /* 0x20, models: numbers from 1 (0 = none), made SceneObject pointers */
} CoursePiece; /* 0x38 */
extern CoursePiece *g_CoursePieces;

/* The snow behind a board: points that fade away */
typedef struct {
    s16 x, y, z, pad;
    s32 dx, dz;    /* 0x8, how fast it drifts */
    s32 size;
} SnowPuff; /* 0x14 */
typedef struct {
    SnowPuff *items;
    s32 count;
    s32 newest;
    s16 size;
    s16 x, z;      /* 0xE, the last move */
    s16 kind;
} SnowSpray;

/* One part of a figure (the 3D library's GsDOBJ2 and a number). Its pointers are 4 bytes */
typedef struct {
    u32 attribute;
    s32 coord;     /* Coord2 */
    s32 model;
    s32 packets, number;
    s32 id;        /* -1 = free */
} FigurePart; /* 0x18 */
/* The list of the parts of a figure (Parts_Find and friends) */
typedef struct {
    FigurePart *items;
    s32 count, max;
} PartList;

/* An animated figure (Figure_Init sets it up) */
typedef struct {
    PartList list;
    u8 *model;
    void *items, *data; /* 0x10, Parts_Init */
    u8 *params;
    s32 *lists[101];    /* 0x1C, the animations: pointers of 4 bytes to the frames */
    s32 *partNumbers;
    s32 count[101];     /* 0x1B4 */
    s32 start[101];     /* 0x348 */
    s32 framesLeft, pose, frame, play;
    s16 rootHeight;
    s16 pad4EE;
    Coord2 *root;
} Figure;

/* A jump with its tricks and points (the places are TRICK_... in rider.h) */
typedef struct {
    u8 speed, fakie, backside, hold;
    u8 grabs[2];
    u8 landing, alleyoop, toFakie;
    u8 pad9;
    s16 spin, flip, both;
    u16 length;
    s16 pad12;
    s32 total;
    s32 takeoff;
    s16 grab1, grab2;
    s16 halfTurns, flips;
    s16 woundUp, made;
    s32 fromX, fromZ;
    s16 lip;
    s16 pad32;
} ShTrick; /* 0x34 */

#include "ovl/rider_types.h"
s32 Ground_Height(VECTOR *pos, s32 idx, RiderStep *q, s32 layer);
s32 Ground_Find(void *pos, s32 idx, RiderStep *q, s32 layer);
s32 Ground_SlopeTowards(RiderStep *q, s16 ang);
s32 Rider_CheckGround(Rider *r, RiderStep *old, RiderStep *nw);
s32 Rider_CheckGround2(Rider *r, RiderStep *old, RiderStep *nw);
s32 Hud_DrawSpeedNumber(u32 *ot, s32 n, s32 x, s32 y);
s32 Race_TotalPoints(s32 i, s32 base, s32 sub, s32 n);
extern void Speech_Update(void);
extern void SoundQueue_Play(void);
extern u32 SpuSetNoiseClock();
extern s32 Lines_Cross();
extern void *memcpy();

#if defined(OVL_SBC1) || defined(OVL_SBC2)
/* The contest (big air: two runs each, with the name of the trick in two lines)
   or the championship */
typedef struct {
    u8 line1;
    u8 pad1[0x21];
    u8 line2;
    u8 pad23[0x21];
} ShContestRun; /* 0x44 */
typedef struct {
    s16 board;
    s16 score[2];         /* of each run, -1 = not yet */
    ShContestRun s[2];
    s16 points;           /* for his place */
    s32 sum;              /* big air: points * 10; championship: time of the race */
    s16 places[10];       /* in each race, -1 = none */
} ShContestRider; /* 0xA8 */
typedef struct {
    s32 round, run;
    s32 place;            /* of the player */
    ShContestRider e[8];
} ShContest;
#endif

/* A rectangular picture (POLY_FT4) of the menus: texture corners, then screen
   corners */
#define MENU_PIC(q, U0, V0, U1, V1, X0, Y0, X1, Y1) \
    (q)->u0 = (q)->u2 = (U0), (q)->u1 = (q)->u3 = (U1), \
    (q)->v0 = (q)->v1 = (V0), (q)->v2 = (q)->v3 = (V1), \
    (q)->x0 = (q)->x2 = (X0), (q)->x1 = (q)->x3 = (X1), \
    (q)->y0 = (q)->y1 = (Y0), (q)->y2 = (q)->y3 = (Y1)
/* Per view and per display buffer. Two players on one screen have a view each (g_ViewTables), and
   g_DrawTable is a small table for what is drawn over the whole screen. */
#ifdef OVL_VS
#define VIEWS 2
extern DrawTable g_ScreenTables[2];
extern DrawTable *g_ViewTables[VIEWS];
extern s32 g_SplitKind; /* 1 = the views are side by side, 2 = one above the other */
#else
#define VIEWS 1
#define g_ViewTables g_DrawTable
#endif
extern DrawTable g_DrawTables[VIEWS][2];
extern DrawTable *g_DrawTable[1];

/* A 16-byte TILE primitive */
typedef struct {
    u32 tag;
    u8 r, g, b, code;
    s16 x, y, w, h;
} ShTile;

/* Two palette rows saved from VRAM (16 colours each), next to each other */
extern u32 g_StartLightReady[16];
extern u32 g_StartLightGo[16];

/* Counters of the VRAM animations (Scenery_ScrollStrip, Scenery_ScrollDown) */
typedef struct {
    s16 c0; /* Scenery_ScrollStrip */
    s16 c1; /* Scenery_ScrollDown */
} ShAnimCount;
extern ShAnimCount g_ScrollWait;

/* Screen size (main program) */
extern s32 g_ScreenWidth, g_ScreenHeight;

/* The pad buttons by what they do (RacePads_SetButtons, RacePads_SetLayout) */
extern u16 g_Buttons[16];
/* Track cross sections (Track_Set sets the pointer) */
typedef struct {
    /* the lines of the 8 computer riders */
    s32 x[8];
    s32 z[8];
    s16 dx[8]; /* 0x40, to the side of the line, 0 = none */
    s16 dz[8]; /* 0x50 */
    s16 next[8]; /* 0x60 */
    s16 speed[8]; /* 0x70, % of the top speed */
    u16 flags[8]; /* 0x80, 1 = press up, 2 = press down */
} ShTrack; /* 0x90 */
extern ShTrack *g_Track;
extern s32 g_Mirrored;
extern s32 g_TextFont; /* text colour entries */
extern s32 g_BigTextFont;
extern SVECTOR *g_SkyPoints;
void Sky_Create(u8 r, u8 g, u8 b, s32 a, s32 el);
void Camera_Clear(struct Camera *cam, s16 a1, s32 a2, s32 a3, s32 a4, s32 a5);
/* Text drawing (shared files) */
s32 Text_DrawLetters(u32 *ot, ShFont *c, u8 *s, s16 x, s32 y, s32 dx, s32 dy, s32 wrap);
void Font_SetColorMode(s32 i, s32 on, u8 r, u8 g, u8 b);

/* Status flags of the race (Race_ClearFlags clears them) */
extern s32 g_RaceFlags;

/* The riders (1, 2 or 3). Their structure is
   laid out differently in BP, so files cast it to their own type. */
extern Rider *g_Riders[RIDERS];

/* Colours of each course: what the screen is cleared with, then the sky's */
typedef struct {
    u8 back[4];
    u8 r, g, b, pad;
} SkyColours;
#ifdef OVL_TM

/* The 13 sets of moving parts of the course */
typedef struct {
    CoursePiece *parts;
    u8 *head, *tmd;
    s32 unusedC, unused10;
    SceneObject models[32];
    Coord2 coords[8];
    s32 corner[8][3]; /* first point of the first 8 triangles */
} ParkCourse; /* 0x4F4 */
extern ParkCourse g_ParkCourses[13];
#endif

/* libgs / libgte functions overlays call */
extern void GsInitCoordinate2(void *super, void *base);
extern int GsSetRefView2(void *pv);
extern int ratan2(int y, int x);
extern long SquareRoot0(long a);
extern long SquareRoot12(long a);
extern int GsGetActiveBuff(void);
extern void ClearOTagR(u32 *ot, int n);
extern void ReadGeomOffset(long *ofx, long *ofy);
extern long ReadGeomScreen(void);
extern void InitClip(void *evbfad, long h, long v, long h2, long near, long far);
extern void GsLinkObject3(void *pmd, void *objp);
extern void SetPolyGT4(void *p);
extern u16 GetTPage(int tp, int abr, int x, int y);
extern void GsSetFlatLight(int id, void *lt);
extern void GsSetAmbient(long r, long g, long b);
extern u16 GetClut(int x, int y);
extern void SetDrawMode(DR_MODE *p, int dfe, int dtd, int tpage, RECT *tw);
extern void SetPolyFT4(POLY_FT4 *p);

/* ---- small types that several files use ---- */
typedef struct {
    DRAWENV draw;
    DISPENV disp;
    u_long *ot;
    void *pk;
    void *cur;
} MenuBuffer;
typedef struct { s32 x, y, z, w; } Vec4;
typedef struct { s16 x, y, z, w; } SVec4;
typedef struct { TexCell c[1]; } TexCells1;
typedef struct { TexCell c[2]; } TexCells2;
typedef struct { TexCell c[3]; } TexCells3;
typedef struct { TexCell c[4]; } TexCells4;
typedef struct { TexCell c[6]; } TexCells6;
typedef struct { TexCell c[9]; } TexCells9;
typedef struct {
    TexCell c[11];
} TexCells11;
typedef struct { TexCell c[12]; } TexCells12;
typedef struct { u8 w[7][4]; } RowBoardCells;   /* u, v, palette */
typedef struct { u16 h[7]; } RowBoardPages;
typedef struct { u8 c[2][4]; } TableColumns;
typedef struct { u8 b[10]; } SpriteBytes;
typedef struct {
    u8 u, v;
    u16 w;
    s16 h;
    u16 clut;
    u16 tpage;
} ScoreCell; /* TexCell */
typedef struct {
    u8 u, v;
    s16 w, h;
    u16 clut;
    u16 tpage;
} EndMenuCell;
typedef struct { u16 v[16]; } CourseLengths;
typedef struct { s32 v[2][10][8]; } BaseSpeeds;
typedef struct { s16 v[2][10][8]; } RiderPathTable;
typedef struct { s16 v[10]; } CourseSpeeds;
typedef struct {
    s16 x, y, z, a, b, c, d, e;
} SavedStep; /* what a replay keeps of a step (Rider_SaveState) */
typedef struct {
    u16 unused0;
    u16 count;
    u32 time;
} AnimFrame; /* the keys of one frame */
typedef struct {
    s16 board;
    s16 sc[2];
    u8 pad6[0x88];
    u16 gap;          /* 0x8E */
    s32 sum;
    s16 pts[10];      /* 0x94 */
} ContestTableRider; /* 0xA8 */
typedef struct {
    s32 n;
    s32 run, pad8;
    ContestTableRider e[8];
} ContestTable;
typedef struct {
    u32 value;
    u8 name[4];
    u8 board;
    u8 kind;
    u8 pad[2];
} RecordEntry;                /* one ranking entry (12 bytes) */
typedef struct {
    u8 pad0[0xC];
    s32 count;
} ModelPartHead; /* the beginning of a model */
typedef struct {
    s32 anim[2];  /* the first one, then the one that repeats */
    s32 which;
    s32 step;
    s32 base;
} EndPose;
typedef struct {
    s32 v[4];
} GonePlace;
typedef struct {
    u32 *buf[2];      /* run-length data */
    s32 cur;
    u32 *vlc[2];      /* 0xC, decoded slices of the picture */
    s32 vcur;         /* 0x14 */
    RECT r[2];     /* 0x18, the two display areas */
    s32 dcur;         /* 0x28 */
    RECT slice;    /* 0x2C, the part being loaded */
    s32 done;         /* 0x34 */
} MovieBuffers;

/* a light of a course, and the same as 4 words (Lights_Set, Anim_SetLights) */
typedef struct { s32 x, y, z; u8 r, g, b, pad; } SceneLight; /* GsF_LIGHT */
typedef struct {
    s32 w[4];
} LightWords;

/* start angles and heights per course, for the three slots side by side */
typedef struct {
    s32 v[16][3];
} StartPlaces;
extern StartPlaces g_StartX;
extern StartPlaces g_StartZ;

/* the course's walls and lines: corners (8 bytes) and lines (6 bytes) */
extern u8 *g_WallPoints;
extern u8 *g_WallLines;

/* the course's rails */
typedef struct {
    s32 piece;
    s32 x;
    u8 pad8[0xC];
} RailEntry; /* 0x14 */
extern s32 g_RailCount;      /* number of tables */
extern RailEntry *g_Rails[2];
extern s32 g_RailLengths[2];   /* entries in each */

#endif /* OVL_SHARED_H */

#include "common.h"
#include "psyq.h"

/* One entry per disc file, filled by File_InitTable (see docs/overlays.md) */
typedef struct {
    u32 pos;     /* CdlLOC, copied as one word */
    u32 size;
} FileEntry;

extern FileEntry g_FileTable[];

#include "game.h"

/* 12-byte record searched by func_8001DA98 / func_8001DAD4 (3 entries) */
typedef struct {
    u32 unk0;
    s32 unk4;
    s32 unk8;
} Unk12;

/* Texture page coordinates of a 16x16 sprite (func_80012AE8) */
typedef struct {
    u8 u;
    u8 v;
    u16 clut;
} SpriteUV;

/* Source rectangle of a free-size sprite (func_80012950) */
typedef struct {
    u8 u;
    u8 v;
    u16 w;
    u16 h;
    u16 clut;
} SpriteRect;

/* One queued file read, 20 of them at D_800502E8 (File_Read) */
typedef struct {
    void *cur;     /* where the next sector goes */
    void *dest;
    void *arg2;
    s32 flags;     /* 0 = free slot */
    s32 index;     /* file number in g_FileTable */
    s32 size;
    s32 lba;       /* start sector */
    s32 remaining; /* bytes left */
} FileRequest;

/* One of the two display buffers (func_80012868) */
typedef struct {
    DRAWENV draw;
    DISPENV disp;
    s32 unk70;
    void *unk74;
    s32 unk78;
} DisplayBuffer;

/* Menu/state entry read by func_8001D8B4 */
typedef struct {
    s32 active;
    s32 unk4;
    u8 unk8;
    u8 unk9;
    s16 unkA;
    s16 unkC;
} UnkD8B4;

/* Image with a 256-colour palette and 8-bit pixels (func_8001ADC8) */
typedef struct {
    u8 unk0[0x10];
    u16 clut[256];
    u8 pixels[0x2000];
} Image8;

/* Heap block header (16 bytes); the block's data follows it */
typedef struct HeapBlock {
    struct HeapBlock *prev;
    struct HeapBlock *next;
    u32 size; /* data bytes, multiple of 16 */
    s32 used;
} HeapBlock;

/* Memory card file name, copied by value (char array, so unaligned copy) */
typedef struct {
    char s[24];
} CardName;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Unk16;

/* 8-byte record, 16 of them at D_80058C48 (func_80016804) */
typedef struct {
    s32 unk0;
    u8 unk4;
    u8 unk5;
    u8 pad6[2];
} Unk8;

/* 0x22-byte record, 2 of them at D_80058F00 (func_8001B64C) */
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 pad3[0x1F];
} Unk22;

extern s32 func_80018808(void);
/* Memory card save header pieces */
typedef struct { u8 b[0x41]; } CardTitle;
typedef struct { u8 b[0x20]; } CardClut;
typedef struct { u8 b[0x180]; } CardIcon;
extern CardTitle D_80010A48;
extern CardClut D_80010A8C;
extern CardIcon D_80010AAC;
extern u8 D_80010A3C[];
extern CardTitle D_8001030C;
extern CardClut D_80010350;
extern CardIcon D_80010370;
extern s32 func_80018044(u8 *buf, s32 type, s32 frames, u8 *clut, u8 *icon, u8 *title);
extern TILE *func_80018604(u_long *ot, TILE *tile);
/* Draw string `text` at (x, y) with font cells from `font` (func_80012C30) */
extern void *func_80012C30(u_long *ot, void *p, RECT *font, s32 clut, s32 x, s32 y, char *text, u8 *rgb, u16 flag);
typedef struct { u8 c[8]; } RgbPair; /* two 4-byte colours */
extern RECT D_80010250;
extern RgbPair D_80010258;
extern char D_80010260[], D_80010270[], D_80010280[], D_800102A4[];
extern char D_800102B4[], D_800102C4[], D_800102D4[];
extern s32 func_80013C70(void);
extern s32 func_8001EC78(u16 *tim); /* upload a TIM image */
extern void func_80013FB8(s32 slot);
extern void *func_8001579C(void); /* load a random loading screen */
extern s32 func_8001EFE4(u16 *img, s32 x, s32 y, s32 cx, s32 cy); /* image upload at given places */
extern s16 D_8004534C;
extern u32 func_8001B320(s32 port, u8 *info); /* read pad */
extern s32 func_8001F378(void *ptr);
extern s32 func_8003D714(s32, s32, s32);
extern s32 func_8001C6EC(GameState *state, s32 arg1);
extern void func_8001BA78(void);
extern void __main(void);
extern void LoadingScreen_Show(s32 type);
extern void func_8001787C(void);
extern s32 Overlay_Load(s32 mode, s32 arg1);
typedef struct OverlayTable { s32 v[14]; } OverlayTable;
extern OverlayTable g_OverlayFileIds; /* File_Read index per game mode */
extern OverlayTable g_OverlayEnds;    /* end of each overlay = start of free heap */
extern void *g_OverlayLoadAddr;
extern s32 func_800195F8(u8 *data, u8 *out);
extern void func_8001F150(s32 start, s32 end);
extern u8 D_80010514[]; /* "bu00:BASCUS-94358SAVE0" */
extern u8 D_800104F0[]; /* card file name of the second save */
extern char *D_80047D5C[3];
extern s32 D_80047D68;
extern s16 D_800570DC;
typedef struct Blob5C { s32 v[23]; } Blob5C;
typedef struct Blob14 { s16 v[10]; } Blob14;
extern Blob5C D_80058BA0, D_80058E68;
extern Blob14 D_80058C00, D_80058EC8;
extern RECT D_80058F70, D_8005AA90;
extern s16 D_80058ADC, D_80058ADE, D_80058B00, D_80058B02;
extern s32 func_80019154(u8 *data, u8 *out);
extern s32 func_8001BF48(s32 tries);
extern s32 func_8001BFFC(void);
extern u8 D_800506A7[]; /* last byte of the 8-byte link cable send buffer */
extern u8 D_800506A8[8]; /* link cable receive buffer */
#define LINK_SEND (D_800506A7 - 7)
extern s32 func_8005AB6C(GameState *state); /* entry point of the loaded overlay */
extern void func_8001228C(void);
extern void func_80015814(void);
extern void func_80016EE4(void);
extern void func_8001B9A4(void);
extern s32 func_8001C0F4(GameState *state, s32 arg1);
extern void func_80012508(void);
extern void func_8001B59C(void);
extern void func_8001B64C(void);
extern void func_8001263C(void);
extern void func_80044938(void);
extern void *func_8001F1A0(u32 size); /* heap alloc */
extern void *func_8001F28C(s32 size);
extern void *func_8001F4A8(void *ptr, u32 size);
extern s32 func_80018768(u8 *data);
extern void func_8001B228(void);
extern void func_8001F824(void);
extern void func_8001E8C0(void);
extern void func_800140A0(u8 intr, u8 *result); /* CD ready callback */
extern s16 func_8001AEE0(s32 slot);
extern void func_8003D0D4(void);
extern s32 func_8001C068(s32 which);
extern DR_TPAGE *func_80012B6C(u_long *ot, DR_TPAGE *p, s32 tpage);
extern void func_800178CC(s32 *events);
extern s32 func_80017B64(s32 *events);
extern s32 func_80017CFC(s32 *events);
extern s32 func_8001A4D4(s32 slot, u8 *buf);
extern void func_80015508(void);
extern void func_80014388(void);
extern void func_800143E0(s32 mode, s32 *info);
extern void func_800178AC(void);
extern void func_8001BF08(void);
extern void func_8003D10C(void);
extern s32 func_8001E968(char *name, void **out, s32 high);
extern s32 func_8001EEE0(u16 *img);
extern void *func_8001EA54(char *name, void *buf, s32 sector, s32 count);
extern u32 func_800181D4(u8 *data, u32 size);
extern s32 File_Read(s32 index, void *dest, void *arg2, s32 arg3);

/* Globals (names to come as their purpose becomes clear) */
extern u16 D_800478D0;
extern u16 D_80047D10;
extern s32 D_80047D14;
extern s32 D_80047D18[];
extern s32 D_8005802C;
extern u8 D_80010508[]; /* save magic, byte 7 = version */
extern s32 D_80045370;
extern s32 D_80057FDC;
extern Unk16 D_80057FE0[2];
/* Analog calibration: two sticks (x/y centre, dead zone, range), then negCon */
typedef struct {
    u16 center[2];
    u16 dead;
    s16 range;
} StickCal;
typedef struct {
    u16 min;
    s16 range;
} TwistCal;
extern StickCal D_80057FC2[2];
extern u16 D_80057FD2; /* negCon twist centre */
extern u16 D_80057FD4; /* negCon twist dead zone */
extern s16 D_80057FD6; /* negCon twist range */
extern TwistCal D_80057FD8; /* negCon buttons I, II, L */
/* Controller receive buffer (InitPAD), one per port */
typedef struct {
    u8 status;     /* 0 = data valid */
    u8 type;       /* 0x41 digital, 0x73 analog, 0x53 analog joystick, 0x12 mouse */
    u8 buttons[2]; /* active low */
    u8 analog[4];
    u8 rest[0x1A];
} PadBuf;
extern PadBuf D_80058B58[2];
extern s16 D_80058030, D_80058032, D_80058034, D_80058036;
extern s16 D_80058BA4, D_80058BA6, D_80058BA8, D_80058BAA;
extern u8 D_80058BB6, D_80058BB7;
extern s16 D_80058C04, D_80058C06;
extern u8 D_80058C10;
extern s32 D_80058E10, D_80058E18;
extern s16 D_80058F74, D_80058F76;
extern char D_800102E8[];      /* "bu00:BASCUS-94358SAVE0" */
extern CardName D_80010C2C;
extern CardName D_80010538;    /* card file name for the replay/ghost saves */
extern s32 func_80019920(char *name, u8 *buf, u32 slot, s32 kind);
extern void func_8001A3DC(u8 *dst, u8 *src, u32 size);
extern s32 func_8001B1AC(u8 *data);
extern CardName D_80010A00;
extern s32 func_8001E6F4(char *name, s32 x, s32 y, s32 w, s32 h, u8 *buf);
extern int func_80044860(int fd, void *buf, int len); /* PCwrite */
extern s32 func_80018968(char *name, u8 *buf);
extern void func_80018CC0(u8 *body);
extern s32 D_80057118;    /* 8 records of 0xA8 bytes start around here */
extern u16 D_80057124[];
extern s16 D_800570EC, D_800570EE, D_800570F2;
typedef struct CardResults { s32 v[5]; } CardResults;
extern CardResults D_80010224;
typedef struct CardResults4 { s32 v[4]; } CardResults4;
extern CardResults4 D_80010238;
typedef struct SpriteTile { SpriteRect r; u16 tpage; } SpriteTile;
typedef struct SpriteTile2 { SpriteTile t[2]; } SpriteTile2;
extern SpriteTile2 D_8001125C;
extern CardName D_80010A24;    /* "bu00:BASCUS-94358BOARDn" for writing */
extern s32 func_8001AAD0(char *name, u8 *buf, s32 slot);
extern void func_8001ADC8(Image8 *dst, u16 *clut, u8 *pixels);
typedef struct FileIds10 { s16 v[10]; } FileIds10;
extern FileIds10 D_80010C58; /* course file per course number */
typedef struct FileIds8 { s16 v[8]; } FileIds8;
extern FileIds8 D_80010C94; /* file per choice, 4 tables used by mode 13 */
extern FileIds8 D_80010CA4;
extern FileIds8 D_80010CB4;
extern FileIds8 D_80010CC4;
typedef struct FileIds7 { s32 v[7]; } FileIds7;
extern FileIds7 D_80011158; /* course file per course */
extern s16 D_80010CE4[];    /* first variant (x4) per course */
/* Race setup passed to func_8001D5C8 */
typedef struct {
    s16 course;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s32 unk8[4];
    s32 mode;
} RaceSetup;
/* Flat 2D mesh: groups of triangles over a shared vertex list */
typedef struct { s16 first; s16 count; } MeshGroup;
typedef struct { s16 a; s16 b; s16 c; } MeshTri;
typedef struct { s16 x; s16 y; } MeshVert;
typedef struct {
    s32 unk0;
    s32 tris;      /* byte offset of the MeshTri list */
    s32 verts;     /* byte offset of the MeshVert list */
    MeshGroup groups[1];
} Mesh2D;
typedef struct { u8 c[4]; } Rgb4;
extern Rgb4 D_80011258; /* default mesh colour */
extern s16 D_800570EA; /* {0, -1, -2, 1, -3}: ok, error, timeout, new card (ok), new card (error) */    /* card file name, byte 22 = slot digit */    /* "bu00:BASCUS-94358BOARDn" */
extern char D_8001006C[]; /* "\\INIT.BIN;1" */
extern s16 D_80058C0A;   /* GsDISPENV.screen.y? */
extern s16 D_80058C0E;   /* GsDISPENV.screen.h? */
extern s32 D_80045350;
extern s32 D_80045354;
extern u8 D_8001052C[]; /* "CB2ASAVE" */
extern char D_80010C50[]; /* "sio:" (link cable serial port) */
extern s32 D_80045364; /* last used FileRequest slot */
extern FileRequest D_800502E8[20];
extern s32 D_80045368;          /* FileRequest slot being read */
extern volatile s32 D_80045358; /* CD callback count */
extern volatile s32 D_8004535C; /* CD error count */
extern volatile s32 D_80045360; /* CD reseek count */
extern s16 D_800570D2[];
extern u16 D_800570D4;
extern s16 D_800570D6;
extern s16 D_800570D8;
extern s16 D_80058F68;
extern s16 D_8005A7B0;
extern u8 D_8005AB20;
extern u8 D_8005AB21;
extern u8 D_8005AB22;
extern s32 D_8005AB28;
extern s32 D_8005AB30;
extern s16 D_80058B14;
extern s16 D_80058B16;
extern CdlLOC D_80050570[];
extern s32 D_80047CF4;
extern volatile u16 D_80050568; /* changed by an interrupt callback */
extern s32 D_80058B0C;
extern Unk8 D_80058C48[16];
extern Unk22 D_80058F00[2];
extern s32 D_8005A7AC;
extern s32 D_8005AB2C;
extern s32 D_80050680;
extern CdlLOC D_80050690;
extern s32 D_80050694;
extern s32 D_80050698; /* memory card file handles, -1 = closed */
extern s32 D_8005069C;
extern s32 D_800506B0;
extern s32 D_800506B4;
extern s16 D_800570CA;
extern s16 D_800570CC;
extern s16 D_800570CE;
extern s16 D_800570D0;
extern s32 D_800570E0;
extern char D_80010200[]; /* "\\LOAD\\LOAD.DAT;1" */
extern u8 D_80010C44[];   /* "ORGBOARD" save magic */
extern s32 D_80050688;
extern s32 D_8005068C;
extern s16 D_80057FB8; /* CD audio volume */
extern s16 D_80057FBA; /* sound effect volume */
extern s16 D_80057FBC;
extern s16 D_80057FBE;
extern u16 D_80057FC0;
extern s32 D_80058090[];
extern s32 D_80058F98;  /* SPU address of the sound bank */
extern s32 *D_80058FA0; /* offsets of each sound in the bank */
extern u8 D_80010300[]; /* "CB2ASAVE" */
extern u8 D_80010A18[]; /* "GHOSTDAT" */
extern s32 D_80058000;
extern Unk16 D_80058004[2];
extern s32 D_80058C14; /* number of allocations */
extern s32 D_80058C40;
extern char D_80058D10[256];
extern HeapBlock *D_80058F7C; /* first heap block */
extern s32 D_8005A7C0;
extern HeapBlock *D_8005AB1C; /* last heap block */
extern s32 D_8005AB54;
extern s32 D_8005AB5C;
extern s32 D_80058B10;
extern u8 D_80058CC8[64];
extern s32 D_8005A7B8;

void main(void) {
    GameState state;
    CdlFILE file;
    s32 next;

    /* GCC inserts the __main() call (static constructors) itself */
    next = 6;
    func_8001228C();
    func_80015814();
    func_80016EE4();
    func_8001B9A4();
    CdSearchFile(&file, D_8001006C);
    g_FileTable[0].pos = *(u32 *)&file.pos;
    g_FileTable[0].size = file.size;
    func_8001C0F4(&state, 1);
    do {
        state.unk4 = Overlay_Load(state.mode, state.unk4);
        LoadingScreen_Show(next);
        func_80012508();
        func_8001B59C();
        next = func_8005AB6C(&state);
        func_8001B64C();
        func_8001263C();
    } while (next != -1);
    func_80044938();
}

/* Boot-time hardware and graphics init */
void func_8001228C(void) {
    RECT rect;

    EnterCriticalSection();
    SetVideoMode(0);
    ResetCallback();
    func_8001B228();
    ChangeClearPAD(0);
    ResetGraph(0);
    func_8001F824();
    func_8001787C();
    rect.w = 1024;
    rect.x = 0;
    rect.y = 0;
    rect.h = 512;
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);
    GsInitGraph(320, 240, 4, 1, 0);
    D_80058C0A = 0;
    D_80058C0E = 239;
    GsDefDispBuff(0, 0, 0, 240);
    GsInit3D();
    func_8001E8C0();
    ExitCriticalSection();
    SetDispMask(1);
}

/* Shut down all hardware callbacks and libraries */
void func_80012378(void) {
    CdSyncCallback(0);
    CdReadyCallback(0);
    DrawSyncCallback(0);
    SpuSetKey(SpuOff, 0xFFFFFF);
    SpuQuit();
    func_8001BA78();
    ResetGraph(3);
    CdFlush();
    StopPAD();
    func_800178AC();
    PadStop();
    StopCallback();
}

/* Load the overlay for game mode `mode`, give the memory after it to the heap */
s32 Overlay_Load(s32 mode, s32 size) {
    OverlayTable ids = g_OverlayFileIds;
    OverlayTable ends = g_OverlayEnds;
    s32 heapEnd;

    File_Read(ids.v[mode], g_OverlayLoadAddr, NULL, 1);
    heapEnd = 0x801F1E00 - size;
    func_8001F150(ends.v[mode], heapEnd);
    return heapEnd;
}

/* Save a copy of the current screen/GS settings */
void func_80012508(void) {
    D_80058E68 = D_80058BA0;
    D_80058EC8 = D_80058C00;
    D_8005AA90 = D_80058F70;
    D_80058ADC = D_80058030;
    D_80058ADE = D_80058032;
    D_80058B00 = D_80058034;
    D_80058B02 = D_80058036;
}

/* Restore the screen settings saved by func_80012508 */
void func_8001263C(void) {
    D_80058BA0 = D_80058E68;
    D_80058C00 = D_80058EC8;
    D_80058F70 = D_8005AA90;
    D_80058030 = D_80058ADC;
    D_80058032 = D_80058ADE;
    D_80058034 = D_80058B00;
    D_80058036 = D_80058B02;
}

/* Set the screen resolution (interlaced if taller than 256) */
void func_80012770(s32 w, s32 h) {
    s32 noninterlaced = h < 257;

    D_80058C0E = 239;
    D_80058BA8 = w / 2;
    D_80058BAA = h / 2;
    D_80058C04 = w;
    D_80058C06 = h;
    D_80058C0A = 0;
    D_80058C10 = !noninterlaced;
    D_80058BA4 = w;
    D_80058BA6 = h;
    D_80058BB6 = 1;
    D_80058BB7 = 0;
    D_80058E10 = w;
    D_80058E18 = h;
    D_80058F74 = w;
    D_80058F76 = h;
    D_80058032 = 0;
    D_80058030 = 0;
    D_80058034 = 0;
    if (noninterlaced) {
        D_80058036 = 256;
    } else {
        D_80058036 = 0;
    }
    GsInit3D();
}

void func_80012868(DisplayBuffer *db, s32 size) {
    SetDefDrawEnv(&db[0].draw, 0, 256, 320, 240);
    SetDefDrawEnv(&db[1].draw, 0, 0, 320, 240);
    db[0].draw.r0 = db[0].draw.g0 = db[0].draw.b0 = 0;
    db[1].draw.r0 = db[1].draw.g0 = db[1].draw.b0 = 0;
    db[0].draw.isbg = 1;
    db[1].draw.isbg = 1;
    SetDefDispEnv(&db[0].disp, 0, 0, 320, 240);
    SetDefDispEnv(&db[1].disp, 0, 256, 320, 240);
    db[0].disp.screen.h = 239;
    db[1].disp.screen.h = 239;
    db[0].disp.screen.y = 0;
    db[1].disp.screen.y = 0;
    db[0].unk74 = func_8001F1A0(size);
    db[1].unk74 = func_8001F1A0(size);
}

/* Add a free-size sprite at (x, y), shaded grey by `shade` */
/* Old-style (K&R) definition: callers pass x, y, shade as plain ints */
SPRT *func_80012950(ot, sprt, x, y, rect, shade)
    u_long *ot;
    SPRT *sprt;
    s16 x;
    s16 y;
    SpriteRect *rect;
    u8 shade;
{
    setSprt(sprt);
    sprt->w = rect->w;
    sprt->h = rect->h;
    sprt->r0 = sprt->g0 = sprt->b0 = shade;
    setXY0(sprt, x, y);
    sprt->u0 = rect->u;
    sprt->v0 = rect->v;
    sprt->clut = rect->clut;
    addPrim(ot, sprt);
    return sprt + 1;
}

/* Add a free-size sprite, coloured by rgb (or neutral grey), optionally semi-transparent */
SPRT *func_800129E8(u_long *ot, SPRT *p, s16 x, s16 y, SpriteRect *rect, u8 *rgb, s32 semi) {
    SPRT *sprt = p++;

    setSprt(sprt);
    sprt->w = rect->w;
    sprt->h = rect->h;
    if (rgb != NULL) {
        setRGB0(sprt, rgb[0], rgb[1], rgb[2]);
    } else {
        sprt->r0 = sprt->g0 = sprt->b0 = 0x80;
    }
    setXY0(sprt, x, y);
    sprt->u0 = rect->u;
    sprt->v0 = rect->v;
    sprt->clut = rect->clut;
    setSemiTrans(sprt, semi);
    addPrim(ot, sprt);
    return p;
}

/* Add a 16x16 sprite at (x, y), shaded grey by `shade` */
SPRT_16 *func_80012AE8(u_long *ot, SPRT_16 *sprt, s16 x, s16 y, SpriteUV *uv, u8 shade) {
    setSprt16(sprt);
    setXY0(sprt, x, y);
    sprt->r0 = sprt->g0 = sprt->b0 = shade;
    sprt->u0 = uv->u;
    sprt->v0 = uv->v;
    sprt->clut = uv->clut;
    addPrim(ot, sprt);
    return sprt + 1;
}

/* Add a texture-page change (GP0 0xE1) to the ordering table */
DR_TPAGE *func_80012B6C(u_long *ot, DR_TPAGE *p, s32 tpage) {
    DR_TPAGE *tp = p++;

    setlen(tp, 1);
    tp->code[0] = 0xE1000000 |
                  ((GetGraphType() == 1 || GetGraphType() == 2) ? tpage & 0x27FF : tpage & 0x9FF);
    addPrim(ot, tp);
    return p;
}

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly.
   Same family as func_80012EA0: logic and stores right, register allocation and
   scheduling differ (the original keeps text in t1, x in t5, p in a1/t0). */
/* Draw string `text` at (x, y) with glyph sprites cut from the font sheet at
   `font` (VRAM rect, one w x h cell per glyph code, 16 cells per row), then set
   the sheet's texture page. `rgb` (NULL = neutral) gives the colour, and rgb[3]
   is subtracted from each code (the sheet's first character). flag >= 0x80
   makes the text semi-transparent with blend mode flag & 3 */
void *func_80012C30(u_long *ot, void *prims, RECT *font, s32 clut, s32 x, s32 y, char *text, u8 *rgb, u16 flag) {
    SPRT *p = prims;
    SPRT *sprt;
    DR_TPAGE *tp;
    DR_TPAGE *dp;
    s32 u;
    s32 v;
    s32 tpage;
    u8 c;
    u8 code;

    u = (s16)(font->x % 64) * 4;
    v = (s16)(font->y % 256);
    c = *text;
    while (c != 0) {
        code = c;
        sprt = p++;
        setSprt(sprt);
        text++;
        sprt->w = font->w;
        sprt->x0 = x;
        sprt->y0 = y;
        sprt->h = font->h;
        if (rgb != NULL) {
            setRGB0(sprt, rgb[0], rgb[1], rgb[2]);
            code = c - rgb[3];
        } else {
            sprt->r0 = sprt->g0 = sprt->b0 = 0x80;
        }
        sprt->u0 = u + (code & 0xF) * font->w;
        sprt->clut = clut;
        sprt->v0 = v + (code >> 4) * font->h;
        if (flag >= 0x80) {
            setSemiTrans(sprt, 1);
        } else {
            setSemiTrans(sprt, 0);
        }
        addPrim(ot, sprt);
        c = *text;
        x += font->w;
    }
    tp = (DR_TPAGE *)p;
    dp = tp + 1;
    setlen(tp, 1);
    tpage = ((flag & 3) << 5) | ((font->y & 0x100) >> 4) | ((font->x & 0x3FF) >> 6);
    tp->code[0] = 0xE1000000 |
                  ((GetGraphType() == 1 || GetGraphType() == 2) ? tpage & 0x27FF : tpage & 0x9FF);
    addPrim(ot, tp);
    return dp;
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_80012C30);
#endif

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly. */
/* Near-match draft (steps 61, 80). Same instructions, one too few (147 vs 148).
   Step 80 fixes: w/h are stored before x/y, u0 before v0/clut, and the return
   pointer `dp = tp + 1` is computed before the GetGraphType calls (keeps y in s3
   like the original). Left: the original keeps ot in s1 and shares s2 between the
   constant 4 and tpage, and reads `value` into a0. Tried reusing u/v/i/n/x/value
   for tpage (worse). Earlier: inlining func_80012B6C, K&R, s16 params. */

/* Draw `value` in decimal at (x, y) with digit sprites cut from the strip at `strip`
   (VRAM rect, one w x h cell per digit), then set the strip's texture page */
DR_TPAGE *func_80012EA0(u_long *ot, SPRT *p, RECT *strip, s16 clut, s32 x, s32 y, u32 value, u8 *rgb) {
    s32 digits[16];
    s32 n;
    s32 i;
    s32 u;
    s32 v;
    SPRT *sprt;
    DR_TPAGE *tp;
    DR_TPAGE *dp;
    s32 tpage;

    n = 0;
    do {
        digits[n++] = value % 10;
        value /= 10;
    } while (value != 0);
    u = (s16)(strip->x % 64) * 4;
    v = (s16)(strip->y % 256);
    for (i = n - 1; i >= 0; i--) {
        sprt = p++;
        setSprt(sprt);
        sprt->w = strip->w;
        sprt->h = strip->h;
        setXY0(sprt, x, y);
        if (rgb != NULL) {
            setRGB0(sprt, rgb[0], rgb[1], rgb[2]);
        } else {
            sprt->r0 = sprt->g0 = sprt->b0 = 0x80;
        }
        sprt->u0 = u + digits[i] * strip->w;
        sprt->v0 = v;
        sprt->clut = clut;
        addPrim(ot, sprt);
        x += strip->w;
    }
    tp = (DR_TPAGE *)p;
    dp = tp + 1;
    setlen(tp, 1);
    tpage = ((strip->y & 0x100) >> 4) | ((strip->x & 0x3FF) >> 6);
    tp->code[0] = 0xE1000000 |
                  ((GetGraphType() == 1 || GetGraphType() == 2) ? tpage & 0x27FF : tpage & 0x9FF);
    addPrim(ot, tp);
    return dp;
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_80012EA0);
#endif

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly.
   Same family as func_80012EA0 / func_80012C30. */
/* Draw `value` in decimal, right-aligned in a field of `width` digits starting at
   (x, y), with digit sprites cut from the strip at `strip` (one w x h cell per
   digit); stops early when the remaining value is 0. Then sets the strip's page */
DR_TPAGE *func_800130F0(u_long *ot, SPRT *p, RECT *strip, s16 clut, s32 x, s32 y, s32 value, s32 width, u8 *rgb) {
    SPRT *sprt;
    DR_TPAGE *tp;
    DR_TPAGE *dp;
    s32 u;
    s32 v;
    s32 i;
    s32 tpage;
    s16 xx;

    xx = x + strip->w * width;
    u = (s16)(strip->x % 64) * 4;
    v = (s16)(strip->y % 256);
    for (i = 0; i < width; i++) {
        sprt = p++;
        setSprt(sprt);
        sprt->w = strip->w;
        xx -= strip->w;
        sprt->x0 = xx;
        sprt->y0 = y;
        sprt->h = strip->h;
        if (rgb != NULL) {
            setRGB0(sprt, rgb[0], rgb[1], rgb[2]);
        } else {
            sprt->r0 = sprt->g0 = sprt->b0 = 0x80;
        }
        sprt->v0 = v;
        sprt->clut = clut;
        sprt->u0 = u + ((u32)value % 10) * strip->w;
        value = (u32)value / 10;
        addPrim(ot, sprt);
        if (value == 0) {
            break;
        }
    }
    tp = (DR_TPAGE *)p;
    dp = tp + 1;
    setlen(tp, 1);
    tpage = ((strip->y & 0x100) >> 4) | ((strip->x & 0x3FF) >> 6);
    tp->code[0] = 0xE1000000 |
                  ((GetGraphType() == 1 || GetGraphType() == 2) ? tpage & 0x27FF : tpage & 0x9FF);
    addPrim(ot, tp);
    return dp;
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_800130F0);
#endif

/* Texture cell: position in the texture page, size, palette and page */
typedef struct {
    u8 u, v;
    u16 w;
    s16 h;
    u16 clut;
    u16 tpage;
} TexCell;

/* Draw texture cell `t` rotated by `angle` and scaled by `scale`/256 around
   (x, y); `rgba` (NULL = neutral) gives the colour and, if rgba[3], semi-transparency */
POLY_FT4 *func_80013340(u_long *ot, POLY_FT4 *p, TexCell *t, s32 x, s32 y, s32 angle, s32 scale, u8 *rgba) {
    POLY_FT4 *poly;
    s32 l, r, top, bottom;
    s32 s, c;

    l = -((s16)t->w / 2 * scale) >> 8;
    r = ((s16)t->w + 1) / 2 * scale >> 8;
    top = -(t->h / 2 * scale) >> 8;
    bottom = (t->h + 1) / 2 * scale >> 8;
    s = rsin(angle);
    c = rcos(angle);
    poly = p++;
    setPolyFT4(poly);
    poly->clut = t->clut;
    poly->tpage = t->tpage;
    if (rgba == NULL) {
        poly->r0 = poly->g0 = poly->b0 = 0x80;
    } else {
        poly->r0 = rgba[0];
        poly->g0 = rgba[1];
        poly->b0 = rgba[2];
        if (rgba[3] != 0) {
            setSemiTrans(poly, 1);
        }
    }
    poly->u0 = poly->u2 = t->u;
    poly->u1 = poly->u3 = t->u + t->w;
    poly->v0 = poly->v1 = t->v;
    poly->v2 = poly->v3 = t->v + t->h;
    poly->x0 = x + ((l * c - top * s) >> 12);
    poly->x1 = x + ((r * c - top * s) >> 12);
    poly->x2 = x + ((l * c - bottom * s) >> 12);
    poly->x3 = x + ((r * c - bottom * s) >> 12);
    poly->y0 = y + ((l * s + top * c) >> 12);
    poly->y1 = y + ((r * s + top * c) >> 12);
    poly->y2 = y + ((l * s + bottom * c) >> 12);
    poly->y3 = y + ((r * s + bottom * c) >> 12);
    addPrim(ot, poly);
    return p;
}

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly. */
/* Near-match draft (step 64). Needs POLY_FT4/setPolyFT4 (include/psyq.h) and maspsx
   --expand-div (now on). The loop body matches instruction for instruction. Only the
   prologue differs: the original copies x (a3) into s1 for the `poly->x2 = x` store
   and saves an unused s2 (frame 0x10 vs 8). Also tried: K&R definitions, s16/s32/u16
   for x/y/step, and casts on the store. */

/* Draw a texture cell as 3 stacked quads, each shifted right by `step`
   (a slanted, italic-like strip), top at y */
POLY_FT4 *func_80013654(u_long *ot, POLY_FT4 *p, s32 step, u16 x, s32 y, TexCell *t) {
    POLY_FT4 *poly;
    s32 i;
    u8 v;

    for (i = 0; i < 3; i++) {
        poly = p++;
        setPolyFT4(poly);
        poly->x2 = x;
        poly->x0 = x + (i + 1) * step;
        poly->x2 += i * step;
        poly->x3 = poly->x2 + t->w;
        poly->x1 = poly->x0 + t->w;
        poly->y0 = poly->y1 = (i < 2) ? y + t->h / (i + 2) : y;
        poly->y2 = poly->y3 = y + t->h / (i + 1);
        poly->u0 = poly->u2 = t->u;
        poly->u1 = poly->u3 = t->u + t->w;
        v = t->v;
        poly->v1 = (i < 2) ? v + t->h / (i + 2) : v;
        poly->v0 = poly->v1 = poly->v1;
        poly->v2 = poly->v3 = t->v + t->h / (i + 1);
        poly->clut = t->clut;
        poly->r0 = poly->g0 = poly->b0 = 0x80;
        poly->tpage = t->tpage;
        addPrim(ot, poly);
    }
    return p;
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_80013654);
#endif

/* Add a DR_ENV that sets the drawing offset to the centre of (x, y, w, h) */
DR_ENV *func_800138D0(u_long *ot, DR_ENV *dr, s16 x, s16 y, s32 w, s32 h) {
    DRAWENV env;
    DR_ENV *d = dr++;

    env.clip.x = x;
    env.clip.y = y;
    env.clip.x = 0;
    env.clip.y = 0;
    env.tpage = 0;
    env.dtd = 0;
    env.dfe = 0;
    env.isbg = 0;
    env.r0 = env.g0 = env.b0 = 0;
    env.clip.w = w;
    env.ofs[0] = x + w / 2;
    env.clip.h = h;
    env.ofs[1] = y + h / 2;
    env.clip.w = 0;
    env.clip.h = 0;
    SetDrawEnv(d, &env);
    addPrim(ot, d);
    return dr;
}

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly. */
/* func_800139C4 - mirror two 4096-byte rows (swap bytes end to end).
 * NEAR MATCH: same 23 instructions and order; only registers differ (the original
 * puts the left pointer in a0 and j in a1; GCC picks v1 / a2). Tried 20+ forms:
 * declaration orders, pointer arithmetic styles, index vs pointer, j++ placement.
 * The sibling func_80013A20 (nibble-swapped mirror) has the same problem. */
void func_800139C4(u8 *buf) {
    s32 i, j;
    u8 *a, *b;
    u8 t;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 0x800; ) {
            a = &buf[(i << 12) + j];
            j++;
            b = &buf[(i + 1) * 0x1000 - j];
            t = *a;
            *a = *b;
            *b = t;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_800139C4);
#endif

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly.
   Same register-allocation problem as func_800139C4. */
/* Mirror two 2048-byte rows of 4-bit pixels: swap bytes end to end and swap the
   two pixels (nibbles) inside each byte */
void func_80013A20(u8 *buf) {
    s32 i, j;
    u8 *a, *b;
    u8 x, y;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 0x400;) {
            a = &buf[(i << 11) + j];
            j++;
            b = &buf[(i + 1) * 0x800 - j];
            x = *a;
            y = *b;
            x = ((x << 4) & 0xF0) | (x >> 4);
            y = ((y << 4) & 0xF0) | (y >> 4);
            *a = y;
            *b = x;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_80013A20);
#endif

/* Look up every file name once and remember where it is on the disc.
   Entry 0 (INIT.BIN) is filled by main() before INIT runs. */
void File_InitTable(char **names, s32 count) {
    CdlFILE file;
    s32 i;

    for (i = 1; i < count; i++) {
        CdSearchFile(&file, names[i]);
        g_FileTable[i].pos = *(u32 *)&file.pos;
        g_FileTable[i].size = file.size;
    }
}

/* Seek to the start of file `index` in g_FileTable */
void func_80013B30(s32 index) {
    CdControlF(CdlSeekL, (u_char *)&g_FileTable[index]);
}

/* Queue a read of file `index` into dest: takes the next of the 20 request
   slots, -1 if it is still busy, else returns the file's size */
s32 File_Read(s32 index, void *dest, void *arg2, s32 flags) {
    s32 next;

    next = (D_80045364 + 1) % 20;
    if (D_800502E8[next].flags != 0) {
        return -1;
    }
    D_800502E8[next].flags = flags | 1;
    D_800502E8[next].index = index;
    D_800502E8[next].size = g_FileTable[index].size;
    D_80045364 = next;
    D_800502E8[next].dest = dest;
    D_800502E8[next].arg2 = arg2;
    return g_FileTable[index].size;
}

/* Retry until the drive accepts double speed, whole-sector mode */
void func_80013C24(void) {
    u_char mode;

    do {
        mode = CdlModeSpeed | CdlModeSize1;
    } while (CdControl(CdlSetmode, &mode, 0) != 1);
}

/* Service the file queue once: finish the current slot (bit 0 = still reading;
   bit 1 / bit 2 = upload as image with func_8001EC78 / func_8001EEE0, bit 8 =
   free the buffer afterwards), then start the next slot. Returns the number of
   busy slots, 0 when the queue is empty or -2 when out of memory */
s32 func_80013C70(void) {
    s32 count;
    s32 i;

    if (!(D_800502E8[D_80045368].flags & 1)) {
        if (D_800502E8[D_80045368].flags & 2) {
            func_8001EC78(D_800502E8[D_80045368].dest);
            DrawSync(0);
            if (D_800502E8[D_80045368].flags & 0x100) {
                func_8001F378(D_800502E8[D_80045368].dest);
            }
            D_800502E8[D_80045368].flags = 0;
        }
        if (D_800502E8[D_80045368].flags & 4) {
            func_8001EEE0(D_800502E8[D_80045368].dest);
            DrawSync(0);
            if (D_800502E8[D_80045368].flags & 0x100) {
                func_8001F378(D_800502E8[D_80045368].dest);
            }
            D_800502E8[D_80045368].flags = 0;
        }
        count = (D_80045368 + 1) % 20;
        if (D_800502E8[count].flags == 0) {
            return 0;
        }
        D_80045368 = count;
        if (D_800502E8[count].dest == NULL) {
            if (D_800502E8[count].flags & 0x106) {
                D_800502E8[D_80045368].dest = D_800502E8[D_80045368].cur =
                    func_8001F28C(g_FileTable[D_800502E8[count].index].size);
            } else {
                D_800502E8[D_80045368].dest = D_800502E8[D_80045368].cur =
                    func_8001F1A0(g_FileTable[D_800502E8[count].index].size);
            }
            if (D_800502E8[D_80045368].dest == NULL) {
                return -2;
            }
        }
        if (D_800502E8[D_80045368].arg2 != NULL) {
            *(void **)D_800502E8[D_80045368].arg2 = D_800502E8[D_80045368].dest;
        }
        func_80013FB8(D_80045368);
    } else {
        count = VSync(-1) - D_80045350;
        if (D_80045354 != 0 && count >= 0xB5) {
            func_80013FB8(D_80045368);
        }
    }
    count = 0;
    for (i = 0; i < 20; i++) {
        if (D_800502E8[i].flags != 0) {
            count++;
        }
    }
    return count;
}

/* Start reading the file of request `slot` */
void func_80013FB8(s32 slot) {
    D_800502E8[slot].lba = CdPosToInt((CdlLOC *)&g_FileTable[D_800502E8[slot].index]);
    D_800502E8[slot].cur = D_800502E8[slot].dest;
    D_800502E8[slot].remaining = D_800502E8[slot].size;
    D_80045354 = CdPosToInt((CdlLOC *)&g_FileTable[D_800502E8[slot].index]);
    CdReadyCallback((void (*)())func_800140A0);
    CdControl(CdlReadN, (u_char *)&g_FileTable[D_800502E8[slot].index], 0);
    D_80045350 = VSync(-1);
}

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly. */
/* Near-match draft (step 63). Needs CdGetSector in psyq.h, and D_80045358/5C/60 declared
   volatile (the original re-reads them after each ++). Only difference: in
   `D_80045354 = ++D_800502E8[D_80045368].lba;` the original keeps the slot offset
   in v0 and the value in v1; GCC here swaps them. Tried +=, a temp, a slot local,
   and splitting the line. */

/* CD ready callback: copy one sector into the current FileRequest, then ask for the
   next one (or re-seek if the sector isn't the expected one); restart on a disk error */
void func_800140A0(u8 intr, u8 *result) {
    CdlLOC pos;
    u_long head[0x200];
    u32 n;
    u32 words;

    CdReadyCallback(NULL);
    D_80045358++;
    if (intr != 1) {
        if (intr == 5) {
            D_8004535C++;
            func_80013FB8(D_80045368);
        }
        return;
    }
    {
        CdGetSector(head, 3);
        if (CdPosToInt((CdlLOC *)head) != D_800502E8[D_80045368].lba) {
            CdIntToPos(D_800502E8[D_80045368].lba, &pos);
            CdReadyCallback((void (*)())func_800140A0);
            CdControl(CdlReadN, (u_char *)&pos, 0);
            D_80045360++;
            return;
        }
        n = D_800502E8[D_80045368].remaining;
        n = (n > 0x800) ? 0x800 : n;
        words = (n + 3) >> 2;
        CdGetSector(D_800502E8[D_80045368].cur, words);
        D_800502E8[D_80045368].cur = (u8 *)D_800502E8[D_80045368].cur + words * 4;
        D_800502E8[D_80045368].remaining -= n;
        if (D_800502E8[D_80045368].remaining > 0) {
            CdReadyCallback((void (*)())func_800140A0);
            D_80045354 = ++D_800502E8[D_80045368].lba;
            D_80045350 = VSync(-1);
        } else {
            D_800502E8[D_80045368].flags &= 0xFFFE;
            CdControl(CdlPause, 0, 0);
            D_80045354 = 0;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_800140A0);
#endif

void LoadingScreen_Show(s32 type) {
    func_80013C24();
    VSync(3);
    switch (type) {
        case 3:
            func_80015508();
            break;
        case 7:
            func_800143E0(0, D_80058090);
            break;
        case 6:
        default:
            func_80014388();
            break;
    }
}

/* Default loading screen: wait frames until func_80013C70 runs out */
void func_80014388(void) {
    s32 remaining;

    for (;;) {
        remaining = func_80013C70() - 1;
        func_8001B320(0, 0);
        if (remaining < 0) {
            break;
        }
        rand();
        VSync(0);
    }
}

/* Font cell (func_8001514C): first glyph, glyph size, palette and page */
typedef struct {
    u8 u, v;
    s16 w;
    s16 h;
    u16 clut;
    u16 tpage;
} FontCell;
extern void *func_8001514C(u_long *ot, void *p, FontCell *font, s32 step, s32 len, s32 x, s32 y,
                          u8 *text, s32 count, s32 time);
extern DR_TPAGE *func_800130F0(u_long *ot, SPRT *p, RECT *strip, s16 clut, s32 x, s32 y, s32 value,
                               s32 width, u8 *rgb);

/* Tables for the round intro screen (func_800143E0) */
typedef struct { FontCell c[3]; } FontCell3;
typedef struct { u8 b[0x1E]; } Glyphs15;
typedef struct { u8 b[0xA]; } Glyphs5;
typedef struct { u8 b[4]; } Glyphs2;
typedef struct { TexCell c[4]; } TexCell4;
typedef struct { TexCell c[2]; } TexCell2;
typedef struct { s32 x, y; } Pos;
typedef struct { Pos p[4]; } Pos4;
extern FontCell3 D_800100E8; /* fonts: title, "ROUND", round number */
extern Glyphs15 D_80010108;  /* "TOUR COMPETITION" as (glyph, x) pairs */
extern Glyphs5 D_80010128;   /* "ROUND" */
extern Glyphs2 D_80010134;   /* round number (filled in) */
extern TexCell4 D_80010138;  /* stage name: 2 cells per event type */
extern TexCell4 D_80010160;  /* the event's labels */
extern Pos4 D_80010188;      /* ... and where they go */
extern RECT D_800101A8;      /* digit strip */
extern TexCell D_800101B0;   /* blinking cell (top right) */
extern TexCell D_800101BC;   /* "Pts" */
extern TexCell2 D_800101C8;  /* letters (u picks the letter) */
extern RECT D_800101DC;      /* font for "___" */
extern TexCell D_800101E4;   /* panels faded in at the end */
extern TexCell D_800101F0;
extern char D_800101FC[];    /* "___" */
extern void func_8001507C(DRAWENV *draw, DISPENV *disp);
extern u16 D_80047DC0;       /* frame counter for blinking */

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly.
   Near match in size (805 vs 807 instructions); the original keeps mode, sel,
   t, prev and two pointers in stack slots (sp+0x2250..0x2278) and info in fp. */
/* Round intro screen of a competition: "TOUR COMPETITION ROUND n" zooms in,
   then the stage name, the event's labels, the points (info[2], info[3]) and
   letters (info[4], info[5]), and from frame 181 two panels fade in. mode 0:
   runs while func_80013C70 says loading goes on, then until Start/Cross;
   mode 1: until Start/Cross after frame 180. info[0] = round - 1, info[1] =
   event type */
void func_800143E0(s32 mode, s32 *info) {
    DRAWENV draw[2];
    DISPENV disp[2];
    u_long ot[2][2];
    u8 prims[2][0x1000];
    u8 rgb[4];
    u8 rgb2[4];
    FontCell3 fonts;
    Glyphs15 title;
    Glyphs5 round;
    Glyphs2 num;
    TexCell4 names;
    TexCell4 labels;
    Pos4 pos;
    RECT strip;
    TexCell blink;
    TexCell pts;
    TexCell2 letters;
    RECT font2;
    TexCell panelA;
    TexCell panelB;
    s32 sel;
    s32 t;
    u32 prev;
    u32 pad;
    u32 trig;
    s32 buf;
    u_long *o;
    void *p;
    s32 n;
    s32 i;
    s32 a;
    u8 shade;

    sel = -1;
    t = 0;
    prev = -1;
    fonts = D_800100E8;
    title = D_80010108;
    round = D_80010128;
    num = D_80010134;
    names = D_80010138;
    labels = D_80010160;
    pos = D_80010188;
    strip = D_800101A8;
    blink = D_800101B0;
    pts = D_800101BC;
    letters = D_800101C8;
    font2 = D_800101DC;
    panelA = D_800101E4;
    panelB = D_800101F0;
    func_8001507C(draw, disp);
    buf = D_8004534C;
    draw[0].dtd = 1;
    draw[1].dtd = 1;
    for (;;) {
        pad = func_8001B320(0, 0);
        trig = pad ^ (prev & pad);
        prev = pad;
        if (mode == 0 && (sel = func_80013C70() - 1) < 0 && (trig & 0x840)) {
            break;
        }
        if (mode == 1 && t > 0xB4 && (trig & 0x840)) {
            break;
        }
        o = ot[buf];
        ClearOTag(o, 2);
        p = func_8001514C(o, prims[buf], &fonts.c[0], 5, 0x14, 0x20, 0x18, title.b, 15, t);
        p = func_8001514C(o, p, &fonts.c[1], 0, 0x19, 0x6E, 0x30, round.b, 5, t - 0x82);
        if (info[0] < 9) {
            num.b[0] = info[0] + 1;
            n = 1;
        } else {
            num.b[0] = (info[0] + 1) / 10;
            n = 2;
            num.b[2] = (info[0] + 1) % 10;
        }
        p = func_8001514C(o, p, &fonts.c[2], 0, 0x19, 0xBC, 0x30, num.b, n, t - 0x96);
        p = func_80012B6C(o, func_80012950(o, p, 0x10, 0x40, (SpriteRect *)&names.c[info[1] * 2], 0x80),
                          names.c[info[1] * 2].tpage);
        p = func_80012B6C(o, func_80012950(o, p, 0x10, 0x50, (SpriteRect *)&names.c[info[1] * 2 + 1], 0x80),
                          names.c[info[1] * 2 + 1].tpage);
        if (info[1] != 0) {
            n = 4;
        } else if (info[0] != 0) {
            n = 2;
        } else {
            n = 1;
        }
        for (i = 0; i < n; i++) {
            p = func_80012B6C(o, func_80012950(o, p, pos.p[i].x, pos.p[i].y, (SpriteRect *)&labels.c[i], 0x80),
                              labels.c[i].tpage);
        }
        if (((mode == 0 && sel < 0) || mode == 1) && t > 0xB4) {
            a = (D_80047DC0 & 0x1F) - 0x10;
            if (a < 0) {
                a = -a;
            }
            p = func_80012B6C(o, func_80012950(o, p, 0xE0, 0x40, (SpriteRect *)&blink, (a * 0x84 / 16 + 0x40) & 0xFF),
                              blink.tpage);
        }
        rgb[1] = 0x80;
        rgb[2] = 0x30;
        rgb[0] = 0x80;
        rgb2[3] = 0x20;
        shade = (0x10 - (D_80047DC0 & 0xF)) * 6 + 0x40;
        rgb2[2] = rgb2[1] = rgb2[0] = shade;
        p = func_80012B6C(o, func_800129E8(o, (SPRT *)func_800130F0(o, p, &strip, 0x733E, 0x81, 0xB2, info[2], 2, rgb2),
                                           0x92, 0xB3, (SpriteRect *)&pts, rgb, 0),
                          pts.tpage);
        if (n >= 2) {
            p = func_80012B6C(o, func_800129E8(o, (SPRT *)func_800130F0(o, p, &strip, 0x733E, 0x81, 0xC2, info[3], 2, rgb2),
                                               0x92, 0xC3, (SpriteRect *)&pts, rgb, 0),
                              pts.tpage);
        }
        if (n >= 3) {
            letters.c[0].u = info[4] * 16 - 0x80;
            p = func_80012B6C(o, func_80012950(o, p, 0x108, 0xB0, (SpriteRect *)&letters.c[0], shade),
                              letters.c[0].tpage);
            if (info[5] >= 0) {
                letters.c[0].u = info[5] * 16 - 0x80;
                p = func_80012B6C(o, func_80012950(o, p, 0x108, 0xC0, (SpriteRect *)&letters.c[0], shade),
                                  letters.c[0].tpage);
                p = func_80012B6C(o, func_80012950(o, p, 0x11C, 0xC0, (SpriteRect *)&letters.c[1], shade),
                                  letters.c[1].tpage);
            } else {
                p = func_80012C30(o, p, &font2, 0x733E, 0x104, 0xC3, D_800101FC, rgb2, 0);
            }
        }
        if (t > 0xB4) {
            a = t - 0xB4;
            if (a > 0x80) {
                a = 0x80;
            }
            p = func_80012B6C(o, func_80012950(o, p, 0x20, 0x38, (SpriteRect *)&panelA, a & 0xFF), panelA.tpage);
            func_80012B6C(o, func_80012950(o, p, 0xB8, 0x58, (SpriteRect *)&panelB, a & 0xFF), panelB.tpage);
        }
        rand();
        DrawSync(0);
        VSync(0);
        PutDispEnv(&disp[buf]);
        PutDrawEnv(&draw[buf]);
        DrawOTag(ot[buf]);
        t++;
        D_80047DC0++;
        buf = (buf + 1) % 2;
    }
    DrawSync(0);
    D_8004534C = buf;
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_800143E0);
#endif

/* Set up double-buffered 320x240 display: buffers at y = 0 and y = 256 in VRAM */
void func_8001507C(DRAWENV *draw, DISPENV *disp) {
    SetDefDrawEnv(&draw[0], 0, 256, 320, 240);
    SetDefDrawEnv(&draw[1], 0, 0, 320, 240);
    draw[0].r0 = draw[0].g0 = draw[0].b0 = 0;
    draw[1].r0 = draw[1].g0 = draw[1].b0 = 0;
    draw[0].isbg = 1;
    draw[1].isbg = 1;
    SetDefDispEnv(&disp[0], 0, 0, 320, 240);
    SetDefDispEnv(&disp[1], 0, 256, 320, 240);
    disp[0].screen.h = 240;
    disp[1].screen.h = 240;
    disp[0].screen.y = 0;
    disp[1].screen.y = 0;
}

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly. */
/* func_8001514C - animated text (glyphs zoom in one by one). NEAR MATCH
 * (233 vs 239 instructions). Found so far:
 *  - the glyph byte is unsigned (srl for >> 4);
 *  - the outer loop must be a goto loop: with a `for`, GCC hoists the addPrim
 *    masks out of both loops, while the original only hoists them out of the inner loop.
 * Left: register allocation. The original spills `step` to a local stack slot (sp+0x28)
 * and keeps `count` in fp, with frame 0x68; the draft has frame 0x58. The original
 * also walks the quad with a second pointer (a3 = p - 0x28, then += 0x28 at the top)
 * and uses `p` for the OT link. Needs SpriteRect, func_80012950 and func_80012B6C
 * from src/game.c. */

/* Animated text: `text` is `count` (glyph, x offset) byte pairs. Glyph i appears
   at time i * `step`; for `len` ticks it zooms in as 6 translucent quads, then it
   is drawn as a normal sprite */
void *func_8001514C(u_long *ot, void *p, FontCell *font, s32 step, s32 len, s32 x, s32 y, u8 *text, s32 count, s32 time) {
    FontCell cell;
    s32 i;
    s32 t;
    s32 d;
    s32 n;
    s32 j;
    u32 c;
    s32 off;
    s32 xx;
    s32 dw;
    s32 dh;
    s16 x0;
    s16 y0;
    u8 shade;
    POLY_FT4 *poly;

    t = 0;
    cell = *font;
    n = 6;
    i = 0;
    if (count <= 0) {
        return p;
    }
loop:
    d = time - t;
    if (d < 0) {
        return p;
    }
    {
        c = *text++;
        off = *text++;
        cell.u = font->u + (c & 0xF) * font->w;
        cell.v = font->v + (c >> 4) * font->h;
        d = len - d;
        xx = x + off;
        if (d < 0) {
            p = func_80012B6C(ot, (DR_TPAGE *)func_80012950(ot, p, xx, y, (SpriteRect *)&cell, 0x80), font->tpage);
        } else {
            for (j = 0; j < n; j++) {
                poly = p;
                setPolyFT4(poly);
                dw = font->w * j * d / len;
                poly->x0 = poly->x2 = x0 = xx - (dw + 1) / 2;
                poly->x1 = poly->x3 = x0 + font->w + dw;
                poly->u0 = poly->u2 = cell.u;
                poly->u1 = poly->u3 = cell.u + font->w - 1;
                dh = font->h * j * d / len;
                poly->y0 = poly->y1 = y0 = y - (dh + 1) / 2;
                poly->y2 = poly->y3 = y0 + font->h + dh;
                poly->v0 = poly->v1 = cell.v;
                poly->v2 = poly->v3 = cell.v + font->h - 1;
                shade = 0x80 / n + (n >> 1);
                poly->tpage = font->tpage;
                poly->r0 = poly->g0 = poly->b0 = shade;
                poly->clut = font->clut;
                setSemiTrans(poly, 1);
                addPrim(ot + 1, poly);
                p = poly + 1;
            }
        }
    }
    i++;
    t += step;
    if (i < count) {
        goto loop;
    }
    return p;
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_8001514C);
#endif

/* Boot: show a random loading screen while loading finishes, then copy it to
   the second display buffer */
void func_80015508(void) {
    DRAWENV draw;
    DISPENV disp;
    RECT rect;
    DR_TPAGE tp[2];
    SPRT sprt[2];
    s32 remaining;
    void *image;

    image = func_8001579C();
    func_8001EFE4(image, 0, 0x1FF, 0, 0x100);
    DrawSync(0);
    func_8001F378(image);
    SetDefDrawEnv(&draw, 0, 0, 320, 240);
    draw.dtd = 0;
    draw.r0 = draw.g0 = draw.b0 = 0;
    draw.isbg = 1;
    draw.r0 = draw.g0 = draw.b0 = 0;
    SetDefDispEnv(&disp, 0, 0, 320, 240);
    disp.screen.h = 239;
    disp.screen.y = 0;
    VSync(0);
    PutDrawEnv(&draw);
    PutDispEnv(&disp);

    /* left 256 pixels: 8-bit texture page at (0, 256) */
    setlen(&tp[0], 1);
    tp[0].code[0] = (GetGraphType() == 1 || GetGraphType() == 2) ? 0xE1001090 : 0xE1000490;
    DrawPrim(&tp[0]);
    setSprt(&sprt[0]);
    sprt[0].w = 256;
    sprt[0].h = 240;
    sprt[0].clut = 0x7FC0;
    sprt[0].x0 = 0;
    sprt[0].y0 = 0;
    sprt[0].v0 = 0;
    sprt[0].u0 = 0;
    sprt[0].r0 = sprt[0].g0 = sprt[0].b0 = 0x80;
    DrawPrim(&sprt[0]);

    /* right 64 pixels: next texture page */
    setlen(&tp[1], 1);
    tp[1].code[0] = (GetGraphType() == 1 || GetGraphType() == 2) ? 0xE1001092 : 0xE1000492;
    DrawPrim(&tp[1]);
    setSprt(&sprt[1]);
    sprt[1].x0 = 256;
    sprt[1].w = 64;
    sprt[1].h = 240;
    sprt[1].clut = 0x7FC0;
    sprt[1].y0 = 0;
    sprt[1].v0 = 0;
    sprt[1].u0 = 0;
    sprt[1].r0 = sprt[1].g0 = sprt[1].b0 = 0x80;
    DrawPrim(&sprt[1]);
    DrawSync(0);
    SetDispMask(1);

    for (;;) {
        remaining = func_80013C70() - 1;
        func_8001B320(0, 0);
        if (remaining < 0) {
            break;
        }
        rand();
        DrawSync(0);
        VSync(0);
    }
    D_8004534C = 1;
    rect.x = 0;
    rect.y = 0;
    rect.w = 320;
    rect.h = 240;
    MoveImage(&rect, 0, 256);
    DrawSync(0);
}

/* Show one of 11 random loading screens from LOAD.DAT (0x26 sectors each) */
void *func_8001579C(void) {
    s32 screen = rand() % 11;

    return func_8001EA54(D_80010200, 0, screen * 0x26, 0x26);
}

#ifdef NON_MATCHING
/* Sound data on the disc: a file, where each sound is in it (the last entry = its size), how many */
typedef struct {
    s32 file;
    s32 *offsets;
    s32 count;
    s32 pitch;
} SoundFile;

/* Sound data in the sound memory: [0] = effects, [1] = voices */
typedef struct {
    s16 id;
    s32 addr;
    s32 size;
    s32 *offsets;
    s32 count;
} SoundBank;

/* Sound data being read: first files[1], then files[0] */
typedef struct {
    s16 left;   /* the one being read */
    u8 tune;    /* sound to play at the end, 255 = none */
    u8 started; /* a sector has arrived */
    CdlLOC pos[2];
    s32 size[2];
    s32 lba; /* the last sector read */
    s32 sectors;
    u8 buf[2048];
} SoundLoad;

extern SoundFile D_800478D4[];
extern SoundBank D_80058F80[2];
extern SpuCommonAttr D_80058068;
extern s32 D_800478CC; /* effect voice used last, 0-7 */
extern void func_80015EC8(s32 effects, s32 voices, s32 cd);
extern void func_80016278(void);
extern void func_80016354(u8 intr, u8 *result);
extern s32 func_80016A24(s32 voice, s32 id);
extern void func_8003F074(void);              /* SpuInit */
extern u32 func_8003F6B8(void *data, u32 size); /* SpuWrite */
#define SOUND_LOAD ((SoundLoad *)D_80047CF4)

static s16 _volume(s32 v) {
    return v <= 0 ? 0 : v >= 0x4000 ? 0x3FFF : v;
}

static void _set_bank(SoundBank *bank, s32 id, s32 addr) {
    bank->id = id;
    bank->addr = addr;
    bank->size = D_800478D4[id].offsets[D_800478D4[id].count];
    bank->offsets = D_800478D4[id].offsets;
    bank->count = D_800478D4[id].count;
}

/* Key on at once */
static void _play(u_long voice, s32 pitch, s32 volume, SoundBank *bank, s32 id) {
    SpuVoiceAttr attr;

    attr.voice = voice;
    attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR | SPU_VOICE_PITCH | SPU_VOICE_WDSA;
    attr.pitch = pitch;
    attr.volume.left = attr.volume.right = _volume(volume);
    attr.addr = bank->addr + bank->offsets[id];
    SpuSetKeyOnWithAttr(&attr);
}

/* Set up all voices: full attack and release speed, no decay */
static void _reset_voices(u_long mask, s32 volume) {
    SpuVoiceAttr attr;

    attr.voice = 0xFFFFFF;
    attr.mask = mask;
    attr.volume.left = attr.volume.right = volume;
    attr.volmode.left = attr.volmode.right = 0;
    attr.pitch = 0x1000;
    attr.a_mode = 1;
    attr.s_mode = 1;
    attr.r_mode = 3;
    attr.ar = attr.dr = attr.sr = attr.rr = 0;
    attr.sl = 15;
    SpuSetVoiceAttr(&attr);
}

/* Start the sound system */
void func_80015814(void) {
    SpuQuit();
    func_8003F074();
    SpuSetMute(0);
    SpuSetTransferMode(0);
    D_80058068.mask = 0x23CF;
    D_80058068.mvol.left = 0x3FFF;
    D_80058068.mvol.right = 0x3FFF;
    D_80058068.mvolmode.left = 0;
    D_80058068.mvolmode.right = 0;
    D_80058068.cd.volume.left = 0x7FFF;
    D_80058068.cd.volume.right = 0x7FFF;
    D_80058068.cd.reverb = 0;
    D_80058068.cd.mix = 1;
    D_80058068.ext.mix = 0;
    SpuSetCommonAttr(&D_80058068);
    _reset_voices(0xFF1F, 0x2FFF);
    SpuSetNoiseVoice(0, 0xFFFFFF);
    func_80015EC8(192, 192, 192);
    D_8005AB2C = 0;
    D_80050568 = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_80015814);
#endif

#ifdef NON_MATCHING
/* Copy sound data that is already in memory (effects and voices; id -1 = none) */
void func_80015948(void *effects, s32 effects_id, void *voices, s32 voices_id) {
    s32 addr = 0x1010;

    SpuSetKey(SpuOff, 0xFFFFFF);
    SpuQuit();
    SpuStart();
    _reset_voices(0xFF1C, 0);
    if (effects_id >= 0) {
        _set_bank(&D_80058F80[0], effects_id, addr);
        SpuSetTransferStartAddr(addr);
        func_8003F6B8(effects, D_80058F80[0].size);
        VSync(0);
        SpuIsTransferCompleted(1);
        addr += (D_80058F80[0].size + 15) & ~15;
    }
    if (voices_id >= 0) {
        _set_bank(&D_80058F80[1], voices_id, addr);
        D_80057FC0 = D_800478D4[voices_id].pitch;
        SpuSetTransferStartAddr(addr);
        func_8003F6B8(voices, D_80058F80[1].size);
        VSync(0);
        SpuIsTransferCompleted(1);
    }
    D_8005AB2C = 0;
    D_80050568 = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_80015948);
#endif

#ifdef NON_MATCHING
/* Play effect `id` on the next of 8 voices at the usual pitch; returns the voice after it */
s32 func_80015B70(s32 id, s32 vol) {
    if (D_80050568 == 0 && id < D_80058F80[0].count) {
        _play(1 << D_800478CC, 0x5CE, (s16)(((vol * D_80057FBC) >> 2) - 1), &D_80058F80[0], id);
        D_800478CC = (D_800478CC + 1) % 8;
    }
    return D_800478CC;
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_80015B70);
#endif

#ifdef NON_MATCHING
/* Play effect `id` on `voice` (pitch 0 = that of the voices' data) */
void func_80015C8C(s32 pitch, s32 voice, s32 id, s32 vol) {
    if (D_80050568 == 0 && id < D_80058F80[0].count) {
        _play(voice, pitch != 0 ? pitch : D_80057FC0,
              (s16)(((vol * (voice == 0x800000 ? D_80057FBE : D_80057FBC)) >> 2) - 1), &D_80058F80[0], id);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_80015C8C);
#endif

/* Set a voice's volume, scaled by the music or effects master volume */
void func_80015D84(s32 voice, s32 vol) {
    SpuVoiceAttr attr;
    s16 v;

    attr.voice = voice;
    attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR;
    v = ((vol * ((voice == 0x800000) ? D_80057FBE : D_80057FBC)) >> 2) - 1;
    if (v > 0) {
        if (v >= 0x4000) {
            v = 0x3FFF;
        }
        attr.volume.left = v;
    } else {
        attr.volume.left = 0;
    }
    attr.volume.right = attr.volume.left = attr.volume.left;
    SpuSetVoiceAttr(&attr);
}

/* Play sound effect `id` on `voice` at the effects volume */
void func_80015E18(s32 voice, s32 id) {
    SpuVoiceAttr attr;
    s16 v;

    if (D_80050568 == 0) {
        attr.voice = voice;
        attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR | SPU_VOICE_PITCH | SPU_VOICE_WDSA;
        attr.pitch = D_80057FC0;
        v = D_80057FBA * 32 - 1;
        if (v > 0) {
            attr.volume.left = (v >= 0x4000) ? 0x3FFF : v;
        } else {
            attr.volume.left = 0;
        }
        attr.volume.right = attr.volume.left = attr.volume.left;
        attr.addr = D_80058F98 + D_80058FA0[id];
        SpuSetKeyOnWithAttr(&attr);
    }
}

#ifdef NON_MATCHING
/* Set the volumes, 0-255 (others, like -1: leave it); `cd` also is the volume of effects on voice 23 */
void func_80015EC8(s32 effects, s32 voices, s32 cd) {
    CdlATV vol;

    if ((u16)effects < 0x100) {
        D_80057FBC = effects;
    }
    if ((u16)voices < 0x100) {
        D_80057FBA = voices;
    }
    if ((u16)cd < 0x100) {
        D_80057FBE = cd;
        D_80057FB8 = cd;
    }
    vol.val0 = vol.val2 = D_80057FB8 / 2;
    vol.val1 = vol.val3 = 0;
    CdMix(&vol);
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_80015EC8);
#endif

/* Take a lock/flag: fails (-1) if already set */
s32 func_80015F68(void) {
    if (D_800478D0 != 0) {
        return -1;
    }
    D_800478D0 = 1;
    return 0;
}

/* Release the flag: fails (-1) if it wasn't set */
s32 func_80015F98(void) {
    if (D_800478D0 == 0) {
        return -1;
    }
    D_800478D0 = 0;
    return 0;
}

void func_80015FC8(void) {
    u_char mode;

    SpuSetKey(SpuOff, 0xFFFFFF);
    mode = CdlModeSpeed | CdlModeSize1;
    CdControl(CdlSetmode, &mode, 0);
    D_80050568 = 0;
}

#ifdef NON_MATCHING
/* Start reading sound data from the disc (voices -1 = none); D_80050568 is 0 when it is done.
   Then the effect `tune` plays (-1 = none). */
void func_80016010(s32 effects, s32 voices, s32 tune) {
    SoundLoad *load = func_8001F1A0(sizeof(SoundLoad));
    FileEntry *place;

    D_80047CF4 = (s32)load;
    _set_bank(&D_80058F80[0], effects, 0x1010);
    place = &g_FileTable[D_800478D4[effects].file];
    load->pos[0] = *(CdlLOC *)&place->pos;
    load->size[0] = place->size;
    if (voices >= 0) {
        _set_bank(&D_80058F80[1], voices, ((D_80058F80[0].size + 2048) & ~2047) + 0x1010);
        D_80057FC0 = D_800478D4[voices].pitch;
        place = &g_FileTable[D_800478D4[voices].file];
        load->pos[1] = *(CdlLOC *)&place->pos;
        load->size[1] = place->size;
        load->left = 1;
    } else {
        load->left = 0;
    }
    load->tune = tune;
    func_80016278();
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_80016010);
#endif

s16 func_80016220(void) {
    if (D_80050568 == 0 && D_80047CF4 != 0) {
        func_8001F378((void *)D_80047CF4);
        D_80047CF4 = 0;
    }
    return D_80050568;
}

#ifdef NON_MATCHING
/* Start reading the next sound file */
void func_80016278(void) {
    SoundLoad *load = SOUND_LOAD;

    load->lba = CdPosToInt(&load->pos[load->left]) - 1;
    load->started = 0;
    load->sectors = (u32)(load->size[load->left] + 2047) >> 11;
    D_80050568 = 2;
    SpuSetTransferStartAddr(D_80058F80[load->left].addr);
    CdReadyCallback(func_80016354);
    CdControl(CdlReadN, (u_char *)&load->pos[load->left], 0);
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_80016278);
#endif

#ifdef NON_MATCHING
/* A sector of sound data has arrived */
void func_80016354(u8 intr, u8 *result) {
    SoundLoad *load = SOUND_LOAD;
    CdlLOC pos;

    CdReadyCallback(0);
    if (intr == 1) { /* data ready */
        CdGetSector(load->buf, 3); /* its place, then 8 bytes about it */
        pos = *(CdlLOC *)load->buf;
        if ((load->started && SpuIsTransferCompleted(0) == 0) || CdPosToInt(&pos) != load->lba + 1) {
            CdIntToPos(load->lba + 1, &pos); /* too early or the wrong one: read it again */
            CdReadyCallback(func_80016354);
            CdControl(CdlReadN, (u_char *)&pos, 0);
        } else {
            CdGetSector(load->buf, 512);
            SpuWritePartly(load->buf, 2048);
            if (--load->sectors != 0) {
                load->lba++;
                CdReadyCallback(func_80016354);
            } else if (--load->left >= 0) {
                CdControl(CdlPause, 0, 0);
                func_80016278();
            } else {
                CdControl(CdlPause, 0, 0);
                D_80050568 = 0;
                if (load->tune < D_80058F80[0].count) {
                    _play(0x800000, 0x1000, D_80057FBE * 32 - 1, &D_80058F80[0], load->tune);
                }
            }
        }
    } else if (intr == 5) { /* disc error: the file again */
        func_80016278();
    }
    load->started = 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_80016354);
#endif

void func_800166A4(void) {
    s32 i;
    u8 *p;
    u8 value;

    value = 0xFF;
    D_80058B10 = 0;
    D_8005A7B8 = 0;
    for (i = 63, p = &D_80058CC8[63]; i >= 0; i--) {
        *p-- = value;
    }
}

/* Push a byte into the 64-slot ring buffer (0xFF = empty slot) */
s32 func_800166DC(u8 value) {
    u8 *slot;

    slot = &D_80058CC8[D_8005A7B8];
    if (*slot != 0xFF) {
        return -1;
    }
    *slot = value;
    D_8005A7B8 = (D_8005A7B8 + 1) % 64;
    return 0;
}

#ifdef NON_MATCHING
/* Say the next waiting phrase once the one before is over */
void func_80016748(void) {
    if (D_80058CC8[D_80058B10] != 0xFF && SpuGetKeyStatus(0x20000) != 1) {
        func_80016A24(0x20000, D_80058CC8[D_80058B10]);
        D_80058CC8[D_80058B10] = 0xFF;
        D_80058B10 = (D_80058B10 + 1) % 64;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_80016748);
#endif

void func_80016804(void) {
    s32 i;

    D_8005A7AC = 0;
    D_80058B0C = 0;
    for (i = 0; i < 16; i++) {
        D_80058C48[i].unk0 = 0xFF;
        D_80058C48[i].unk4 = 0xFF;
        D_80058C48[i].unk5 = 0;
    }
    D_8005AB2C = 0;
}

#ifdef NON_MATCHING
/* Sounds wait in 16 slots until func_80016AEC starts them: voice (0 = the next of 8, 1 = voice 15
   with a pitch of its own, 255 = free), sound, volume, pitch. Each returns -1 if there is no place. */
#define QUEUE_PITCH(q) (*(s16 *)(q)->pad6)

/* An effect */
s32 func_80016860(s32 id, s32 vol) {
    Unk8 *q = &D_80058C48[D_8005A7AC];

    if (D_80050568 != 0 || id >= D_80058F80[0].count || q->unk0 != 0xFF) {
        return -1;
    }
    q->unk4 = id;
    q->unk0 = 0;
    q->unk5 = vol;
    D_8005A7AC = (D_8005A7AC + 1) % 16;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_80016860);
#endif

#ifdef NON_MATCHING
/* An effect with a higher pitch (256 = twice) */
s32 func_80016928(s32 id, s32 vol, s32 pitch) {
    Unk8 *q = &D_80058C48[D_8005A7AC];

    if (D_80050568 != 0 || id >= D_80058F80[0].count || q->unk0 != 0xFF) {
        return -1;
    }
    q->unk4 = id;
    q->unk0 = 1;
    q->unk5 = vol;
    QUEUE_PITCH(q) = (pitch + 256) * 0x5CE / 256;
    D_8005A7AC = (D_8005A7AC + 1) % 16;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_80016928);
#endif

#ifdef NON_MATCHING
/* A phrase on `voice` */
s32 func_80016A24(s32 voice, s32 id) {
    Unk8 *q = &D_80058C48[D_8005A7AC];

    if (D_80050568 != 0 || id >= D_80058F80[1].count || q->unk0 != 0xFF) {
        return -1;
    }
    q->unk4 = id;
    q->unk0 = voice;
    q->unk5 = 0x80;
    D_8005A7AC = (D_8005A7AC + 1) % 16;
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_80016A24);
#endif

#ifdef NON_MATCHING
/* Start the waiting sounds (once a picture) */
void func_80016AEC(void) {
    SpuVoiceAttr attr;
    SoundBank *bank;
    Unk8 *q;
    s32 i, vol;
    s32 voice = D_800478CC;
    u_long on = 0;

    /* their voices stop first */
    for (i = D_80058B0C; i != D_8005A7AC; i = (i + 1) % 16) {
        q = &D_80058C48[i];
        if (q->unk0 == 0) {
            voice = (voice + 1) % 8;
            D_8005AB2C |= 1 << voice;
        } else if (q->unk0 == 1) {
            D_8005AB2C |= 0x8000;
        } else if (q->unk0 != 0xFF) {
            D_8005AB2C |= q->unk0;
        }
    }
    SpuSetKey(SpuOff, D_8005AB2C);

    for (; D_80058B0C != D_8005A7AC; D_80058B0C = (D_80058B0C + 1) % 16) {
        q = &D_80058C48[D_80058B0C];
        if (q->unk0 == 0xFF) {
            continue;
        }
        attr.mask = SPU_VOICE_VOLL | SPU_VOICE_VOLR | SPU_VOICE_PITCH | SPU_VOICE_WDSA;
        bank = &D_80058F80[0];
        vol = ((q->unk5 * D_80057FBC) >> 2) - 1;
        if (q->unk0 == 0) {
            D_800478CC = (D_800478CC + 1) % 8;
            attr.voice = 1 << D_800478CC;
            attr.pitch = 0x5CE;
        } else if (q->unk0 == 1) {
            attr.voice = 0x8000;
            attr.pitch = QUEUE_PITCH(q);
        } else {
            attr.voice = q->unk0;
            attr.pitch = D_80057FC0;
            bank = &D_80058F80[1];
            vol = D_80057FBA * 32 - 1;
        }
        attr.volume.left = attr.volume.right = _volume(vol);
        attr.addr = bank->addr + bank->offsets[q->unk4];
        SpuSetVoiceAttr(&attr);
        on |= attr.voice;
        q->unk0 = 0xFF;
    }
    SpuSetKey(1, on);
    D_8005AB2C = 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_80016AEC);
#endif

#ifdef NON_MATCHING
extern char D_80010214[];      /* "\\CDDA\\BGM?.DA;1" */
extern CdlLOC D_800505D8[26];  /* where each tune ends */
extern s32 D_80050640[10];     /* tunes in a random order */
extern u8 D_80050668[8];       /* the drive's last report */
extern CdlLOC D_80050670;      /* place on the disc */
extern CdlLOC D_80050674;      /* place in the tune */
extern CdlLOC D_80050678;      /* end of the tune; .track = its number */
extern s32 D_8005067C;         /* the same as a sector number */
extern s32 D_80050684;         /* place in the random order, or times played */
extern s16 D_80047CF8[10];     /* tunes for the random order */
extern s32 D_80047D0C;         /* not 0: tunes end a second early */
extern s32 D_80058048;         /* number of the last tune */
extern void func_80017470(u8 intr, u8 *result);
/* D_80050680: 0 = no music, 1 = play once, 2 = again and again, 3 = fading out, 5 = random tunes, 6 = paused */

/* Find the tunes on the disc: 2 = BGMA, 3 = BGMB... (their track numbers) */
void func_80016EE4(void) {
    CdlFILE file;
    s32 n;

    *(s32 *)&D_80050670 = 0;
    *(s32 *)&D_80050674 = 0;
    for (n = 1; n < 26; n++) {
        D_80050570[n].track = 0xFF;
    }
    D_80058048 = 1;
    D_80047D0C = 0;
    for (n = 2; n < 26; n++) {
        D_80010214[9] = 'A' + n - 2;
        if (CdSearchFile(&file, D_80010214) == 0) {
            break;
        }
        D_80058048++;
        D_80050570[n] = file.pos;
        D_80050570[n].track = n;
        CdIntToPos(CdPosToInt(&file.pos) + ((u32)(file.size + 2047) >> 11), &D_800505D8[n]);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_80016EE4);
#endif

void func_80017044(s32 index) {
    CdControlF(CdlSeekP, (u_char *)&D_80050570[index]);
}

#ifdef NON_MATCHING
static void _set_tune(s32 tune) {
    D_80050678 = D_800505D8[tune];
    D_80050678.track = tune;
    D_8005067C = CdPosToInt(&D_80050678);
    if (D_80047D0C != 0) {
        D_8005067C -= 75;
    }
}

/* Play a tune (how: 1 = once, 2 = again and again); 0 = random tunes */
void func_80017074(s32 tune, s32 how) {
    u_char mode;
    s32 i, a, b, t;

    if (D_80058048 < tune) {
        return;
    }
    CdReadyCallback(func_80017470);
    mode = CdlModeRept;
    CdControl(CdlSetmode, &mode, 0);
    D_80050684 = 0;
    if (tune == 0) {
        how = 5;
        for (i = 0; i < 10; i++) {
            D_80050640[i] = D_80047CF8[i];
        }
        for (i = 0; i < 100; i++) {
            a = rand() % 10;
            b = rand() % 10;
            t = D_80050640[a];
            D_80050640[a] = D_80050640[b];
            D_80050640[b] = t;
        }
        tune = D_80050640[0];
    }
    _set_tune(tune);
    D_80050680 = how;
    D_80050690 = D_80050570[tune];
    D_80050694 = how;
    CdControlF(CdlPlay, (u_char *)&D_80050570[tune]);
    func_80015EC8(-1, -1, -1);
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_80017074);
#endif

void func_8001728C(void) {
    CdControlF(CdlPause, 0);
    D_80050680 = 0;
}

#ifdef NON_MATCHING
/* Pause the music; func_800173C0 goes on from there */
void func_800172B8(void) {
    u_char result[8];

    if (CdControl(CdlNop, 0, result) == 1 && (result[0] & CdlStatPlay)) {
        if (CdControl(CdlGetlocP, 0, result) == 1) {
            D_80050690.minute = result[5];
            D_80050690.second = result[6];
            D_80050690.sector = result[7];
            D_80050690.track = result[0];
        } else {
            D_80050690 = D_80050570[D_80050678.track];
        }
        CdControlF(CdlPause, 0);
    }
    if (D_80050680 != 6) {
        D_80050694 = D_80050680;
        D_80050680 = 6;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_800172B8);
#endif

/* When the CD stops playing, resume at D_80050690 */
void func_800173C0(void) {
    u_char status;

    if (D_80050680 == 6) {
        CdControl(CdlNop, 0, &status);
        if (!(status & CdlStatPlay)) {
            D_80050680 = D_80050694;
            CdControlF(CdlPlay, (u_char *)&D_80050690);
        }
    }
}

void func_8001742C(s32 arg0) {
    if (D_80050680 == 1 || D_80050680 == 2) {
        D_80050688 = arg0;
        D_80050680 = 3;
        D_8005068C = D_80057FB8;
    }
}

#ifdef NON_MATCHING
/* The drive reports its place while music plays: fade, and what comes after the end */
void func_80017470(u8 intr, u8 *result) {
    CdlATV vol;
    s32 i;

    if (D_80050680 == 0) {
        CdControlF(CdlPause, 0);
        return;
    }
    if (D_80050680 == 6) {
        func_800172B8();
        return;
    }
    if (D_80050680 == 3) {
        vol.val0 = vol.val2 = D_8005068C / 2;
        vol.val1 = vol.val3 = 0;
        CdMix(&vol);
        D_8005068C -= D_8005068C < 33 ? D_80050688 / 2 : D_80050688;
        if (D_8005068C <= 0) {
            CdControlF(CdlPause, 0);
            D_80050680 = 0;
        }
    }
    for (i = 0; i < 8; i++) {
        D_80050668[i] = result[i];
    }
    if (result[4] & 0x80) {
        D_80050674.minute = result[3];
        D_80050674.second = result[4];
        D_80050674.sector = result[5];
        D_80050674.track = result[1];
        return;
    }
    D_80050670.minute = result[3];
    D_80050670.second = result[4];
    D_80050670.sector = result[5];
    D_80050670.track = result[1];
    if (D_8005067C >= CdPosToInt(&D_80050670)) {
        return;
    }
    switch (D_80050680) {
    case 1:
    case 3:
        CdControlF(CdlPause, 0);
        D_80050680 = 0;
        break;
    case 2:
        CdControlF(CdlPlay, (u_char *)&D_80050570[D_80050678.track]);
        D_80050684++;
        break;
    case 5:
        D_80050684 = (D_80050684 + 1) % 10;
        _set_tune(D_80050640[D_80050684]);
        CdControlF(CdlPlay, (u_char *)&D_80050570[D_80050678.track]);
        break;
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_80017470);
#endif

void func_8001787C(void) {
    InitCARD(1);
    StartCARD();
    _bu_init();
}

void func_800178AC(void) {
    StopCARD();
}

/* Open and enable the 8 memory card events (software and hardware, 4 kinds each) */
void func_800178CC(s32 *events) {
    s32 i;

    EnterCriticalSection();
    events[0] = OpenEvent(0xF4000001, 4, 0x2000, NULL);
    events[1] = OpenEvent(0xF4000001, 0x8000, 0x2000, NULL);
    events[2] = OpenEvent(0xF4000001, 0x100, 0x2000, NULL);
    events[3] = OpenEvent(0xF4000001, 0x2000, 0x2000, NULL);
    events[4] = OpenEvent(0xF0000011, 4, 0x2000, NULL);
    events[5] = OpenEvent(0xF0000011, 0x8000, 0x2000, NULL);
    events[6] = OpenEvent(0xF0000011, 0x100, 0x2000, NULL);
    events[7] = OpenEvent(0xF0000011, 0x2000, 0x2000, NULL);
    ExitCriticalSection();
    for (i = 0; i < 8; i++) {
        EnableEvent(events[i]);
    }
}

void func_80017A00(s32 *events) {
    s32 i;

    EnterCriticalSection();
    for (i = 0; i < 8; i++) {
        CloseEvent(events[i]);
    }
    ExitCriticalSection();
}

/* Wait until one of 4 events fires; returns its index */
s32 func_80017A58(s32 *events) {
    s32 i;

    for (;;) {
        for (i = 0; i < 4; i++) {
            if (TestEvent(events[i]) != 0) {
                return i;
            }
        }
    }
}

/* Index of the first of 4 events that has fired, or -1 */
s32 func_80017AC0(s32 *events) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (TestEvent(events[i]) != 0) {
            return i;
        }
    }
    return -1;
}

void func_80017B18(s32 *events) {
    s32 i;

    for (i = 0; i < 4; i++) {
        TestEvent(events[i]);
    }
}

/* Check the memory card in slot 1. Returns 0 OK, 1 new card, -1 error, -2 timeout, -3 bad new card */
s32 func_80017B64(s32 *events) {
    CardResults results;
    s32 i;
    s32 j;
    s32 r;
    s32 retry;
    s32 *p;
    s32 *q;

    results = D_80010224;
    for (i = 0, p = events; i < 4; i++) {
        TestEvent(*p++);
    }
    retry = 0;
    do {
        _card_info(0);
        j = 0;
    wait1:
        q = events;
        while (TestEvent(*q) == 0) {
            j++;
            q++;
            if (j >= 4) {
                j = 0;
                goto wait1;
            }
        }
        r = j;
        if (r == 0) {
            break;
        }
        if (r == 3) {
            goto newcard;
        }
        retry++;
    } while (retry < 16);
    if (r != 3) {
        goto end;
    }
newcard:
    for (i = 0, p = events + 4; i < 4; i++) {
        TestEvent(*p++);
    }
    retry = 0;
    events += 4;
    do {
        _card_clear(0);
        i = 0;
    wait2:
        p = events;
        while (TestEvent(*p) == 0) {
            i++;
            p++;
            if (i >= 4) {
                i = 0;
                goto wait2;
            }
        }
        if (i == 0) {
            break;
        }
        retry++;
    } while (retry < 16);
    r = 3;
    if (i != 0) {
        r = 4;
    }
end:
    return results.v[r];
}

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly. */
/* Near-match drafts (step 61).
   func_80017DE8 (format the card) is func_800178CC + func_80017CFC + func_80017A00
   inlined, then format("bu00:"). Marking 178CC and 17A00 `inline` (GCC 2.7 still emits
   them) reproduces the extra pointer copy the original has for the inlined parameter.
   Still wrong in both: the original computes j*4 (the index into `results`) inside
   the wait loop, in the delay slot of the TestEvent call, and keeps it in a saved
   register. Here it is computed after the loop. */

s32 func_80017CFC(s32 *events) {
    CardResults4 results;
    s32 i;
    s32 j;
    s32 retry;
    s32 *p;

    results = D_80010238;
    for (i = 0, p = events; i < 4; i++) {
        TestEvent(*p++);
    }
    retry = 0;
    do {
        _card_load(0);
        j = 0;
    wait:
        p = events;
        while (TestEvent(*p) == 0) {
            j++;
            p++;
            if (j >= 4) {
                j = 0;
                goto wait;
            }
        }
        if (j == 0) {
            break;
        }
        retry++;
    } while (retry < 16);
    return results.v[j];
}

extern char D_80010248[]; /* "bu00:" */

s32 func_80017DE8(void) {
    s32 events[8];
    CardResults4 results;
    s32 i;
    s32 j;
    s32 r;
    s32 retry;
    s32 *p;

    func_800178CC(events);
    results = D_80010238;
    for (i = 0; i < 4; i++) {
        TestEvent(events[i]);
    }
    retry = 0;
    do {
        _card_load(0);
        j = 0;
    wait:
        p = events;
        while (TestEvent(*p) == 0) {
            j++;
            p++;
            if (j >= 4) {
                j = 0;
                goto wait;
            }
        }
        if (j == 0) {
            break;
        }
        retry++;
    } while (retry < 16);
    r = results.v[j];
    func_80017A00(events);
    j = -1;
    if (r == 1) {
        j = format(D_80010248) - 1;
    }
    return j;
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_80017CFC);
INCLUDE_ASM("asm/nonmatchings/game", func_80017DE8);
#endif


/* Build a memory card file header in buf: "SC", icon flag + frame count, the
   Shift-JIS title, the 16-colour CLUT, then each 128-byte icon frame. Returns
   the number of 128-byte blocks used (frames + 1) */
s32 func_80018044(u8 *buf, s32 type, s32 frames, u8 *clut, u8 *icon, u8 *title) {
    s32 n;
    s32 i, j;
    u8 *dst;
    u8 *src;

    n = frames + 1;
    for (i = 0; i < n * 128; i++) {
        buf[i] = 0;
    }
    buf[0] = 'S';
    buf[1] = 'C';
    buf[2] = frames % 4 + 0x10;
    buf[3] = type;
    src = title;
    for (i = 0; i < 0x40; i += 2) {
        if (src[0] == 0) {
            break;
        }
        (buf + i)[4] = src[0];
        (buf + i)[5] = src[1];
        src += 2;
    }
    for (i = 0; i < 0x20; i++) {
        (buf + i)[0x60] = *clut++;
    }
    for (i = 0; i < frames; i++) {
        type = 0;
        /* the original reuses the title pointer variable for the row offset */
        src = (u8 *)(i << 7);
        clut = buf + 0x80;
        for (; type < 0x80; type++) {
            *clut++ = icon[(s32)src + type];
        }
        buf += 0x80;
    }
    return n;
}

/* Open a memory card file for writing, creating it (`blocks` long) if needed */
s32 func_80018150(char *name, s32 blocks) {
    s32 fd;

    fd = open(name, 1);
    if (fd < 0) {
        fd = open(name, (blocks << 16) | 0x200);
    }
    if (fd >= 0) {
        close(fd);
        if (fd >= 0) {
            fd = open(name, 0x8002);
        }
    }
    return fd;
}

/* Checksum of a block of data (probably for memory card saves) */
u32 func_800181D4(u8 *data, u32 size) {
    u32 sum;
    u32 i;

    sum = 0x6B383658;
    for (i = 0; i < size; i++) {
        s32 c = *data++;

        sum ^= (c << (i & 31)) | (c << ((32 - i) & 31));
    }
    return sum;
}

s32 func_80018230(void) {
    D_80047D10 = 1;
    D_80047D14 = 0;
    return func_80018808();
}

void func_80018264(void) {
    D_80047D10 = 0;
    D_80047D14 = 0;
}

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly. */
/* func_8001827C - memory card check screen. NEAR MATCH (5 instructions longer).
 * The logic and call order are right. The difference: here the address of the
 * `prims` buffer (sp+0xA0) is kept in a saved register (one extra: s5, frame 0x10D8
 * instead of 0x10D0). The original recomputes it at each call. After the switch,
 * the original also uses fresh registers for ot/font/colour (s2/s1/s0), which hints
 * at an inline helper. Tried: a block with fresh local pointers for the two hint
 * lines. Needs func_80012C30 / RgbPair / string externs from src/game.c. */
/* Memory card check screen: show a "checking" message, run the check
   (func_80018808) and show the result (an error with two hint lines for 3 s,
   or the OK message for 2 s); a new button press skips the wait */
void func_8001827C(void) {
    DRAWENV draw;
    DISPENV disp;
    u8 prims[0x1000];
    RECT font;
    RgbPair col;
    u_long ot[1];
    s32 ret;
    s32 wait;
    s32 pad;
    s32 prev;
    void *p;

    font = D_80010250;
    col = D_80010258;
    if (D_80047D10 == 0 || D_80047D14 == 0) {
        return;
    }
    SetDefDrawEnv(&draw, 0, 0, 320, 240);
    draw.dtd = 0;
    draw.r0 = draw.g0 = draw.b0 = 0;
    draw.isbg = 1;
    draw.r0 = draw.g0 = draw.b0 = 0;
    SetDefDispEnv(&disp, 0, 0, 320, 240);
    PutDrawEnv(&draw);
    PutDispEnv(&disp);
    ClearOTag(ot, 1);
    func_80018604(ot, func_80012C30(ot, prims, &font, 0x733E, 0xB0, 0xC0, D_80010260, &col.c[0], 0));
    DrawOTag(ot);
    DrawSync(0);
    SetDispMask(1);
    ret = func_80018808();
    ClearOTag(ot, 1);
    if (ret < 0) {
        switch (ret) {
            case -1:
                p = func_80012C30(ot, prims, &font, 0x733E, 0x64, 0x72, D_80010270, &col.c[4], 0);
                break;
            case -2:
            case -3:
            case -7:
                p = func_80012C30(ot, prims, &font, 0x733E, 0x20, 0x72, D_80010280, &col.c[4], 0);
                break;
            default:
                p = func_80012C30(ot, prims, &font, 0x733E, 0x70, 0x72, D_800102A4, &col.c[4], 0);
                break;
        }
        p = func_80012C30(ot, p, &font, 0x733E, 0x6C, 0x8A, D_800102B4, &col.c[4], 0);
        p = func_80012C30(ot, p, &font, 0x733E, 0x68, 0xA2, D_800102C4, &col.c[4], 0);
        wait = 180;
    } else {
        p = func_80012C30(ot, prims, &font, 0x733E, 0xA0, 0xC0, D_800102D4, &col.c[0], 0);
        wait = 120;
    }
    func_80018604(ot, p);
    DrawOTag(ot);
    DrawSync(0);
    SetDispMask(1);
    pad = -1;
    while (--wait > 0) {
        prev = pad;
        pad = func_8001B320(0, 0);
        if (pad != (prev & pad)) {
            break;
        }
        VSync(0);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_8001827C);
#endif

/* Add a black full-screen (320x240) rectangle to the ordering table */
TILE *func_80018604(u_long *ot, TILE *tile) {
    setTile(tile);
    setRGB0(tile, 0, 0, 0);
    setXY0(tile, 0, 0);
    setWH(tile, 320, 240);
    addPrim(ot, tile);
    return tile + 1;
}

/* Read the main save file's header block and check it: 0/1 = valid (bit 0 of
   the check), -4 bad header, -6 read error, -1/-2/-6 card errors */
s32 func_80018678(void) {
    u8 header[0x80];
    s32 events[8];
    s32 ret;
    s32 r;
    s32 fd;

    ret = 0;
    func_800178CC(events);
    if (func_80017B64(events) >= 0) {
        r = func_80017CFC(events);
        if (r == 0) {
            fd = open(D_800102E8, 1);
            if (fd >= 0) {
                lseek(fd, 0x200, 0);
                if (read(fd, header, 0x80) == 0x80) {
                    r = func_80018768(header);
                    ret = -4;
                    if (r >= 0) {
                        ret = r & 1;
                    }
                } else {
                    ret = -6;
                }
                close(fd);
            }
        } else if (r == 1) {
            ret = -2;
        } else {
            ret = -6;
        }
    } else {
        ret = -1;
    }
    func_80017A00(events);
    return ret;
}

/* Check a "CB2ASAVE" block: -1 bad header, -2 bad checksum, else 0/1 */
s32 func_80018768(u8 *data) {
    s32 i;
    s32 ret = 0;
    u8 *magic = D_80010300;
    u8 *save = data;

    for (i = 0; i < 7; i++) {
        if (data[i] != magic[i]) {
            return -1;
        }
    }
    if (func_800181D4(save + 0xC, 0x10) != *(u32 *)(save + 8)) {
        return -2;
    }
    if (*(s32 *)(save + 0xC) != 0) {
        ret = 1;
    }
    return ret;
}

/* Write the main save (SAVE0) to the memory card */
s32 func_80018808(void) {
    u8 buf[0x2000];
    s32 events[8];
    s32 r;
    s32 fd;
    s32 result = 0;

    if (D_80047D10 == 0) {
        return 0;
    }
    D_80047D10 = 0;
    func_800178CC(events);
    r = func_80017B64(events);
    if (r == 0) {
        r = func_80017CFC(events);
        if (r == 0) {
            fd = func_80018968(D_800102E8, buf);
            if (fd >= 0) {
                *(s32 *)(buf + 0x20C) = 0x1C;
                func_80018CC0(buf + 0x21C);
                *(s32 *)(buf + 0x214) = func_800181D4(buf + 0x21C, 0x998);
                *(s32 *)(buf + 0x208) = func_800181D4(buf + 0x20C, 0x10);
                lseek(fd, 0, 0);
                write(fd, buf, 0x2000);
                if (func_80017A58(events) > 0) {
                    result = -6;
                } else {
                    D_80047D10 = 1;
                    D_80047D14 = 0;
                }
                close(fd);
            } else {
                result = -3;
            }
        } else {
            result = -6;
            if (r == 1) {
                result = -2;
            }
        }
    } else {
        result = -1;
        if (r == 1) {
            result = -7;
        }
    }
    func_80017A00(events);
    return result;
}

/* Open memory card file `name` (a `buf` of 0x2000 bytes is read from it). If
   it doesn't exist or its tag is wrong, create a fresh header in `buf`.
   Returns the file opened for writing, or < 0 */
s32 func_80018968(char *name, u8 *buf) {
    CardTitle title;
    CardClut clut;
    CardIcon icon;
    s32 fd;
    s32 create;
    u8 *hdr;
    u8 *src;
    s32 i;

    create = 0;
    src = D_80010300;
    title = D_8001030C;
    clut = D_80010350;
    icon = D_80010370;
    fd = open(name, 1);
    hdr = buf + 0x200;
    if (fd >= 0) {
        read(fd, buf, 0x2000);
        close(fd);
        for (i = 0; i < 8; i++) {
            if (hdr[i] != src[i]) {
                create = 1;
            }
        }
    } else {
        fd = open(name, 0x10200);
        if (fd >= 0) {
            close(fd);
            create = 1;
        }
    }
    if (create && fd >= 0) {
        for (i = 0x1FFF; i >= 0; i--) {
            buf[i] = 0;
        }
        func_80018044(buf, 1, 3, clut.b, icon.b, title.b);
        for (i = 0; i < 8; i++) {
            hdr[i] = src[i];
        }
        ((s32 *)hdr)[3] = 0;
        ((s32 *)hdr)[4] = 0;
        ((s32 *)hdr)[5] = 0;
        ((s32 *)hdr)[6] = 0;
    }
    if (fd >= 0) {
        fd = open(name, 0x8002);
    }
    return fd;
}

/* Main save body (0x998 bytes) packed by func_80018CC0 */
typedef struct { s16 h[13]; } SaveBlob1A;
typedef struct { s16 h[5]; } SaveBlob0A;
typedef struct { s32 w[0x30]; } SaveRecC0;
typedef struct { s32 w[0x1A]; } SaveRec68;
typedef struct { s32 w[0x1B]; } SaveRec6C;
typedef struct { s32 w[4]; } SaveRec10;
typedef struct {
    s32 size;
    SaveBlob1A opts;
    SaveBlob0A audio;
    SaveBlob1A pad;
    SaveRecC0 recC0[10];
    SaveRec68 rec68[3];
    SaveRec6C rec6C;
    SaveRec10 rec10[3];
} SaveBody;
extern SaveBlob1A D_800570F4;
extern SaveRec68 D_80057DE4[3];
extern SaveRec6C D_80057F1C;
extern SaveRec10 D_80057F88[3];

/* Pack the main save body: option blocks, audio settings, pad calibration and
   the record tables */
void func_80018CC0(u8 *data) {
    SaveBody *body = (SaveBody *)data;
    s32 i;
    u8 *base;
    SaveRecC0 *src;

    body->size = 0x998;
    base = (u8 *)&D_800570F4;
    body->opts = *(SaveBlob1A *)base;
    body->audio = *(SaveBlob0A *)&D_80057FB8;
    body->pad = *(SaveBlob1A *)D_80057FC2;
    for (i = 0, src = (SaveRecC0 *)(base + 0x570); i < 10; i++) {
        body->recC0[i] = *src++;
    }
    for (i = 0; i < 3; i++) {
        body->rec68[i] = D_80057DE4[i];
    }
    body->rec6C = D_80057F1C;
    for (i = 0; i < 3; i++) {
        body->rec10[i] = D_80057F88[i];
    }
}

/* Read the second save file from the memory card; sets D_80047D10 when it's loaded */
s32 func_80018F44(void) {
    u8 buf[0xA80];
    s32 events[8];
    s32 fd;
    s32 r;
    s32 result = 0;

    func_800178CC(events);
    if (func_80017B64(events) >= 0) {
        r = func_80017CFC(events);
        if (r == 0) {
            fd = open(D_800104F0, 1);
            if (fd >= 0) {
                lseek(fd, 0x200, 0);
                if (read(fd, buf, 0xA80) == 0xA80) {
                    r = func_80019058(buf);
                    if (r >= 0 && (r & 1)) {
                        result = func_80019154(buf, buf + 0x1C) == 0;
                    } else {
                        result = -4;
                    }
                } else {
                    result = -6;
                }
                close(fd);
            }
        } else {
            result = -6;
            if (r == 1) {
                result = -2;
            }
        }
    } else {
        result = -1;
    }
    func_80017A00(events);
    D_80047D10 = result > 0;
    return result;
}

/* Check a save block with a version byte: -1/-2 bad, 1 = OK, 0x10000 = body bad */
s32 func_80019058(u8 *data) {
    s32 i;
    s32 ret = 0;
    u8 *magic = D_80010508;
    u8 *save = data;
    u8 *body = save + *(s32 *)(save + 0xC);

    for (i = 0; i < 7; i++) {
        if (data[i] != magic[i]) {
            return -1;
        }
    }
    if (save[7] != magic[7]) {
        D_80045370 = save[7];
        if (D_80045370 <= 0) {
            D_80045370 = 1;
        }
    }
    if (func_800181D4(save + 0xC, 0x10) != *(u32 *)(save + 8)) {
        return -2;
    }
    if (*(s32 *)(save + 0xC) != 0) {
        ret = 0x10000;
        if (func_800181D4(body, 0x998) == *(u32 *)(save + 0x14)) {
            ret = 1;
        }
    }
    return ret;
}

/* Unpack the main save body (checked against the checksum at data + 0x14) back
   into the option blocks, audio settings, pad calibration and record tables */
s32 func_80019154(u8 *data, u8 *in) {
    SaveBody *body = (SaveBody *)in;
    s32 i;
    u8 *base;
    SaveRecC0 *src;

    if (body->size != 0x998) {
        return -1;
    }
    if (func_800181D4(in, 0x998) != *(u32 *)(data + 0x14)) {
        return -2;
    }
    base = (u8 *)&D_800570F4;
    *(SaveBlob1A *)base = body->opts;
    *(SaveBlob0A *)&D_80057FB8 = body->audio;
    *(SaveBlob1A *)D_80057FC2 = body->pad;
    for (i = 0, src = (SaveRecC0 *)(base + 0x570); i < 10; i++) {
        src[i] = body->recC0[i];
    }
    for (i = 0; i < 3; i++) {
        D_80057DE4[i] = body->rec68[i];
    }
    D_80057F1C = body->rec6C;
    for (i = 0; i < 3; i++) {
        D_80057F88[i] = body->rec10[i];
    }
    return 0;
}

/* Read the main save (SAVE0) from the memory card */
s32 func_80019428(void) {
    u8 buf[0xA80];
    s32 events[8];
    s32 fd;
    s32 r;
    s32 result = 0;

    func_800178CC(events);
    if (func_80017B64(events) >= 0) {
        r = func_80017CFC(events);
        if (r == 0) {
            fd = open(D_80010514, 1);
            if (fd >= 0) {
                lseek(fd, 0x200, 0);
                if (read(fd, buf, 0xA80) == 0xA80) {
                    r = func_80019530(buf);
                    if (r >= 0 && (r & 2)) {
                        result = func_800195F8(buf, buf + 0x9B4) == 0;
                    } else {
                        result = -4;
                    }
                } else {
                    result = -6;
                }
                close(fd);
            }
        } else {
            result = -6;
            if (r == 1) {
                result = -2;
            }
        }
    } else {
        result = -1;
    }
    func_80017A00(events);
    return result;
}

/* Check a "CB2ASAVE" block with an extra body: -1/-2 bad, 2 = OK, 0x20000 = body bad */
s32 func_80019530(u8 *data) {
    s32 i;
    s32 ret = 0;
    u8 *magic = D_8001052C;
    u8 *save = data;
    u8 *body = save + *(s32 *)(save + 0x10);

    for (i = 0; i < 8; i++) {
        if (data[i] != magic[i]) {
            return -1;
        }
    }
    if (func_800181D4(save + 0xC, 0x10) != *(u32 *)(save + 8)) {
        return -2;
    }
    if (*(s32 *)(save + 0x10) != 0) {
        ret = 0x20000;
        if (func_800181D4(body, 0xC4) == *(u32 *)(save + 0x18)) {
            ret = 2;
        }
    }
    return ret;
}

/* Unpack the main save body (0xC4 bytes) into the game's globals */
s32 func_800195F8(u8 *data, u8 *body) {
    s32 i;
    s32 j;
    s32 off;
    s32 *base;
    u8 *p;
    u8 *q;
    u8 *r;
    u16 *src;
    u16 *dst;

    if (*(s32 *)body != 0xC4) {
        return -1;
    }
    if (func_800181D4(body, 0xC4) != *(u32 *)(data + 0x18)) {
        return -2;
    }
    base = &D_80057118;
    *base = *(s16 *)(body + 4);
    D_800570EC = *(u16 *)(body + 0x10);
    D_800570EE = *(u16 *)(body + 0x12);
    D_800570C8.sel[0].v[0] = *(u16 *)(body + 6);
    i = 0;
    D_800570CA = *(u16 *)(body + 8);
    p = body;
    D_800570CC = *(u16 *)(p + 0xA);
    off = 0;
    D_800570CE = *(u16 *)(p + 0xC);
    r = (u8 *)base + 0xA0;
    D_800570D0 = *(u16 *)(p + 0xE);
    q = p;
    for (; i < 8; p += 0x14, r += 0xA8, off += 0xA8, i++, q += 2) {
        *(u16 *)((u8 *)D_80057124 + off) = *(u16 *)(q + 0x14);
        j = 0;
        dst = (u16 *)r;
        src = (u16 *)(p + 0x24);
        for (; j < 10; j++) {
            *dst++ = *src++;
        }
    }
    if (D_800570EC != 0) {
        D_800570F2 = 10;
    } else {
        D_800570F2 = 9;
    }
    return 0;
}

/* Save `size` bytes of `data` (slot 0-1) to the memory card */
s32 func_80019748(u32 slot, u8 *data, s32 size) {
    s32 events[8];
    CardName name;
    u8 *buf;
    s32 fd;
    s32 r;
    s32 result;

    result = 0;
    name = D_80010538;
    if (slot >= 2) {
        return -6;
    }
    name.s[22] = slot + '1';
    buf = func_8001F1A0(0x4000);
    func_800178CC(events);
    if (func_80017B64(events) >= 0) {
        r = func_80017CFC(events);
        if (r == 0) {
            fd = func_80019920(name.s, buf, slot, *(s16 *)(data + 0xA));
            if (fd >= 0) {
                *(s32 *)(buf + 0x10C) = 0x18;
                *(s32 *)(buf + 0x110) = size;
                func_8001A3DC(buf + 0x118, data, size);
                *(s32 *)(buf + 0x114) = func_800181D4(buf + 0x118, size);
                *(s32 *)(buf + 0x108) = func_800181D4(buf + 0x10C, 0xC);
                lseek(fd, 0, 0);
                write(fd, buf, 0x4000);
                func_80017A58(events);
                close(fd);
            } else {
                result = -3;
            }
        } else {
            result = -6;
            if (r == 1) {
                result = -2;
            }
        }
    } else {
        result = -1;
    }
    func_80017A00(events);
    func_8001F378(buf);
    return result;
}

typedef struct { u8 b[0x80]; } CardIcon1; /* one 16x16 4-bit icon frame */
extern CardTitle D_8001055C;
extern u8 D_80010550[];
extern CardClut D_800105A0, D_80010640, D_800106E0, D_80010780, D_80010820, D_800108C0, D_80010960;
extern CardIcon1 D_800105C0, D_80010660, D_80010700, D_800107A0, D_80010840, D_800108E0, D_80010980;

/* Create (or reopen) the save file `name` for writing and build its header in
   `buf`: the title gets the slot's full-width digit, the icon is one of 7
   (by `kind`) */
s32 func_80019920(char *name, u8 *buf, u32 slot, s32 kind) {
    s32 ok = 1;
    CardTitle title = D_8001055C;
    CardClut clut0 = D_800105A0;
    CardIcon1 icon0 = D_800105C0;
    CardClut clut1 = D_80010640;
    CardIcon1 icon1 = D_80010660;
    CardClut clut2 = D_800106E0;
    CardIcon1 icon2 = D_80010700;
    CardClut clut3 = D_80010780;
    CardIcon1 icon3 = D_800107A0;
    CardClut clut4 = D_80010820;
    CardIcon1 icon4 = D_80010840;
    CardClut clut5 = D_800108C0;
    CardIcon1 icon5 = D_800108E0;
    CardClut clut6 = D_80010960;
    CardIcon1 icon6 = D_80010980;
    u8 *icons[7] = {icon0.b, icon1.b, icon2.b, icon3.b, icon4.b, icon5.b, icon6.b};
    u8 *cluts[7] = {clut0.b, clut1.b, clut2.b, clut3.b, clut4.b, clut5.b, clut6.b};
    s32 fd;
    s32 i;
    u8 *hdr;
    u8 *src;

    title.b[0x3B] = slot + 0x50;
    fd = open(name, 1);
    if (fd >= 0 || (fd = open(name, 0x20200)) >= 0) {
        close(fd);
    } else {
        ok = 0;
    }
    if (ok) {
        fd = open(name, 0x8002);
    }
    for (i = 0x1FFF; i >= 0; i--) {
        buf[i] = 0;
    }
    func_80018044(buf, 2, 1, cluts[kind], icons[kind], title.b);
    hdr = buf + 0x100;
    src = D_80010550;
    for (i = 0; i < 8; i++) {
        hdr[i] = src[i];
    }
    ((s32 *)hdr)[3] = 0;
    ((s32 *)hdr)[4] = 0;
    ((s32 *)hdr)[5] = 0;
    return fd;
}

void func_8001A3DC(u8 *dst, u8 *src, u32 size) {
    u32 i;

    for (i = 0; i < size; i++) {
        *dst++ = *src++;
    }
}

/* Check both card slots: buf gets 16 bytes per slot; bit i set if slot i is
   fine. 0xFFFF / 0xFFFE / 0xFFFA when the card can't be read (u16 result) */
s32 func_8001A410(u8 *buf) {
    s32 events[8];
    s32 mask;
    s32 r;
    s32 i;

    mask = 0;
    func_800178CC(events);
    if (func_80017B64(events) >= 0) {
        r = func_80017CFC(events);
        if (r == 0) {
            for (i = 0; i < 2; i++) {
                if (func_8001A4D4(i, buf + i * 16) == 0) {
                    mask |= 1 << i;
                }
            }
        } else if (r == 1) {
            mask = 0xFFFE;
        } else {
            mask = 0xFFFA;
        }
    } else {
        mask = 0xFFFF;
    }
    func_80017A00(events);
    return mask & 0xFFFF;
}

/* Read a 16-byte record from card file `slot`'s header */
s32 func_8001A4D4(s32 slot, u8 *out) {
    u8 buf[0x80];
    CardName name;
    s32 fd;
    s32 result;

    name = D_80010A00;
    result = -1;
    name.s[22] = slot + '1';
    fd = open(name.s, 1);
    if (fd >= 0) {
        lseek(fd, 0x100, 0);
        if (read(fd, buf, 0x80) == 0x80 && func_8001A608(buf, 0) == 0) {
            result = 0;
            *(Unk16 *)out = *(Unk16 *)(buf + *(s32 *)(buf + 0xC));
        }
        close(fd);
    }
    return result;
}

/* Check a "GHOSTDAT" block: -1 bad, -2 bad header checksum, 0 OK */
s32 func_8001A608(u8 *data, s32 check_body) {
    s32 i;
    u8 *magic = D_80010A18;
    u8 *save = data;
    u8 *body = save + *(s32 *)(save + 0xC);

    for (i = 0; i < 8; i++) {
        if (data[i] != magic[i]) {
            return -1;
        }
    }
    if (func_800181D4(save + 0xC, 0xC) != *(u32 *)(save + 8)) {
        return -2;
    }
    if (check_body && func_800181D4(body, *(u32 *)(save + 0x10)) != *(u32 *)(save + 0x14)) {
        return -1;
    }
    return 0;
}

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly. */
/* Near-match draft (step 61). Logic is right; the only difference is that buf and
   out sit in swapped saved registers (original: buf s2, out s3). */

/* Load ghost data from card file `slot` into out; 1 on success */
s32 func_8001A6B8(s32 slot, u8 *out) {
    CardName name;
    s32 events[8];
    u8 *buf;
    u8 *src;
    s32 fd;
    s32 r;
    s32 result;
    u32 i;
    s32 k;
    u8 *magic;
    u8 *data;
    u8 *save;
    u8 *body;

    name = D_80010A00;
    buf = func_8001F1A0(0x3F00);
    func_800178CC(events);
    name.s[22] = slot + '1';
    if (func_80017B64(events) >= 0) {
        r = func_80017CFC(events);
        if (r == 0) {
            fd = open(name.s, 1);
            if (fd >= 0) {
                lseek(fd, 0x100, 0);
                if (read(fd, buf, 0x3F00) != 0x3F00) {
                    result = -6;
                } else {
                    save = buf;
                    magic = D_80010A18;
                    data = buf;
                    body = save + *(s32 *)(save + 0xC);
                    for (k = 0; k < 8; k++) {
                        if (data[k] != magic[k]) {
                            r = -1;
                            goto checked;
                        }
                    }
                    if (func_800181D4(save + 0xC, 0xC) != *(u32 *)(save + 8)) {
                        r = -2;
                    } else if (func_800181D4(body, *(u32 *)(save + 0x10)) != *(u32 *)(save + 0x14)) {
                        r = -1;
                    } else {
                        r = 0;
                    }
                checked:
                    result = -4;
                    if (r == 0) {
                        data = buf;
                        src = data + *(s32 *)(data + 0xC);
                        for (i = 0; i < *(u32 *)(data + 0x10); i++) {
                            *out++ = *src++;
                        }
                        result = 1;
                    }
                }
                close(fd);
            } else {
                result = -6;
            }
        } else {
            result = -6;
            if (r == 1) {
                result = -2;
            }
        }
    } else {
        result = -1;
    }
    func_80017A00(events);
    return result;
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_8001A6B8);
#endif

/* Save board design `slot` (0-6) to the memory card */
s32 func_8001A900(u32 slot, s16 kind, u16 *clut, u8 *pixels) {
    s32 events[8];
    CardName name;
    u8 *buf;
    s32 fd;
    s32 r;
    s32 result;

    name = D_80010A24;
    if (slot >= 7) {
        return -6;
    }
    name.s[22] = slot + '1';
    buf = func_8001F1A0(0x4000);
    func_800178CC(events);
    if (func_80017B64(events) >= 0) {
        r = func_80017CFC(events);
        if (r == 0) {
            fd = func_8001AAD0(name.s, buf, slot);
            if (fd >= 0) {
                *(s32 *)(buf + 0x208) = kind;
                func_8001ADC8((Image8 *)(buf + 0x200), clut, pixels);
                *(s32 *)(buf + 0x20C) = func_800181D4(buf + 0x210, 0x2200);
                lseek(fd, 0, 0);
                write(fd, buf, 0x4000);
                result = (func_80017A58(events) > 0) ? -6 : 0;
                close(fd);
            } else {
                result = -3;
            }
        } else {
            result = -6;
            if (r == 1) {
                result = -2;
            }
        }
    } else {
        result = -1;
    }
    func_80017A00(events);
    func_8001F378(buf);
    return result;
}

/* Create (or reopen) memory card file `name` for writing and build its header
   in `buf`; `n` > 0 puts a full-width digit at the end of the title */
s32 func_8001AAD0(char *name, u8 *buf, s32 n) {
    CardTitle title;
    CardClut clut;
    CardIcon icon;
    s32 fd;
    s32 ok;
    u8 *p;
    u8 *hdr;
    u8 *src;
    s32 i;

    ok = 1;
    title = D_80010A48;
    clut = D_80010A8C;
    icon = D_80010AAC;
    if (n > 0) {
        title.b[0x3E] = 0x82;
        title.b[0x3F] = n + 0x50;
    }
    fd = open(name, 1);
    if (fd >= 0 || (fd = open(name, 0x20200)) >= 0) {
        close(fd);
    } else {
        ok = 0;
    }
    if (ok) {
        fd = open(name, 0x8002);
    }
    p = buf;
    do {
        *p++ = 0;
    } while (p < buf + 0x2280);
    func_80018044(buf, 2, 1, clut.b, icon.b, title.b);
    hdr = buf + 0x200;
    src = D_80010A3C;
    for (i = 0; i < 8; i++) {
        hdr[i] = src[i];
    }
    ((s32 *)hdr)[2] = 0;
    ((s32 *)hdr)[3] = 0;
    return fd;
}

void func_8001ADC8(Image8 *dst, u16 *clut, u8 *pixels) {
    s32 i;

    for (i = 0; i < 256; i++) {
        dst->clut[i] = clut[i];
    }
    for (i = 0; i < 0x2000; i++) {
        dst->pixels[i] = pixels[i];
    }
}

/* Status of all 7 save slots on the card: each slot's result in out[i]; bit i
   set if slot i is usable. -1/-2/-6 when the card can't be read */
s32 func_8001AE14(s16 *out) {
    s32 events[8];
    s32 mask;
    s32 r;
    s32 i;
    s32 v;

    mask = 0;
    func_800178CC(events);
    if (func_80017B64(events) >= 0) {
        r = func_80017CFC(events);
        if (r == 0) {
            for (i = 0; i < 7; i++) {
                /* called before its definition in the original: implicit int return */
                v = (s16)((s32 (*)(s32))func_8001AEE0)(i);
                if (v >= 0) {
                    mask |= 1 << i;
                }
                out[i] = v;
            }
        } else if (r == 1) {
            mask = -2;
        } else {
            mask = -6;
        }
    } else {
        mask = -1;
    }
    func_80017A00(events);
    return mask;
}

/* Read a word from the header of saved board design `slot` (BOARD1..BOARD7) */
s16 func_8001AEE0(s32 slot) {
    u8 buf[0x80];
    CardName name;
    s32 fd;
    s32 result;

    name = D_80010C2C;
    result = -1;
    name.s[22] = slot + '1';
    fd = open(name.s, 1);
    if (fd >= 0) {
        lseek(fd, 0x200, 0);
        if (read(fd, buf, 0x80) == 0x80) {
            result = *(s32 *)(buf + 8);
        }
        close(fd);
    }
    return result;
}

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly. */
/* func_8001AFD0 - load a custom board design from the card. NEAR MATCH: same size,
 * 9 differing words. Keys found: one variable `ret` holds first the work buffer, then
 * the result (the original shares s0 between slot, buffer and result), and the
 * buffer goes through a temp `buf` assigned after the slot digit is stored.
 * Left: the original schedules `addiu a0, sp, 0x10` before the slot-digit store,
 * and copies the buffer into a0 (not a3) for the copy loops. */
/* Load custom board design `slot` from the memory card: 256 CLUT entries into
   clut and 0x2000 pixel bytes into pixels. Returns the design's word at +8, or
   -4 bad data, -5 no file, -6 read error, -1/-2/-6 card errors */
s32 func_8001AFD0(s32 slot, u16 *clut, u8 *pixels) {
    s32 events[8];
    CardName name;
    s32 fd;
    u8 *buf;
    s32 r;
    s32 ret; /* first the work buffer, then the result */
    s32 i;

    name = D_80010C2C;
    buf = func_8001F1A0(0x4000);
    name.s[0x16] = slot + '1';
    ret = (s32)buf;
    func_800178CC(events);
    if (func_80017B64(events) >= 0) {
        r = func_80017CFC(events);
        if (r == 0) {
            fd = open(name.s, 1);
            if (fd >= 0) {
                lseek(fd, 0x200, 0);
                if (read(fd, (u8 *)ret, 0x2280) == 0x2280) {
                    if (func_8001B1AC((u8 *)ret) == 0) {
                        buf = (u8 *)ret;
                        ret = *(s32 *)(buf + 8);
                        for (i = 0; i < 0x100; i++) {
                            clut[i] = ((u16 *)(buf + 0x10))[i];
                        }
                        for (i = 0; i < 0x2000; i++) {
                            pixels[i] = buf[0x210 + i];
                        }
                    } else {
                        ret = -4;
                    }
                } else {
                    ret = -6;
                }
                close(fd);
            } else {
                ret = -5;
            }
        } else if (r == 1) {
            ret = -2;
        } else {
            ret = -6;
        }
    } else {
        ret = -1;
    }
    func_80017A00(events);
    return ret;
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_8001AFD0);
#endif

/* Check a save block: 0 = OK, -1 = no 'ORGBOARD' header, -2 = bad checksum */
s32 func_8001B1AC(u8 *data) {
    s32 i;
    u8 *magic = D_80010C44;
    u8 *save = data;

    for (i = 0; i < 8; i++) {
        if (data[i] != magic[i]) {
            return -1;
        }
    }
    return (func_800181D4(save + 0x10, 0x2200) != *(u32 *)(save + 0xC)) ? -2 : 0;
}

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly. */
/* func_8001B228 - controller init. NEAR MATCH (same size).
 * Only the constant/store schedule differs: the original loads 0x80 into v1 and
 * 0x18 into v0 up front, stores the 0x18 pair, then the 0x80 chain
 * (FC4, FC2, FCC, FCA, FD2), then 0x60. Tried all orders of the three chains
 * (27-30 diff lines each). */
/* Controller init: clear the send buffers, set default analog calibration
   (centre 0x80, dead zone 0x18, range 0x60; negCon twist and buttons), start pads */
void func_8001B228(void) {
    s32 i;

    for (i = 0; i < 0x22; i++) {
        ((u8 *)&D_80058F00[0])[i] = 0;
        ((u8 *)&D_80058F00[1])[i] = 0;
    }
    D_80057FC2[0].dead = D_80057FC2[1].dead = 0x18;
    D_80057FD2 = D_80057FC2[1].center[0] = D_80057FC2[1].center[1] = D_80057FC2[0].center[0] = D_80057FC2[0].center[1] = 0x80;
    D_80057FC2[0].range = D_80057FC2[1].range = 0x60;
    D_80057FD6 = 0x64;
    D_80057FD8.min = D_80057FD4 = 8;
    D_80057FD8.range = 0xC8;
    InitPAD((char *)&D_80058B58[0], 0x22, (char *)&D_80058B58[1], 0x22);
    SendPAD((char *)&D_80058F00[0], 0x22, (char *)&D_80058F00[1], 0x22);
    StartPAD();
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_8001B228);
#endif

/* Read pad `port`: its buttons (1 = pressed), or 0xFFFF0000 if no valid data.
   If info is given it gets the 4 analog (or mouse) bytes and, at [4], the pad type. */
u32 func_8001B320(s32 port, u8 *info) {
    u32 buttons;
    u32 old;

    if (D_80058B58[port].status == 0) {
        if (info != NULL) {
            info[4] = D_80058B58[port].type;
        }
        if (D_80058B58[port].type == 0x41 || D_80058B58[port].type == 0x53 ||
            D_80058B58[port].type == 0x73) {
            buttons = ~((D_80058B58[port].buttons[0] << 8) | D_80058B58[port].buttons[1]) & 0xFFFF;
        } else {
            buttons = 0;
        }
        switch (D_80058B58[port].type) {
            case 0x53:
                /* analog joystick: move the extra buttons to their digital places */
                old = buttons;
                if (info != NULL) {
                    info[0] = D_80058B58[port].analog[0];
                    info[1] = D_80058B58[port].analog[1];
                    info[2] = D_80058B58[port].analog[2];
                    info[3] = D_80058B58[port].analog[3];
                }
                buttons &= 0xFF61;
                buttons |= (old & 4) << 5;
                buttons |= (old & 0xA) << 1;
                buttons |= (old & 0x10) >> 1;
                old &= 0x80;
                old >>= 6;
                buttons |= old;
                break;
            case 0x73:
                if (info != NULL) {
                    info[0] = D_80058B58[port].analog[0];
                    info[1] = D_80058B58[port].analog[1];
                    info[2] = D_80058B58[port].analog[2];
                    info[3] = D_80058B58[port].analog[3];
                }
                break;
            case 0x12:
                if (info != NULL) {
                    info[0] = D_80058B58[port].analog[0];
                    info[1] = D_80058B58[port].analog[1];
                    info[2] = ~D_80058B58[port].buttons[0];
                    buttons &= ~3;
                    info[3] = ~D_80058B58[port].buttons[1];
                }
                break;
            case 0x41:
            default:
                if (info != NULL) {
                    info[0] = 0;
                    info[1] = 0;
                    info[2] = 0;
                    info[3] = 0;
                }
                break;
        }
    } else {
        buttons = 0xFFFF0000;
        if (info != NULL) {
            info[0] = 0;
            info[1] = 0;
            info[2] = 0;
            info[3] = 0;
            info[4] = 0;
        }
    }
    return buttons;
}

void func_8001B59C(void) {
    D_80047D18[0] = 0;
    D_80047D18[1] = 0;
}

s32 func_8001B5B4(s32 index, s32 value) {
    s32 old = D_80047D18[index];

    D_80047D18[index] = value;
    return old;
}

void func_8001B5D0(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (--D_80047D18[i] >= 0) {
            D_80058F00[i].unk0 = 1;
            D_80058F00[i].unk1 = 0x40;
            D_80058F00[i].unk2 = 1;
        } else {
            D_80058F00[i].unk0 = 1;
            D_80058F00[i].unk1 = 0x40;
            D_80058F00[i].unk2 = 0;
            D_80047D18[i] = 0;
        }
    }
}

void func_8001B64C(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        D_80058F00[i].unk0 = 1;
        D_80058F00[i].unk1 = 0x40;
        D_80058F00[i].unk2 = 0;
        D_80047D18[i] = 0;
    }
}

/* Convert raw analog pad bytes `in` into calibrated values in `out`:
   sticks to -128..127 around the centre, negCon buttons to 0..255 */
void func_8001B6A8(u8 *in, u8 *out) {
    s32 i;
    s16 v;
    s16 neg;
    s16 d;

    switch (in[4]) {
        case 0x53:
        case 0x73:
            for (i = 0; i < 4; i++) {
                v = in[i] - D_80057FC2[i / 2].center[i % 2];
                if (v < 0) {
                    v = -v;
                    neg = -1;
                } else {
                    neg = 0;
                }
                d = v - D_80057FC2[i / 2].dead;
                v = 0;
                if (d >= 0) {
                    if (D_80057FC2[i / 2].range < d) {
                        v = 0x7F;
                    } else {
                        v = d * 0x7F / D_80057FC2[i / 2].range;
                    }
                }
                out[i] = neg ? -v - 0x80 : v - 0x80;
            }
            break;
        case 0x23:
            v = in[0] - D_80057FD2;
            if (v < 0) {
                v = -v;
                neg = -1;
            } else {
                neg = 0;
            }
            d = v - D_80057FD4;
            v = 0;
            if (d >= 0) {
                if (D_80057FD6 < d) {
                    v = 0x7F;
                } else {
                    v = d * 0x7F / D_80057FD6;
                }
            }
            if (neg) {
                out[0] = -v - 0x80;
            } else {
                out[0] = v - 0x80;
            }
            for (i = 1; i < 4; i++) {
                d = in[i] - D_80057FD8.min;
                if (d < 0) {
                    out[i] = 0;
                } else if (D_80057FD8.range < d) {
                    out[i] = 0xFF;
                } else {
                    out[i] = d * 0xFF / D_80057FD8.range;
                }
            }
            break;
        default:
            for (i = 0; i < 4; i++) {
                out[i] = in[i];
            }
            break;
    }
    out[4] = in[4];
}

/* Open the link cable ("sio:") for 2-player VS and set it up */
void func_8001B9A4(void) {
    D_80050698 = -1;
    D_8005069C = -1;
    D_800506B0 = 500000;
    D_800506B4 = 500000;
    func_8003D0D4();
    EnterCriticalSection();
    D_80050698 = open(D_80010C50, 1);
    D_8005069C = open(D_80010C50, 2);
    ExitCriticalSection();
    func_8003D714(1, 3, 2073600);
    func_8003D714(1, 4, 8);
    func_8003D714(4, 0, (s32)func_8001C068);
    func_8001BF08();
}

void func_8001BA78(void) {
    EnterCriticalSection();
    func_8001BF08();
    if (D_80050698 != -1) {
        close(D_80050698);
        D_80050698 = -1;
    }
    if (D_8005069C != -1) {
        close(D_8005069C);
        D_8005069C = -1;
    }
    func_8003D10C();
    ExitCriticalSection();
}

/* Link cable: send up to 8 bytes (last byte = tag), receive the other side's 8 */
u8 func_8001BAFC(u8 n, u8 *buf, u8 tag) {
    u8 ret = 0;
    s32 i;
    u8 *s;

    if (D_8005AB5C < 3) {
        if (D_8005AB5C > 0) {
            for (i = 0; i < 8; i++) {
                if (i < n) {
                    LINK_SEND[i] = buf[i];
                } else {
                    LINK_SEND[i] = 0;
                }
            }
            s = D_800506A7;
            *s = tag;
            D_800506B0 = 500000;
            D_800506B4 = 500000;
            if (D_8005AB5C == 1) {
                write(D_8005069C, s - 7, 8);
                if (D_8005AB5C != -1) {
                    read(D_80050698, D_800506A8, 8);
                }
            } else {
                read(D_80050698, D_800506A8, 8);
                if (D_8005AB5C != -1) {
                    write(D_8005069C, s - 7, 8);
                }
            }
            for (i = 0; i < n; i++) {
                buf[i] = D_800506A8[i];
            }
            ret = D_800506A8[7];
            goto end;
        }
    }
    for (i = 0; i < n; i++) {
        buf[i] = 0;
    }
end:
    return ret;
}

/* Link cable: swap one byte with the other console (sender writes first) */
u8 func_8001BCB4(s32 timeout, u8 value) {
    s32 i;
    u8 *s;
    u8 *q;

    if (timeout < 0) {
        timeout = 5000000;
    }
    i = 7;
    q = D_800506A7;
    do {
        *q-- = value;
        i--;
    } while (i >= 0);
    s = D_800506A7;
    *s = 0xDD;
    D_800506B0 = timeout;
    D_800506B4 = timeout;
    if (D_8005AB5C < 3) {
        if (D_8005AB5C > 0) {
            if (D_8005AB5C == 1) {
                write(D_8005069C, s - 7, 8);
                if (D_8005AB5C != -1) {
                    read(D_80050698, D_800506A8, 8);
                }
            } else {
                read(D_80050698, D_800506A8, 8);
                if (D_8005AB5C != -1) {
                    write(D_8005069C, s - 7, 8);
                }
            }
            value = D_800506A8[0];
            goto end;
        }
    }
    value = 0;
end:
    return value;
}

/* Link cable: try to connect; decides which console is master */
s32 func_8001BDD8(s32 timeout) {
    if (timeout < 0) {
        timeout = 500000;
    }
    switch (D_8005AB5C) {
        case 0:
            D_8005AB5C = 3;
            if ((func_8003D714(0, 0, 0) & 0x180) == 0x180) {
                func_8003D714(1, 1, 2);
                func_8001BF48(timeout);
            } else if ((func_8003D714(0, 0, 0) & 0x180) == 0x100) {
                func_8003D714(1, 1, 1);
                func_8001BFFC();
            } else {
                D_8005AB5C = 0;
                func_8003D714(1, 1, 3);
            }
            break;
        case 3:
            if ((func_8003D714(0, 0, 0) & 0x180) == 0x80) {
                func_8001BF48(timeout);
            }
            break;
        default:
            if ((func_8003D714(0, 0, 0) & 0x180) == 0x180) {
                D_8005AB5C = 0;
                func_8003D714(1, 1, 3);
            }
            break;
    }
    return D_8005AB5C;
}

void func_8001BF08(void) {
    D_8005AB5C = 0;
    func_8003D714(2, 0, 0);
    func_8003D714(1, 1, 3);
}

s32 func_8001BF48(s32 tries) {
    s32 ret;
    s32 i;

    ret = -1;
    for (i = tries; i > 0; i--) {
        if ((func_8003D714(0, 0, 0) & 0x180) == 0x80) {
            func_8003D714(1, 1, 0);
            func_8003D714(1, 1, 0);
            func_8003D714(5, 0, 0);
            SetDispMask(1);
            VSync(0);
            D_8005AB5C = 1;
            ret = 0;
            break;
        }
    }
    return ret;
}

s32 func_8001BFFC(void) {
    while (func_8003D714(0, 0, 0) & 0x100) {
    }
    func_8003D714(1, 1, 0);
    func_8003D714(5, 0, 0);
    SetDispMask(1);
    VSync(0);
    D_8005AB5C = 2;
    return 0;
}

s32 func_8001C068(s32 which) {
    s32 ret = 1;

    if (which == 1) {
        if (--D_800506B0 == 0) {
            D_8005AB5C = -1;
            ret = 0;
        }
    } else if (which == 2) {
        if (--D_800506B4 == 0) {
            D_8005AB5C = -1;
            ret = 0;
        }
    }
    return ret;
}

void func_8001C0D4(s32 *arg0) {
    s32 i;

    for (i = 15; i >= 0; i--) {
        arg0[i] = 0;
    }
}

s32 func_8001C0F4(GameState *state, s32 arg1) {
    s32 i;

    for (i = 15; i >= 0; i--) {
        ((s32 *)state)[i] = 0;
    }
    state->mode = 0;
    state->unk4 = 0;
    if (arg1 != 0) {
        state->unk8 = -1;
    } else {
        state->unk8 = 0;
    }
    return 3;
}

s32 func_8001C130(GameState *state, s16 arg1) {
    s32 i;

    for (i = 15; i >= 0; i--) {
        ((s32 *)state)[i] = 0;
    }
    state->mode = 1;
    File_Read(0x5B, 0, NULL, 0x104);
    File_Read(0x5C, 0, &state->unk8, 1);
    File_Read(0x13, 0, &state->unkC[0], 1);
    File_Read(0x14, 0, &state->unkC[1], 1);
    state->unkC[2] = arg1;
    File_Read(0x17, 0, &state->unkC[3], 1);
    File_Read(0x18, 0, &state->unkC[4], 1);
    return 6;
}

/* Init game mode 2: load the mode's files and the course for D_800570E0/D_800570DC */
s32 func_8001C208(GameState *state, s16 arg1) {
    FileIds10 ids = D_80010C58;
    s32 i;
    s32 id;
    s32 *mode;

    for (i = 15; i >= 0; i--) {
        ((s32 *)state)[i] = 0;
    }
    state->mode = 2;
    mode = &D_800570E0;
    state->unk4 = 0x4000;
    if (*mode == 0) {
        D_800570DC = D_80057118;
    }
    File_Read(0x5D, 0, NULL, 0x104);
    id = 0x5E;
    if (D_800570EA != 0 && *mode != 0) {
        id = 0x5F;
    }
    File_Read(id, 0, &state->unk8, 1);
    switch (D_800570E0) {
        case 0:
            File_Read(ids.v[D_800570DC], 0, &state->unkC[0], 1);
            break;
        case 2:
        case 3:
        case 4:
            File_Read(0x60, 0, &state->unkC[0], 1);
            break;
        case 7:
            File_Read(0x62, 0, &state->unkC[0], 1);
            break;
        case 8:
            File_Read(0x63, 0, &state->unkC[0], 1);
            break;
        case 5:
            File_Read(0x61, 0, &state->unkC[0], 1);
            break;
    }
    state->unkC[1] = arg1;
    return 6;
}

/* Init game mode 13: load its files, picked by D_800570C8[0] and the 3 choices */
s32 func_8001C3C4(GameState *state, s16 *choice) {
    FileIds8 a = D_80010C94;
    FileIds8 b = D_80010CA4;
    FileIds8 c = D_80010CB4;
    FileIds8 d = D_80010CC4;
    s32 i;

    for (i = 15; i >= 0; i--) {
        ((s32 *)state)[i] = 0;
    }
    state->mode = 13;
    File_Read(0x6E, 0, NULL, 0x104);
    File_Read(0x6F, 0, &state->unk8, 1);
    File_Read(a.v[D_800570C8.sel[0].v[0]], 0, &state->unkC[0], 1);
    File_Read(b.v[choice[0]], 0, &state->unkC[1], 1);
    File_Read(c.v[choice[1]], 0, &state->unkC[2], 1);
    File_Read(d.v[choice[2]], 0, &state->unkC[3], 1);
    File_Read(0x3E, 0, &state->unkC[4], 1);
    File_Read(0x3F, 0, &state->unkC[5], 1);
    return 6;
}

s32 func_8001C628(GameState *state) {
    s32 i;

    for (i = 15; i >= 0; i--) {
        ((s32 *)state)[i] = 0;
    }
    state->mode = 3;
    state->unk4 = 0;
    File_Read(0x56, 0, &state->unk8, 1);
    return 3;
}

/* (arg1 is passed on to func_8001C6EC unchanged) */
s32 func_8001C67C(GameState *state, s32 arg1) {
    s32 i;

    if (D_800570E0 == 6) {
        D_800570C8.sel[0].v[0] = 0;
        D_800570CA = 0;
        D_800570CC = 0;
        D_800570CE = 0;
        D_800570D0 = 0;
    }
    for (i = 15; i >= 0; i--) {
        ((s32 *)state)[i] = 0;
    }
    return func_8001C6EC(state, arg1);
}

/* GameSetup, RiderRec and g_Setup are in include/game.h */

extern s16 D_80010D3C[];   /* 10 values: course setting per stage */
extern s16 D_80010CD4[];   /* points per result; D_80010CD6 = D_80010CD4 + 1: rank thresholds */
extern s16 D_80047D20[][10];
extern void func_8001CC14();
extern void func_8001D0EC();
extern void func_8001D5C8();
extern s32 func_8001D8B4();
extern s16 func_8001D968();

typedef struct {
    s16 v[10];
} S16x10;

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but not yet
   checked byte for byte: its switch needs a jump table in game.c's .rodata,
   and the data between that and func_8001C208's table (0x80010C94-0x80010D54:
   file id tables, demo file names, D_80010D3C) would have to move into C first. */
/* Set up the next race or event for the current game mode (D_800570E0): load
   its files, pick the overlay to run next, then work out the competition
   standing (points so far, points needed, rank reached) */
s32 func_8001C6EC(GameState *state, s32 arg1) {
    S16x10 tbl;
    GameSetup *g;
    RiderRec *rec;
    s32 ret;
    s32 two;
    s32 i;
    s32 k;
    s32 sum;
    s32 left;
    s16 v;

    tbl = *(S16x10 *)D_80010D3C;
    ret = 6;
    g = g_Setup;
    state->unk4 = 4;
    two = D_800570EC != 0;
    switch (g->mode) {
        case 0:
            g->unk54 = 0;
            rec = (RiderRec *)D_80057124;
            for (i = 0; i < 8; i++, rec++) {
                rec->unk0 = g->sel[0].v[1];
                for (k = 0; k < 2; k++) {
                    rec->unk2[k] = -1;
                    rec->name[k][0][0] = 0;
                    rec->name[k][1][0] = 0;
                    rec->unk8E = 0;
                    rec->unk90 = 0;
                }
                if (g->stage == 0) {
                    g->unk58 = 7;
                    for (k = 9; k >= 0; k--) {
                        rec->unk94[k] = -1;
                    }
                }
            }
            v = tbl.v[g->stage] + 10;
            if (g->stage == 1) {
                g->unk14 = 16;
            } else if (g->stage == 6) {
                g->unk14 = 17;
            } else {
                g->unk14 = v;
            }
            ret = 7;
            func_8001CC14(state, g, g->stage, arg1);
            g->unk14 = v;
            state->mode = 5;
            state->unk4 = 0x6BA70;
            break;
        case 1:
            ret = 7;
            g->unk14 = g->stage;
            func_8001CC14(state, g, g->stage, arg1);
            state->mode = 6;
            state->unk4 = 0x5CA70;
            break;
        case 5:
            func_8001D5C8(state, g, g->unk14);
            state->mode = 9;
            state->unk4 = 0x4000;
            break;
        case 6:
            func_8001D5C8(state, g, g->unk14);
            state->mode = 10;
            state->unk4 = 0x4000;
            break;
        case 7:
            func_8001D5C8(state, g, g->unk14);
            state->mode = 11;
            state->unk4 = 0xBE00;
            break;
        case 8:
            func_8001D5C8(state, g, g->unk14);
            state->mode = 12;
            state->unk4 = 0x4000;
            break;
        case 4:
            state->unkC[8] = 0;
            func_8001D0EC(state, g);
            if (D_8005AB5C == 1 || D_8005AB5C == 2) {
                state->mode = 8;
            } else {
                g->mode = 2;
                state->mode = 7;
            }
            state->unk4 = 0x4000;
            break;
        case 3:
            state->unkC[8] = 0;
            func_8001D0EC(state, g);
            state->mode = 4;
            state->unk4 = 0xBE00;
            break;
        default:
            state->unk4 = 0x4000;
            state->mode = 7;
            state->unkC[8] = arg1;
            v = func_8001D8B4(0x801F1E00 - state->unk4);
            switch (arg1) {
                case 1:
                    g->sel[0] = g->sel[1];
                    g->unk14 = v;
                    break;
                case 2:
                    state->unkC[8] = ~func_8001D968(state);
                    g->sel[1] = g->sel[0];
                    break;
            }
            func_8001D0EC(state, g);
            break;
    }
    if (state->mode != 8) {
        func_8001BF08();
    }
    if ((u32)g->mode < 2) {
        sum = 0;
        rec = &g->rec[g->sel[0].v[0]];
        for (i = 0; i < g->stage; i++) {
            if (rec->unk94[i] >= 0) {
                sum += D_80010CD4[rec->unk94[i]];
            }
        }
        left = D_80047D20[two][g->stage];
        D_80058090[0] = g->stage;
        D_80058090[3] = sum;
        D_80058090[2] = left;
        left -= sum;
        D_80058090[4] = g->unk58;
        for (i = 0; i < 7; i++) {
            if (D_80010CD4[i + 1] < left) {
                left = i;
                break;
            }
        }
        if (i >= 7) {
            left = -1;
        }
        D_80058090[5] = left;
        if (g->mode == 0) {
            D_80058090[1] = 0;
        } else {
            D_80058090[1] = 1;
        }
    }
    return ret;
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_8001C6EC);
#endif

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly. */
/* func_8001CC14 - race file loader. NEAR MATCH: 2 words differ (same size, 310).
 * The only difference is scheduling: the original computes board + 0x12D and
 * board + 0x137 before &r1, while GCC here puts &r1 (StoreImage's argument) first.
 * Keys that got it this far:
 *  - read setup[10], setup[2]*3 + setup[3] and setup[0] into separate temporaries
 *    first; the table copies are single insns until final, so sched moves across them
 *  - size `r2.w * 2 * r2.h * 2`; set file `course * 9 + 0xB4 + raw23`
 *  - mode test `if (mode < 0) goto other; if (mode < 2) {...} else { other: ... }`
 *    (a plain && is folded to sltiu; the original has bltz + slti)
 *  - one RECT pointer shared by both branches
 * The types/externs block at the top must go into game.c with it. */
/* Race file loader (func_8001CC14) */
typedef struct { char *p[10]; } NameTbl10;
typedef struct { s32 v[6]; } IdTbl6;
typedef struct { s32 v[4]; } IdTbl4;
typedef struct {
    u8 pad0[0xC];
    void *f0C;
    void *f10;
    void *f14; /* overlay/data load address */
    void *f18;
    u_long *f1C;
    void *f20;
    void *f24;
    void *f28;
} RaceFiles;
extern NameTbl10 D_80010E90;
extern NameTbl10 D_80010FA8;
extern NameTbl10 D_800110C0;
extern IdTbl6 D_800110E8;
extern IdTbl4 D_80011100;
extern RECT D_80011110;
extern RECT D_80011118;
extern char D_80011120[];
extern char D_8001113C[];
extern s32 func_8001EB28(char *name);
extern s32 func_8001E8E0(char *name, u_long *buf);

/* Queue the files for a race: course, board textures (patched into VRAM through a
   temporary copy), and the mode's extra files. mode 0/1/2 */
void func_8001CC14(RaceFiles *rf, s16 *setup, s32 board, s32 mode) {
    NameTbl10 boardTex;
    NameTbl10 boardTex2;
    NameTbl10 boardImg;
    IdTbl6 courseIds;
    IdTbl4 courseIds2;
    RECT r1;
    RECT r2;
    s32 course;
    s32 courseFile;
    s32 setFile;
    s32 extraFile;
    u_long *buf;
    RECT *rect;
    u_long *img;
    s32 raw23;
    s32 tex2File;
    s32 tex3File;
    s32 raw10;

    raw10 = setup[10];
    raw23 = setup[2] * 3 + setup[3];
    course = setup[0];
    boardTex = D_80010E90;
    boardTex2 = D_80010FA8;
    boardImg = D_800110C0;
    courseIds = D_800110E8;
    courseIds2 = D_80011100;
    r1 = D_80011110;
    r2 = D_80011118;
    courseFile = raw10 + 0xEF;
    setFile = course * 9 + 0xB4 + raw23;
    extraFile = D_80010CE4[course] * 4 + 0xE8;
    tex3File = board + 0x137;
    tex2File = board + 0x12D;
    buf = func_8001F1A0(r2.w * 2 * r2.h * 2);
    if (mode < 0) {
        goto other;
    }
    if (mode < 2) {
        rect = &r1;
        StoreImage(rect, buf);
        DrawSync(0);
        func_8001EB28(boardTex.p[board]);
        func_8001EB28(D_80011120);
        func_8001EB28(D_8001113C);
        LoadImage(rect, buf);
        DrawSync(0);
    } else {
    other:
        rect = &r2;
        StoreImage(rect, buf);
        DrawSync(0);
        func_8001EB28(boardTex2.p[board]);
        LoadImage(rect, buf);
        DrawSync(0);
        File_Read(0x90, NULL, NULL, 0x104);
    }
    func_8001F378(buf);
    rf->f14 = (void *)0x80195394;
    File_Read(courseFile, NULL, &rf->f0C, 1);
    switch (mode) {
    case 0:
        File_Read(extraFile, rf->f14, NULL, 1);
    case 1:
        File_Read(courseIds.v[course], NULL, &rf->f10, 1);
        rf->f1C = (u_long *)((u8 *)rf->f14 - 0xF000);
        func_8001E8E0(boardImg.p[board], rf->f1C);
        if (mode == 1) {
            DrawSync(0);
            img = rf->f1C;
            func_8001EC78((u16 *)(img + img[1]));
            func_8001EC78((u16 *)(img + img[2]));
            DrawSync(0);
        }
        break;
    case 2:
        File_Read(courseIds2.v[course], NULL, &rf->f10, 1);
        File_Read(D_800570EC != 0 ? tex3File : tex2File, NULL, &rf->f18, 1);
        break;
    }
    File_Read(setFile, NULL, &rf->f24, 1);
    File_Read(0xE4, NULL, &rf->f20, 1);
    if (mode == 2) {
        File_Read(0x91, NULL, &rf->f28, 1);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_8001CC14);
#endif

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly. */
/* func_8001D0EC - two-player race file loader. NEAR MATCH: same size (311) and
 * frame; the instruction order matches almost everywhere. Left (115 words, nearly
 * all register numbers): the original puts rf in s1, ch1/ch2 in s2/s3 and setup in
 * s4; GCC here gives ch1/ch2 s1/s2, setup s3, rf s4. Also small delay-slot
 * differences in the "default" character case.
 * Keys found: read all setup fields into temps first; compute the three course
 * file numbers BEFORE rand() (they live in saved registers across the call);
 * `D_80010CE4[ch1] * 4 + 0xE5 + r % 4`; who = (x == 0 || x == 1) ? 0 : x != 3
 * (folds to sltiu). The types/externs block must go into game.c with it. */
/* Two-player race file loader (func_8001D0EC) */
typedef struct { s32 v[5]; } FileIds5;
typedef struct {
    s16 ch;    /* character */
    s16 pad2;
    s16 board;
    s16 color;
    s16 pad8;
} RacePlayer;
typedef struct {
    RacePlayer p[2];
    s16 course;
    s16 pad16;
    s32 mode;
} RaceSetup2;
typedef struct {
    u8 pad0[0xC];
    void *f0C;
    void *f10;
    void *f14;
    void *f18;
    void *f1C;
    void *f20;
    void *f24;
    void *f28;
    u32 f2C;
} RaceFiles2;
extern FileIds5 D_80011174;

/* Queue the files for a two-player race: course, both characters and boards,
   and each player's character voice/extra file */
void func_8001D0EC(RaceFiles2 *rf, RaceSetup2 *setup) {
    FileIds7 ids7;
    FileIds5 ids5;
    s32 set1;
    s32 set2;
    s32 course;
    s32 ch1;
    s32 ch2;
    s32 r;
    s32 f;
    s32 who;
    s32 c;
    s32 courseFile;
    s32 course3File;
    s32 courseMusic;
    s32 extraFile;
    s32 b1, c1, b2, c2;

    course = setup->course;
    ch1 = setup->p[0].ch;
    b1 = setup->p[0].board;
    c1 = setup->p[0].color;
    ch2 = setup->p[1].ch;
    b2 = setup->p[1].board;
    c2 = setup->p[1].color;
    ids7 = D_80011158;
    ids5 = D_80011174;
    set1 = ch1 * 9 + 0xB4 + (b1 * 3 + c1);
    set2 = ch2 * 9 + 0xB4 + (b2 * 3 + c2);
    courseFile = course + 0xEF;
    course3File = course + 0x11B;
    courseMusic = course + 0x101;
    r = rand();
    extraFile = D_80010CE4[ch1] * 4 + 0xE5 + r % 4;
    if (setup->mode == 3 && (course == 0 || course == 9)) {
        f = course == 0 ? 0x125 : 0x126;
    } else {
        f = courseMusic;
    }
    File_Read(f, NULL, NULL, 0x104);
    File_Read(0x129, NULL, NULL, 0x104);
    if (setup->mode == 3) {
        File_Read(course3File, NULL, &rf->f0C, 1);
        File_Read(ch1 < 5 ? ids5.v[ch1] : ids7.v[ch1], NULL, &rf->f10, 1);
        File_Read(ch2 < 5 ? ids5.v[ch2] + 5 : ids7.v[ch2] + 7, NULL, &rf->f14, 1);
        f = 0xEE;
    } else {
        File_Read(courseFile, NULL, &rf->f0C, 1);
        File_Read(ids7.v[ch1], NULL, &rf->f10, 1);
        File_Read(ids7.v[ch2] + 7, NULL, &rf->f14, 1);
        f = extraFile;
    }
    File_Read(f, NULL, &rf->f18, 1);
    File_Read(0xED, NULL, &rf->f1C, 1);

    who = (D_8005AB5C == 0 || D_8005AB5C == 1) ? 0 : D_8005AB5C != 3;
    switch (ch1) {
    case 4:
        f = who + 0xD8;
        break;
    case 5:
        f = who + 0xDA;
        break;
    case 6:
        f = who + 0xDC;
        break;
    default:
        f = set1;
        if (rf->f2C < 2 && D_800570EA != 0) {
            c = who != 0 ? ch2 : ch1;
            switch (c) {
            case 2:
                f = setup->p[who].board + 0xDE;
                break;
            case 3:
                f = setup->p[who].board + 0xE1;
                break;
            }
        }
        break;
    }
    File_Read(f, NULL, &rf->f24, 1);

    who = D_8005AB5C != 2;
    switch (ch2) {
    case 4:
        f = who + 0xD8;
        break;
    case 5:
        f = who + 0xDA;
        break;
    case 6:
        f = who + 0xDC;
        break;
    default:
        f = set2;
        if (rf->f2C < 2 && D_800570EA != 0) {
            c = who != 0 ? ch2 : ch1;
            switch (c) {
            case 2:
                f = setup->p[who].board + 0xDE;
                break;
            case 3:
                f = setup->p[who].board + 0xE1;
                break;
            }
        }
        break;
    }
    File_Read(f, NULL, &rf->f28, 1);
    File_Read(0xE4, NULL, &rf->f20, 1);
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_8001D0EC);
#endif

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly. */
/* func_8001D5C8 - race file loader. NEAR MATCH (same size; 23 words differ).
 * Only register allocation differs: in the original, setup->unk4 is loaded into
 * v1 and the u4*3+u6 sum is built in v0; here it is the other way round.
 * Lessons found while matching: each switch case calls File_Read itself, the
 * sums are grouped as course*9 + (...) and table*4 + (rand()%4 + 0xE5), the
 * constant 0xED needs its own variable (kept in s5), and the last switch needs
 * its own variable. Needs RaceSetup / FileIds7 / D_80010CE4 from src/game.c. */
/* Load the files for a race: rider `rider`, the course and mode in `setup` */
void func_8001D5C8(GameState *state, RaceSetup *setup, s32 rider) {
    s32 course;
    s32 u4;
    s32 u6;
    FileIds7 tbl;
    s32 riderFile;
    s32 id;
    s32 extra;
    s32 variant;
    s32 base;
    s32 last;

    course = setup->course;
    u4 = setup->unk4;
    u6 = setup->unk6;
    tbl = D_80011158;
    riderFile = rider + 0xEF;
    id = rider + 0x101;
    extra = u4 * 3 + u6 + 0xB4 + course * 9;
    variant = D_80010CE4[course] * 4 + (rand() % 4 + 0xE5);
    File_Read(id, 0, NULL, 0x104);
    base = 0xED;
    switch (setup->mode) {
        case 5:
            File_Read(0x128, 0, NULL, 0x104);
            File_Read(0x127, 0, NULL, 0x104);
            break;
        case 6:
            File_Read(0x12A, 0, NULL, 0x104);
            break;
        case 7:
            File_Read(0x12B, 0, NULL, 0x104);
            break;
        case 8:
            File_Read(0x12C, 0, NULL, 0x104);
            break;
        default:
            File_Read(0x129, 0, NULL, 0x104);
            break;
    }
    File_Read(riderFile, 0, &state->unkC[0], 1);
    File_Read(tbl.v[course], 0, &state->unkC[1], 1);
    switch (setup->mode) {
        case 6:
            File_Read(variant, 0, &state->unkC[2], 1);
            break;
        case 8:
            if (course < 6) {
                File_Read(variant, 0, &state->unkC[2], 1);
                break;
            }
            File_Read(base, 0, &state->unkC[3], 1);
            break;
        default:
            File_Read(variant, 0, &state->unkC[2], 1);
            File_Read(base, 0, &state->unkC[3], 1);
            break;
    }
    switch (course) {
        case 4:
            last = 0xD8;
            break;
        case 5:
            last = 0xDA;
            break;
        case 6:
            last = 0xDC;
            break;
        default:
            last = extra;
            if (D_800570EA != 0) {
                switch (course) {
                    case 2:
                        last = setup->unk4 + 0xDE;
                        break;
                    case 3:
                        last = setup->unk4 + 0xE1;
                        break;
                }
            }
            break;
    }
    File_Read(last, 0, &state->unkC[5], 1);
    File_Read(0xE4, 0, &state->unkC[4], 1);
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_8001D5C8);
#endif

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly. */
/* func_8001D8B4 - activate a menu entry. NEAR MATCH (same size, 45 instructions).
 * The only difference: the original loads &D_800570D2 into a3 at the very top and
 * stores through it (0(a3), 8(a3)). GCC folds both a local pointer and a static
 * inline helper's pointer parameter into direct %lo(sym) addressing.
 * Tried: local `dst` pointer, static inline helper. */
/* Activate menu entry `e` (if it is in use): copy its two values to the race
   setup, derive the setup's course slot, and return the entry's id (or -1) */
s32 func_8001D8B4(UnkD8B4 *e) {
    s16 *dst = D_800570D2;
    s16 a = e->unkA;
    s16 c = e->unkC;
    s32 ret = -1;

    if (e->active != 0) {
        e->unk4 = 1;
        ret = e->unk9;
        dst[0] = a;
        D_800570D4 = c;
        D_800570D6 = 0;
        D_800570D8 = 0;
        if (a < 5) {
            if ((s16)(c % 4) == 3) {
                dst[4] = c / 4 + 0x12;
            } else {
                dst[4] = c / 4 * 6;
            }
        } else {
            dst[4] = a + 0x10;
        }
    }
    return ret;
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_8001D8B4);
#endif

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly. */
/* func_8001D968 - load the next of 3 rotating race files. NEAR MATCH (75 vs 76).
 * Same problem as func_8001D8B4: the original keeps &D_800570C8 in s0 (set at the
 * very top) and stores through it at offsets 0 and 8, while the other setup
 * globals (CA, CC, CE) are addressed directly. GCC folds the pointer away.
 * Tried: local pointer, `register` pointer. */
/* Load the next of the 3 rotating race files: take its course/mode values into
   the race setup (and derive the course slot), then advance the rotation.
   Returns the rotation index used */
s16 func_8001D968(void) {
    s16 *setup = (s16 *)&D_800570C8;
    u8 *hdr;
    s16 a, c;
    s32 idx;

    if (func_8001E968(D_80047D5C[D_80047D68], (void **)&hdr, 0) > 0) {
        D_800570DC = hdr[9];
        a = *(s16 *)(hdr + 0xA);
        setup[0] = a;
        c = *(s16 *)(hdr + 0xC);
        D_800570CC = 0;
        D_800570CE = 0;
        D_800570CA = c;
        if (a < 5) {
            if ((s16)(c % 4) == 3) {
                setup[4] = c / 4 + 0x12;
            } else {
                setup[4] = c / 4 * 6;
            }
        } else {
            setup[4] = a + 0x10;
        }
    }
    idx = D_80047D68;
    D_80047D68 = (idx + 1) % 3;
    return idx;
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_8001D968);
#endif

s32 func_8001DA98(Unk12 *arg0, u32 arg1) {
    s32 result = -1;
    s32 i;

    for (i = 0; i < 3; i++, arg0++) {
        if (arg1 < arg0->unk0) {
            result = i;
            break;
        }
    }
    return result;
}

s32 func_8001DAD4(Unk12 *arg0, u32 arg1) {
    s32 result = -1;
    s32 i;

    for (i = 0; i < 3; i++, arg0++) {
        if (arg0->unk0 < arg1) {
            result = i;
            break;
        }
    }
    return result;
}

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly. */
/* Near-match draft (step 62). Needs POLY_F3/setPolyF3 (include/psyq.h) and the Mesh2D
   types (src/game.c). The original loads count, then first, after computing the group
   pointer, and walks the triangles with ONE pointer (offsets 0/2/4). GCC here makes a
   second pointer for tri->c. Also tried: an indexed tri[first + i], first in a local,
   and if + do-while. */

/* Draw triangle group `group` of a flat mesh at (x, y), scaled by scale/4096,
   semi-transparent in colour rgb (or the default), then set texture page 0x20 */
DR_TPAGE *func_8001DB10(u_long *ot, POLY_F3 *p, Mesh2D *mesh, s32 x, s32 y, s32 group, s32 scale, u8 *rgb) {
    Rgb4 def;
    MeshGroup *g;
    MeshTri *tri;
    MeshVert *verts;
    POLY_F3 *poly;
    s32 i;

    def = D_80011258;
    if (rgb == NULL) {
        rgb = def.c;
    }
    g = &mesh->groups[group];
    tri = (MeshTri *)((u8 *)mesh + mesh->tris);
    verts = (MeshVert *)((u8 *)mesh + mesh->verts);
    for (i = 0, tri += g->first; i < g->count; i++, tri++) {
        poly = p++;
        setPolyF3(poly);
        poly->x0 = x + ((verts[tri->a].x * scale) >> 12);
        poly->y0 = y + ((verts[tri->a].y * scale) >> 12);
        poly->x1 = x + ((verts[tri->b].x * scale) >> 12);
        poly->y1 = y + ((verts[tri->b].y * scale) >> 12);
        poly->x2 = x + ((verts[tri->c].x * scale) >> 12);
        poly->y2 = y + ((verts[tri->c].y * scale) >> 12);
        setRGB0(poly, rgb[0], rgb[1], rgb[2]);
        setSemiTrans(poly, 1);
        addPrim(ot, poly);
    }
    return func_80012B6C(ot, (DR_TPAGE *)p, 0x20);
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_8001DB10);
#endif

/* Draw a semi-transparent 16x16 cell at grid (col, row) of a menu */
DR_TPAGE *func_8001DD60(u_long *ot, TILE_16 *tile, s32 row, s32 col, u8 *rgb) {
    setTile16(tile);
    setXY0(tile, col * 16 + 120, (row + 1) * 22 + 60);
    setRGB0(tile, rgb[0], rgb[1], rgb[2]);
    setSemiTrans(tile, 1);
    addPrim(ot, tile);
    return func_80012B6C(ot, (DR_TPAGE *)(tile + 1), 0x20);
}

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly. */
/* func_8001DE20 - tiled background. NEAR MATCH (same size, 107 instructions; 44 diff words).
 * The original keeps ox in s6 and oy in fp for the whole function, hoists x - 32
 * into s7, and recomputes &tiles (addiu sp, 0x18) at every call. GCC here instead
 * hoists &tiles into s6 and reloads ox from the stack. Tried: index form, giv
 * counters cx/cy (worse), explicit x0 local (worse), casting the tile address. */
/* Draw the tiled background: a 4x5 grid of 64x48 tiles from x - 32, then a
   texture page, then a 2x5 grid at x = 224 from row y2, then another page */
DR_TPAGE *func_8001DE20(u_long *ot, SPRT *p, s32 x, s32 y2, s32 ox, s32 oy) {
    SpriteTile2 tiles;
    s32 row, col;
    s32 cx, cy;

    tiles = D_8001125C;
    for (row = 0; row < 5; row++) {
        for (col = 0; col < 4; col++) {
            p = func_80012950(ot, p, (x - 32) + col * 64 + ox, row * 48 + oy, &tiles.t[0].r, 0x80);
        }
    }
    p = (SPRT *)func_80012B6C(ot, (DR_TPAGE *)p, 0x16);
    for (row = 0; row < 5; row++) {
        for (col = 0; col < 2; col++) {
            p = func_80012950(ot, p, col * 64 + ox + 0xE0, (y2 + row * 48) + oy, &tiles.t[1].r, 0x80);
        }
    }
    return func_80012B6C(ot, (DR_TPAGE *)p, 0x16);
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_8001DE20);
#endif

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly. */
/* func_8001DFCC - framed panel (bevel lines + gradient fill + blend tpage).
 * NEAR MATCH: same size (274 instructions), same instruction order; only register
 * numbers differ. The original keeps w/h/e in s3/s1/s2 and the rest shifts from
 * there; here h lands in t9. Found while matching:
 *  - the gradient is diagonal: r0/r3 get rgb*alpha>>7, r1/r2 get rgb*alpha>>8, after
 *    a whole-word copy of rgb into r0 and r3, then setPolyG4;
 *  - the fill coordinates use updated w (+4) and h (+e*2+1);
 *  - the blend mode is a temporary, OR-ed after the GetGraphType test;
 *  - `p` stays live across GetGraphType and is the return value.
 * Tried: moving the w/h updates earlier. Needs LINE_F2/LINE_F4/POLY_G4 (psyq.h). */
/* Draw a framed panel of w x h at (x, y) with a border of e: bevel lines (shade
   from `alpha`), a vertical gradient fill from `rgb`, and a texture page that
   sets the blend mode (flags & 3; flags & 0x80 = semi-transparent fill) */
void *func_8001DFCC(u_long *ot, void *p, s32 x, s32 y, s32 w, s32 h, s32 e, u8 *rgb, u32 alpha, s32 flags) {
    LINE_F4 *l1;
    LINE_F4 *l2;
    LINE_F2 *l3;
    LINE_F2 *l4;
    POLY_G4 *g4;
    DR_TPAGE *tp;
    u32 mode;

    l1 = p;
    p = l1 + 1;
    l2 = p;
    p = l2 + 1;
    l3 = p;
    p = l3 + 1;
    l4 = p;
    p = l4 + 1;
    setLineF4(l1);
    setLineF4(l2);
    setLineF2(l3);
    setLineF2(l4);
    l1->x0 = l1->x1 = l3->x0 = x - 4;
    l1->x2 = l2->x0 = l3->x1 = l1->x1 + 2;
    l1->y2 = l1->y3 = l4->y0 = y - e;
    l1->y1 = l2->y3 = l4->y1 = y - e + 2;
    l2->x2 = l2->x3 = l4->x1 = x + w + 4;
    l1->x3 = l2->x1 = l4->x0 = x + w + 2;
    l2->y0 = l2->y1 = l3->y1 = y + h + e;
    l1->y0 = l2->y2 = l3->y0 = l2->y1 - 2;
    l1->r0 = l1->g0 = l1->b0 = alpha * 0xFF >> 7;
    l2->r0 = l2->g0 = l2->b0 = alpha * 5 >> 2;
    l3->r0 = l3->g0 = l3->b0 = alpha * 13 >> 3;
    l4->r0 = l4->g0 = l4->b0 = alpha * 13 >> 3;
    addPrim(ot, l3);
    addPrim(ot, l4);
    addPrim(ot, l1);
    addPrim(ot, l2);

    g4 = p;
    p = g4 + 1;
    w += 4;
    h += e * 2 + 1;
    y -= e;
    g4->x0 = x - 3;
    g4->y0 = y + 1;
    g4->x1 = x + w;
    g4->y1 = y + 1;
    g4->x2 = x - 3;
    g4->y2 = y + h;
    g4->x3 = x + w;
    g4->y3 = y + h;
    *(u32 *)&g4->r0 = *(u32 *)&g4->r3 = *(u32 *)rgb;
    g4->r0 = g4->r3 = rgb[0] * alpha >> 7;
    g4->g0 = g4->g3 = rgb[1] * alpha >> 7;
    g4->b0 = g4->b3 = rgb[2] * alpha >> 7;
    g4->r1 = g4->r2 = rgb[0] * alpha >> 8;
    g4->g1 = g4->g2 = rgb[1] * alpha >> 8;
    g4->b1 = g4->b2 = rgb[2] * alpha >> 8;
    setPolyG4(g4);
    if (flags & 0x80) {
        setSemiTrans(g4, 1);
    }
    addPrim(ot, g4);

    tp = p;
    p = tp + 1;
    setlen(tp, 1);
    mode = (GetGraphType() == 1 || GetGraphType() == 2) ? 0xE1000800 : 0xE1000200;
    tp->code[0] = ((flags & 3) << 5) | mode;
    addPrim(ot, tp);
    return p;
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_8001DFCC);
#endif

void func_8001E414(void) {
    s32 i;

    D_80058000 = 0;
    for (i = 0; i < 2; i++) {
        D_80058004[i].unk0 = 0;
        D_80058004[i].unk4 = 0;
        D_80058004[i].unk8 = 0;
        D_80058004[i].unkC = 0;
    }
}

/* Count an event: per-player total, plus counter `kind` (0-3) of entry `idx` */
void func_8001E468(s32 player, s32 kind, s32 idx) {
    Unk16 *t;

    if (player == 0) {
        t = D_80057FE0;
        D_80057FDC++;
    } else {
        t = D_80058004;
        D_80058000++;
    }
    if (idx >= 0) {
        switch (kind) {
            case 0:
                t[idx].unk0++;
                break;
            case 1:
                t[idx].unk4++;
                break;
            case 2:
                t[idx].unk8++;
                break;
            case 3:
                t[idx].unkC++;
                break;
        }
    }
}

void func_8001E560(char *str, s32 arg1) {
    s32 i;

    for (i = 0; i < 256; i++, str++) {
        D_80058D10[i] = *str;
        if (*str == 0) {
            break;
        }
    }
    D_80058C40 = arg1;
    D_8005AB54 = 0;
}

/* Debug: save a 320x240 screenshot as <D_80058D10>NNN.bmp (up to 1000) */
s32 func_8001E5AC(s32 y) {
    char name[256];
    s32 n;
    char *src;
    char *dst;

    if ((u32)D_8005AB54 >= 1000) {
        return 1;
    }
    src = D_80058D10;
    dst = name;
    while (*src != 0) {
        *dst++ = *src++;
    }
    n = D_8005AB54;
    dst[3] = '.';
    dst[4] = 'b';
    dst[7] = 0;
    dst[5] = 'm';
    dst[6] = 'p';
    dst[2] = n % 10 + '0';
    dst[1] = n / 10 % 10 + '0';
    dst[0] = n / 10 / 10 + '0';
    DrawSync(0);
    func_8001E6F4(name, 0, y << 8, 320, 240, (u8 *)D_80058C40);
    D_8005AB54++;
    return 0;
}

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly.
   Near match (116 vs 115 instructions): in the pixel loop GCC walks the output
   row with two pointers (dst and dst + 1), the original with one. */
/* BMP file header as func_8001E6F4 builds it, 2 bytes into its buffer so the
   32-bit fields are aligned */
typedef struct {
    u16 pad;
    u8 b, m;
    u32 size;
    u16 res1, res2;
    u32 offset;
    u32 hsize;
    s32 w, h;
    u16 planes, bpp;
    u32 comp, isize, xres, yres, ncol, nimp;
} BmpFile;

/* one 24-bit BMP pixel */
typedef struct {
    u8 b, g, r;
} Bgr;

/* Debug screenshot: save the VRAM area (x, y, w, h) as a 24-bit BMP file `name`
   on the development PC (PsyQ PC link). `buf` is work memory: the header, then
   one VRAM row at buf and the converted row at buf + 0x800 */
s32 func_8001E6F4(char *name, s32 x, s32 y, s32 w, s32 h, u8 *buf) {
    BmpFile *bmp;
    RECT r;
    s32 fd;
    s32 i;
    s32 j;
    u16 *line;
    Bgr *out;
    u16 *src;
    Bgr *dst;

    bmp = (BmpFile *)buf;
    fd = PCcreat(name, 1);
    if (fd < 0) {
        return -1;
    }
    bmp->b = 'B';
    bmp->m = 'M';
    bmp->offset = 0x36;
    bmp->hsize = 0x28;
    bmp->res1 = 0;
    bmp->res2 = 0;
    bmp->w = w;
    bmp->h = h;
    bmp->planes = 1;
    bmp->bpp = 24;
    bmp->comp = 0;
    bmp->isize = 0;
    bmp->xres = 0;
    bmp->yres = 0;
    bmp->ncol = 0;
    bmp->nimp = 0;
    bmp->size = w * (h * 3) + 0x36;
    func_80044860(fd, &bmp->b, 0x36);
    r.x = x;
    r.w = w;
    r.h = 1;
    line = (u16 *)buf;
    DrawSync(0);
    out = (Bgr *)((u8 *)line + 0x800);
    for (i = h - 1; i >= 0; i--) {
        r.y = y + i;
        StoreImage(&r, (u_long *)buf);
        DrawSync(0);
        dst = out;
        src = line;
        for (j = 0; j < w; j++) {
            dst->r = (*src << 3) & ~7;
            dst->g = (*src >> 2) & 0xF8;
            dst->b = (*src >> 7) & 0xF8;
            src++;
            dst++;
        }
        func_80044860(fd, out, w * 3);
    }
    PCclose(fd);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_8001E6F4);
#endif

void func_8001E8C0(void) {
    CdInit();
}

/* Read a whole file from the CD into buf; returns its size, or -1 */
s32 func_8001E8E0(char *name, u_long *buf) {
    CdlFILE file;
    u_char result[8];

    if (CdSearchFile(&file, name) == 0) {
        return -1;
    }
    do {
        while (CdControlB(CdlSetloc, (u_char *)&file.pos, 0) == 0) {
        }
        CdRead((file.size + 0x7FF) >> 11, buf, CdlModeSpeed);
    } while (CdReadSync(0, result) != 0);
    return file.size;
}

/* Load a whole CD file into a new heap block (from the back if `high`).
 * Returns the file size, or -1. */
s32 func_8001E968(char *name, void **out, s32 high) {
    CdlFILE file;
    u_char result[8];
    s32 size;
    void *buf;

    if (CdSearchFile(&file, name) == 0) {
        return -1;
    }
    size = (file.size + 0x7FF) & ~0x7FF;
    if (high) {
        buf = func_8001F28C(size);
    } else {
        buf = func_8001F1A0(size);
    }
    *out = buf;
    if (buf == NULL) {
        return -1;
    }
    do {
        while (CdControlB(CdlSetloc, (u_char *)&file.pos, 0) == 0) {
        }
        CdRead(size / 2048, buf, CdlModeSpeed);
    } while (CdReadSync(0, result) != 0);
    func_8001F4A8(buf, file.size);
    return file.size;
}

/* Read `count` sectors of file `name` starting `offset` sectors in.
 * buf == NULL: allocate it. Returns buf, or 0. */
void *func_8001EA54(char *name, void *buf, s32 offset, s32 count) {
    CdlFILE file;
    u_char result[8];
    CdlLOC loc;
    void *dest;

    if (buf == NULL) {
        dest = func_8001F1A0(count << 11);
        if (dest == NULL) {
            return NULL;
        }
    } else {
        dest = buf;
    }
    if (CdSearchFile(&file, name) == 0) {
        return NULL;
    }
    CdIntToPos(CdPosToInt(&file.pos) + offset, &loc);
    do {
        while (CdControlB(CdlSetloc, (u_char *)&loc, 0) == 0) {
        }
        CdRead(count, dest, CdlModeSpeed);
    } while (CdReadSync(0, result) != 0);
    return dest;
}

/* Load file `name` into the heap, process it with func_8001EEE0, then free it */
s32 func_8001EB28(char *name) {
    void *buf;
    s32 ret;

    if (func_8001E968(name, &buf, 0) < 0) {
        return -1;
    }
    ret = func_8001EEE0(buf);
    DrawSync(0);
    func_8001F378(buf);
    if (ret == 0) {
        return -1;
    }
    return ret;
}

/* Set up the 2D sprite state for a texture at VRAM (x, y) with CLUT at
   (cx, cy): u/v offset, CLUT id, neutral colour, 320x240, texture page */
void func_8001EB94(s32 x, s32 y, s32 cx, s32 cy) {
    D_8005AB28 = (x % 64) * 4;
    D_8005AB30 = y % 256;
    D_80058F68 = (cy << 6) | ((cx >> 4) & 0x3F);
    D_8005A7B0 = ((y & 0x100) >> 4) | ((x & 0x3C0) >> 6);
    D_8005AB20 = D_8005AB21 = D_8005AB22 = 0x80;
    D_80058B14 = 320;
    D_80058B16 = 240;
    D_8005802C = 0;
}

void func_8001EC50(s32 arg0, s32 arg1) {
    D_80058B14 = arg0;
    D_80058B16 = arg1;
}

void func_8001EC68(s32 arg0) {
    D_8005802C = arg0;
}

/* Upload a TIM image to VRAM at the places stored in it: the palette (if the
   flags have bit 3) and then the pixels. Returns 2 if a palette was loaded, plus
   1 for the pixels */
s32 func_8001EC78(u16 *p) {
    RECT r;
    s32 n;
    u32 flags;

    n = 0;
    p += 2;
    flags = *(u32 *)p;
    p += 2;
    if (flags & 8) {
        p += 2;
        r.x = *p++;
        r.y = *p++;
        r.w = *p++;
        r.h = *p++;
        LoadImage(&r, (u_long *)p);
        n = 2;
        p += r.h * r.w;
    }
    p += 2;
    r.x = *p++;
    r.y = *p++;
    r.w = *p++;
    r.h = *p++;
    if (r.w > 0 && r.h > 0) {
        LoadImage(&r, (u_long *)p);
        n++;
    }
    return n;
}

/* Like func_8001EC78, but the palette goes to (cx, cy) and the pixels to (x, y);
   a negative coordinate keeps the one stored in the TIM */
s32 func_8001ED74(u16 *p, s32 cx, s32 cy, s32 x, s32 y) {
    RECT r;
    s32 n;
    u32 flags;

    n = 0;
    p += 2;
    flags = *(u32 *)p;
    p += 2;
    if (flags & 8) {
        p += 2;
        r.x = *p++;
        r.y = *p++;
        r.w = *p++;
        r.h = *p++;
        r.x = (cx >= 0) ? cx : r.x;
        r.y = (cy >= 0) ? cy : r.y;
        LoadImage(&r, (u_long *)p);
        n += 2;
        p += r.h * r.w;
    }
    p += 2;
    r.x = *p++;
    r.y = *p++;
    r.w = *p++;
    r.h = *p++;
    r.x = (x >= 0) ? x : r.x;
    r.y = (y >= 0) ? y : r.y;
    if (r.w > 0 && r.h > 0) {
        LoadImage(&r, (u_long *)p);
        n++;
    }
    return n;
}

/* Upload a packed image: a 4-byte header, two rectangles, then their pixels;
   an empty rectangle is skipped. Returns 2 + 1 as func_8001EC78, or -1 if neither */
s32 func_8001EEE0(u16 *p) {
    RECT r[2];
    s32 n;

    n = 0;
    p += 2;
    r[0].x = *p++;
    r[0].y = *p++;
    r[0].w = *p++;
    r[0].h = *p++;
    r[1].x = *p++;
    r[1].y = *p++;
    r[1].w = *p++;
    r[1].h = *p++;
    if (r[0].w > 0 && r[0].h > 0) {
        LoadImage(&r[0], (u_long *)p);
        n = 2;
        p += r[0].w * r[0].h;
    }
    if (r[1].w > 0 && r[1].h > 0) {
        LoadImage(&r[1], (u_long *)p);
        n++;
    }
    if (n == 0) {
        return -1;
    }
    return n;
}

/* Like func_8001EEE0, with the first rectangle moved to (x, y) and the second
   to (cx, cy); a negative coordinate keeps the stored one */
s32 func_8001EFE4(u16 *p, s32 x, s32 y, s32 cx, s32 cy) {
    RECT r[2];
    s32 n;

    n = 0;
    p += 2;
    r[0].x = *p++;
    r[0].y = *p++;
    r[0].w = *p++;
    r[0].h = *p++;
    r[1].x = *p++;
    r[1].y = *p++;
    r[1].w = *p++;
    r[1].h = *p++;
    r[0].x = (x >= 0) ? x : r[0].x;
    r[0].y = (y >= 0) ? y : r[0].y;
    r[1].x = (cx >= 0) ? cx : r[1].x;
    r[1].y = (cy >= 0) ? cy : r[1].y;
    if (r[0].w > 0 && r[0].h > 0) {
        LoadImage(&r[0], (u_long *)p);
        n += 2;
        p += r[0].w * r[0].h;
    }
    if (r[1].w > 0 && r[1].h > 0) {
        LoadImage(&r[1], (u_long *)p);
        n++;
    }
    if (n == 0) {
        return -1;
    }
    return n;
}

/* Set up the heap between start and end (16-byte aligned) */
void func_8001F150(s32 start, s32 end) {
    HeapBlock *block;

    start += 15;
    start &= ~15;
    end &= ~15;
    D_8005A7C0 = end;
    D_8005AB1C = (HeapBlock *)start;
    D_80058F7C = (HeapBlock *)start;
    block = (HeapBlock *)start;
    block->prev = NULL;
    block->next = NULL;
    block->size = end - start - 16;
    block->used = 0;
    D_80058C14 = 0;
}

/* the out-of-memory trap: `break 1, 7` on the PS1 (maspsx turns break N into
   break N>>10, N&0x3FF), a crash with a call trace on the PC */
#ifdef __mips__
#define HEAP_TRAP() __asm__ volatile("break 0x407")
#else
#define HEAP_TRAP() __builtin_trap()
#endif

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly. */
/* func_8001F1A0 - heap alloc from the front. NEAR MATCH (56 vs 59 instructions).
 * The out-of-memory trap is `break 1, 7`: maspsx turns `break N` into
 * `break N>>10, N&0x3FF`, so write it as __asm__ volatile("break 0x407").
 * The loop must stay a goto loop (unrotated). Left: the original reloads
 * b->size after the search, while this version keeps it in v1 from the loop test.
 * Tried: for(;;) with break and while(...): both get rotated. */
/* Heap alloc from the front: first free block big enough, split off the rest.
   Out of memory hits a debug trap and returns NULL */
void *func_8001F1A0(u32 size) {
    HeapBlock *b;
    HeapBlock *n;

    b = D_80058F7C;
    size = (size + 15) & ~15;
loop:
    if (b->used != 0 || b->size < size) {
        n = b->next;
        if (n == NULL) {
            goto oom;
        }
        b = n;
        goto loop;
    }
    if (size + 0x10 < b->size) {
        n = (HeapBlock *)((u8 *)b + size + 0x10);
        n->prev = b;
        n->next = b->next;
        n->used = 0;
        n->size = b->size - size - 0x10;
        b->next = n;
        b->size = size;
        if (n->next == NULL) {
            D_8005AB1C = n;
        } else {
            n->next->prev = n;
        }
    }
    b->used = 1;
    D_80058C14++;
    return b + 1;
oom:
    HEAP_TRAP(); /* out of memory */
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_8001F1A0);
#endif

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly. */
/* func_8001F28C - heap alloc from the back. NEAR MATCH (58 vs 59 instructions).
 * Same problem as func_8001F1A0: the original reloads b->size after the search
 * loop, while GCC reuses the value from the loop test. The original also puts the
 * out-of-memory block between the "last block" and "else" branches.
 * Needs the u32 prototype; break 1,7 is written as break 0x407. */
/* Heap alloc from the back: walk from the last block towards the first and take
   the first free block that fits, splitting off its tail end */
void *func_8001F28C(s32 size) {
    HeapBlock *b;
    HeapBlock *n;

    b = D_8005AB1C;
    size = (size + 15) & ~15;
loop:
    if (b->used != 0 || b->size < size) {
        n = b->prev;
        if (n == NULL) {
            goto oom;
        }
        b = n;
        goto loop;
    }
    if (size + 0x10 < b->size) {
        n = b;
        b = (HeapBlock *)((u8 *)b + (b->size - size));
        b->prev = n;
        b->size = size;
        b->next = n->next;
        n->next = b;
        n->used = 0;
        n->size = n->size - size - 0x10;
        if (b->next == NULL) {
            D_8005AB1C = b;
        } else {
            b->next->prev = b;
        }
    }
    b->used = 1;
    D_80058C14++;
    return b + 1;
oom:
    HEAP_TRAP(); /* out of memory */
    return NULL;
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_8001F28C);
#endif

/* Heap free: mark the block unused and merge it with free neighbours */
s32 func_8001F378(void *ptr) {
    HeapBlock *b;
    HeapBlock *prev;
    HeapBlock *next;

    if (ptr == NULL) {
        return -1;
    }
    prev = ((HeapBlock *)ptr)[-1].prev;
    next = ((HeapBlock *)ptr)[-1].next;
    b = (HeapBlock *)ptr - 1;
    if (prev != NULL && prev->used == 0) {
        if (next != NULL && next->used == 0) {
            prev->next = next->next;
            prev->size += 0x20 + (b->size + next->size);
            if (next->next != NULL) {
                next->next->prev = prev;
            } else {
                D_8005AB1C = prev;
            }
        } else {
            prev->next = next;
            prev->size += 0x10 + b->size;
            if (next != NULL) {
                next->prev = prev;
            } else {
                D_8005AB1C = prev;
            }
        }
        prev->used = 0;
    } else {
        if (next != NULL && next->used == 0) {
            b->next = next->next;
            b->size += 0x10 + next->size;
            if (next->next != NULL) {
                next->next->prev = b;
            } else {
                D_8005AB1C = b;
            }
        }
        b->used = 0;
    }
    D_80058C14--;
    return 0;
}

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly.
   Near match (76 vs 77 instructions): the original computes the return value
   b + 1 from b (t1 + 0x10) instead of reusing ptr, and stores n->used later. */
/* Heap resize in place: shrink the block, or grow it into the free block after
   it. Returns ptr, or NULL if the block is free or there is no room. (Like the
   original, it does not fix the following block's `prev` link.) */
void *func_8001F4A8(void *ptr, u32 size) {
    HeapBlock *b;
    HeapBlock *next;
    HeapBlock *n;
    HeapBlock t;
    u32 asize;

    asize = (size + 15) & ~15;
    next = ((HeapBlock *)ptr)[-1].next;
    b = (HeapBlock *)ptr - 1;
    if (b->used == 0) {
        return NULL;
    }
    if (size == b->size) {
        return ptr;
    }
    if (next == NULL || next->used == 1) {
        if (b->size < size) {
            return NULL;
        }
        n = (HeapBlock *)((u8 *)b + asize) + 1;
        n->prev = b;
        n->next = b->next;
        n->used = 0;
        n->size = b->size - asize - 0x10;
        b->next = n;
        b->size = asize;
        if (n->next == NULL) {
            D_8005AB1C = n;
        }
        return b + 1;
    }
    t = *next;
    t.size = b->size + (t.size + 0x10);
    if (t.size < asize) {
        return NULL;
    }
    n = (HeapBlock *)((u8 *)b + asize) + 1;
    n->prev = b;
    n->next = t.next;
    n->used = 0;
    n->size = t.size - asize - 0x10;
    b->next = n;
    b->size = asize;
    return b + 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/game", func_8001F4A8);
#endif

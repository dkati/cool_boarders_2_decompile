#include "common.h"
#include "psyq.h"

/* One entry per disc file, filled by File_InitTable (see docs/overlays.md) */
typedef struct {
    u32 pos;     /* CdlLOC, copied as one word */
    u32 size;
} FileEntry;

extern FileEntry g_FileTable[];

/* Shared state passed from main() to every overlay entry */
typedef struct {
    s32 mode;    /* overlay/mode to run next (see docs/overlays.md) */
    s32 unk4;
    s32 unk8;
    s32 unkC[13];
} GameState;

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
extern void *func_80012C30(u_long *ot, void *p, RECT *font, s32 clut, s32 x, s32 y, char *text, u8 *rgb, s32 flag);
typedef struct { u8 c[8]; } RgbPair; /* two 4-byte colours */
extern RECT D_80010250;
extern RgbPair D_80010258;
extern char D_80010260[], D_80010270[], D_80010280[], D_800102A4[];
extern char D_800102B4[], D_800102C4[], D_800102D4[];
extern s32 func_80013C70(void);
extern void func_8001EC78(void *data); /* upload image data */
extern void func_80013FB8(s32 slot);
extern void *func_8001579C(void); /* load a random loading screen */
extern void func_8001EFE4(void *data, s32 x, s32 y, s32 a3, s32 a4); /* image upload */
extern s16 D_8004534C;
extern u32 func_8001B320(s32 port, u8 *info); /* read pad */
extern s32 func_8001F378(void *ptr);
extern s32 func_8003D714(s32, s32, s32);
extern void func_8001C6EC(GameState *state);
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
extern void func_800143E0(s32, void *);
extern void func_800178AC(void);
extern void func_8001BF08(void);
extern void func_8003D10C(void);
extern s32 func_8001E968(char *name, void **out, s32 high);
extern s32 func_8001EEE0(u32 *img);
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
extern s32 func_80019920(char *name, u8 *buf, u32 slot, s16 kind);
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
extern s16 D_800570C8[];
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

INCLUDE_ASM("asm/nonmatchings/game", func_80012C30);

INCLUDE_ASM("asm/nonmatchings/game", func_80012EA0);

INCLUDE_ASM("asm/nonmatchings/game", func_800130F0);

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

INCLUDE_ASM("asm/nonmatchings/game", func_80013654);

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

INCLUDE_ASM("asm/nonmatchings/game", func_800139C4);

INCLUDE_ASM("asm/nonmatchings/game", func_80013A20);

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

INCLUDE_ASM("asm/nonmatchings/game", func_800140A0);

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

INCLUDE_ASM("asm/nonmatchings/game", func_800143E0);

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

INCLUDE_ASM("asm/nonmatchings/game", func_8001514C);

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

INCLUDE_ASM("asm/nonmatchings/game", func_80015814);

INCLUDE_ASM("asm/nonmatchings/game", func_80015948);

INCLUDE_ASM("asm/nonmatchings/game", func_80015B70);

INCLUDE_ASM("asm/nonmatchings/game", func_80015C8C);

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

INCLUDE_ASM("asm/nonmatchings/game", func_80015EC8);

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

INCLUDE_ASM("asm/nonmatchings/game", func_80016010);

s16 func_80016220(void) {
    if (D_80050568 == 0 && D_80047CF4 != 0) {
        func_8001F378((void *)D_80047CF4);
        D_80047CF4 = 0;
    }
    return D_80050568;
}

INCLUDE_ASM("asm/nonmatchings/game", func_80016278);

INCLUDE_ASM("asm/nonmatchings/game", func_80016354);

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

INCLUDE_ASM("asm/nonmatchings/game", func_80016748);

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

INCLUDE_ASM("asm/nonmatchings/game", func_80016860);

INCLUDE_ASM("asm/nonmatchings/game", func_80016928);

INCLUDE_ASM("asm/nonmatchings/game", func_80016A24);

INCLUDE_ASM("asm/nonmatchings/game", func_80016AEC);

INCLUDE_ASM("asm/nonmatchings/game", func_80016EE4);

void func_80017044(s32 index) {
    CdControlF(CdlSeekP, (u_char *)&D_80050570[index]);
}

INCLUDE_ASM("asm/nonmatchings/game", func_80017074);

void func_8001728C(void) {
    CdControlF(CdlPause, 0);
    D_80050680 = 0;
}

INCLUDE_ASM("asm/nonmatchings/game", func_800172B8);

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

INCLUDE_ASM("asm/nonmatchings/game", func_80017470);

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

INCLUDE_ASM("asm/nonmatchings/game", func_80017CFC);

INCLUDE_ASM("asm/nonmatchings/game", func_80017DE8);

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

void func_80018230(void) {
    D_80047D10 = 1;
    D_80047D14 = 0;
    func_80018808();
}

void func_80018264(void) {
    D_80047D10 = 0;
    D_80047D14 = 0;
}

INCLUDE_ASM("asm/nonmatchings/game", func_8001827C);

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
    D_800570C8[0] = *(u16 *)(body + 6);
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

INCLUDE_ASM("asm/nonmatchings/game", func_80019920);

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

INCLUDE_ASM("asm/nonmatchings/game", func_8001A6B8);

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

INCLUDE_ASM("asm/nonmatchings/game", func_8001AFD0);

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

INCLUDE_ASM("asm/nonmatchings/game", func_8001B228);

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
    File_Read(a.v[D_800570C8[0]], 0, &state->unkC[0], 1);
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

void func_8001C67C(GameState *state) {
    s32 i;

    if (D_800570E0 == 6) {
        D_800570C8[0] = 0;
        D_800570CA = 0;
        D_800570CC = 0;
        D_800570CE = 0;
        D_800570D0 = 0;
    }
    for (i = 15; i >= 0; i--) {
        ((s32 *)state)[i] = 0;
    }
    func_8001C6EC(state);
}

INCLUDE_ASM("asm/nonmatchings/game", func_8001C6EC);

INCLUDE_ASM("asm/nonmatchings/game", func_8001CC14);

INCLUDE_ASM("asm/nonmatchings/game", func_8001D0EC);

INCLUDE_ASM("asm/nonmatchings/game", func_8001D5C8);

INCLUDE_ASM("asm/nonmatchings/game", func_8001D8B4);

INCLUDE_ASM("asm/nonmatchings/game", func_8001D968);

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

INCLUDE_ASM("asm/nonmatchings/game", func_8001DB10);

/* Draw a semi-transparent 16x16 cell at grid (col, row) of a menu */
void func_8001DD60(u_long *ot, TILE_16 *tile, s32 row, s32 col, u8 *rgb) {
    setTile16(tile);
    setXY0(tile, col * 16 + 120, (row + 1) * 22 + 60);
    setRGB0(tile, rgb[0], rgb[1], rgb[2]);
    setSemiTrans(tile, 1);
    addPrim(ot, tile);
    func_80012B6C(ot, (DR_TPAGE *)(tile + 1), 0x20);
}

INCLUDE_ASM("asm/nonmatchings/game", func_8001DE20);

INCLUDE_ASM("asm/nonmatchings/game", func_8001DFCC);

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

INCLUDE_ASM("asm/nonmatchings/game", func_8001E6F4);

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

INCLUDE_ASM("asm/nonmatchings/game", func_8001EC78);

INCLUDE_ASM("asm/nonmatchings/game", func_8001ED74);

INCLUDE_ASM("asm/nonmatchings/game", func_8001EEE0);

INCLUDE_ASM("asm/nonmatchings/game", func_8001EFE4);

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

INCLUDE_ASM("asm/nonmatchings/game", func_8001F1A0);

INCLUDE_ASM("asm/nonmatchings/game", func_8001F28C);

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

INCLUDE_ASM("asm/nonmatchings/game", func_8001F4A8);

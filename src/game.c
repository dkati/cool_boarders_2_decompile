#include "common.h"
#include "psyq.h"

/* One entry per disc file, filled by File_InitTable (see docs/overlays.md) */
typedef struct {
    u32 pos;     /* CdlLOC, copied as one word */
    u32 size;
} FileEntry;

extern FileEntry g_FileTable[];

#include "game.h"

/* 12-byte record searched by Records_FindTimePlace / Records_FindPointsPlace (3 entries) */
typedef struct {
    u32 value;
    s32 name;
    s32 board;
} RankEntry;

/* Texture page coordinates of a 16x16 sprite (Draw_Sprite16) */
typedef struct {
    u8 u;
    u8 v;
    u16 clut;
} SpriteUV;

/* Source rectangle of a free-size sprite (Draw_Sprite) */
typedef struct {
    u8 u;
    u8 v;
    u16 w;
    u16 h;
    u16 clut;
} SpriteRect;

/* One queued file read, 20 of them at g_FileQueue (File_Read) */
typedef struct {
    void *cur;     /* where the next sector goes */
    void *dest;
    void *arg2;    /* where to put dest, 4 bytes (FROM32), or NULL */
    s32 flags;     /* 0 = free slot */
    s32 index;     /* file number in g_FileTable */
    s32 size;
    s32 lba;       /* start sector */
    s32 remaining; /* bytes left */
} FileRequest;

/* One of the two display buffers (Screen_InitBuffers) */
typedef struct {
    DRAWENV draw;
    DISPENV disp;
    u_long *ot;  /* drawing table */
    void *pk;    /* memory for what is drawn */
    void *cur;   /* the next free place in it */
} DisplayBuffer;

/* Image with a 256-colour palette and 8-bit pixels (BoardSave_Pack) */
typedef struct {
    u8 head[0x10];
    u16 clut[256];
    u8 pixels[0x2000];
} Image8;

/* Heap block header (16 bytes, 32 on the PC); the block's data follows it */
typedef struct HeapBlock {
    struct HeapBlock *prev;
    struct HeapBlock *next;
    u32 size; /* data bytes, multiple of 16 */
    s32 used;
#ifdef PORT
    s32 pad[2]; /* the data behind it begins at a multiple of 16 */
#endif
} HeapBlock;
#define HEAP_HEAD ((s32)sizeof(HeapBlock))

/* Memory card file name, copied by value (char array, so unaligned copy) */
typedef struct {
    char s[24];
} CardName;

/* 0x22-byte record, 2 of them at g_PadSent (Pad_StopShake) */
typedef struct {
    u8 on;
    u8 kind;
    u8 motor;    /* 1 = shake */
    u8 pad3[0x1F];
} PadSent;

extern s32 Save_Write(void);
/* Memory card save header pieces */
typedef struct { u8 b[0x41]; } CardTitle;
typedef struct { u8 b[0x20]; } CardClut;
typedef struct { u8 b[0x180]; } CardIcon;
extern CardTitle g_BoardSaveTitle;
extern CardClut g_BoardSavePalette;
extern CardIcon g_BoardSaveIcon;
extern u8 g_BoardSaveMagic[];
extern CardTitle g_MainSaveTitle;
extern CardClut g_MainSavePalette;
extern CardIcon g_MainSaveIcon;
extern s32 Card_MakeHeader(u8 *buf, s32 type, s32 frames, u8 *clut, u8 *icon, u8 *title);
extern TILE *Screen_DrawBlack(u_long *ot, TILE *tile);
/* Draw string `text` at (x, y) with font cells from `font` (Draw_Text) */
extern void *Draw_Text(u_long *ot, void *p, RECT *font, s32 clut, s32 x, s32 y, char *text, u8 *rgb, u16 flag);
typedef struct { u8 c[8]; } RgbPair; /* two 4-byte colours */
extern RECT g_AutoSaveFont;
extern RgbPair g_AutoSaveColors;
extern char g_TextSaving[], g_TextNoCard[], g_TextOtherCard[], g_TextWriteError[];
extern char g_TextDidNotSave[], g_TextAutoSaveOff[], g_TextSaved[];
extern s32 File_UpdateQueue(void);
extern s32 Image_LoadTim(u16 *tim); /* upload a TIM image */
extern void File_StartRead(s32 slot);
extern void *LoadScreen_ShowRandom(void); /* load a random loading screen */
extern s32 Image_LoadAt(u16 *img, s32 x, s32 y, s32 cx, s32 cy); /* image upload at given places */
extern s16 g_DrawBuffer;
extern u32 Pad_Read(s32 port, u8 *info); /* read pad */
extern s32 Heap_Free(void *ptr);
extern s32 Comb_Control(s32, s32, s32);
extern s32 State_SetUpRace(GameState *state, s32 arg1);
extern void Link_Shut(void);
extern void __main(void);
extern void LoadingScreen_Show(s32 type);
extern void Card_Init(void);
extern s32 Overlay_Load(s32 mode, s32 arg1);
typedef struct OverlayTable { s32 v[14]; } OverlayTable;
extern OverlayTable g_OverlayFileIds; /* File_Read index per game mode */
extern OverlayTable g_OverlayEnds;    /* end of each overlay = start of free heap */
extern void *g_OverlayLoadAddr;
extern s32 ChampSave_Unpack(u8 *data, u8 *out);
extern void Heap_Init(s32 start, s32 end);
extern u8 g_MainSaveFile3[]; /* "bu00:BASCUS-94358SAVE0" */
extern u8 g_MainSaveFile2[]; /* the same name */
extern char *g_DemoFiles[3];
extern s32 g_NextDemo;
extern DRAWENV g_GsDrawEnv, g_KeptDrawEnv;
extern DISPENV g_GsDispEnv, g_KeptDispEnv;
extern RECT g_GsClip, g_KeptClip;
extern s16 g_KeptBufferX1, g_KeptBufferX2, g_KeptBufferY1, g_KeptBufferY2;
extern s32 Save_Unpack(u8 *data, u8 *out);
extern s32 Link_OpenAsLeader(s32 tries);
extern s32 Link_OpenAsFollower(void);
extern u8 g_LinkSendEnd[]; /* last byte of the 8-byte link cable send buffer */
extern u8 g_LinkReceived[8]; /* link cable receive buffer */
#define LINK_SEND (AROUND(g_LinkSendEnd) - 7)
extern s32 Overlay_Main(GameState *state); /* entry point of the loaded overlay */
#ifdef PORT
extern s32 port_run_overlay(GameState *state); /* the same in port/vars.c */
extern s32 port_state_loading(void); /* port/state.c */
extern s32 port_state_race(GameState *state);
/* port/rivals.c: the rival (4 to 6) whom a player has chosen, 0 = none */
extern s32 port_rival(s32 player);
extern void port_rival_set(s32 player, s32 rival);
extern s32 port_other_board(s32 player); /* port/killing_session.c: his board is one of the other disc */
extern void port_other_board_set(s32 player, s32 on);
extern s32 port_rival_look(s32 who);
#endif
extern void System_Init(void);
extern void Sound_Init(void);
extern void Music_FindTunes(void);
extern void Link_Init(void);
extern s32 State_GoInit(GameState *state, s32 arg1);
extern void Screen_KeepSettings(void);
extern void Pad_ClearShake(void);
extern void Pad_StopShake(void);
extern void Screen_RestoreSettings(void);
extern void Program_End(void);
extern void *Heap_Alloc(u32 size); /* heap alloc */
extern void *Heap_AllocHigh(s32 size);
extern void *Heap_Resize(void *ptr, u32 size);
extern s32 Save_CheckHeader(u8 *data);
extern void Pad_Init(void);
extern void InitGeom(void);
extern void File_InitCd(void);
extern void File_OnSector(u8 intr, u8 *result); /* CD ready callback */
extern s16 BoardSave_ReadKind(s32 slot);
extern void AddCOMB(void);
extern s32 Link_CountDown(s32 which);
extern DR_TPAGE *Draw_TexturePage(u_long *ot, DR_TPAGE *p, s32 tpage);
extern void Card_OpenEvents(s32 *events);
extern s32 Card_Check(s32 *events);
extern s32 Card_CheckFormat(s32 *events);
extern s32 GhostSave_ReadInfo(s32 slot, u8 *buf);
extern void LoadingScreen_ShowPicture(void);
extern void LoadingScreen_Wait(void);
extern void LoadingScreen_ShowRound(s32 mode, s32 *info);
extern void Card_Stop(void);
extern void Link_Close(void);
extern void DelCOMB(void);
extern s32 File_Load(char *name, void **out, s32 high);
extern s32 Image_Load(u16 *img);
extern void *File_LoadPart(char *name, void *buf, s32 sector, s32 count);
extern u32 Card_Checksum(u8 *data, u32 size);
extern s32 File_Read(s32 index, void *dest, void *arg2, s32 arg3);

/* Globals (names to come as their purpose becomes clear) */
extern u16 g_AutoSave;
extern s32 g_SaveNeeded;
extern s32 g_ShakeFrames[];
extern s32 g_SpriteSheetExtra;
extern u8 g_MainSaveMagic2[]; /* save magic, byte 7 = version */
extern s32 g_SaveVersion;
/* Controller receive buffer (InitPAD), one per port */
typedef struct {
    u8 status;     /* 0 = data valid */
    u8 type;       /* 0x41 digital, 0x73 analog, 0x53 analog joystick, 0x12 mouse */
    u8 buttons[2]; /* active low */
    u8 analog[4];
    u8 rest[0x1A];
} PadBuf;
extern PadBuf g_PadReceived[2];
extern s16 g_GsBufferX1, g_GsBufferX2, g_GsBufferY1, g_GsBufferY2;
extern s32 g_ScreenWidth, g_ScreenHeight;
extern char g_MainSaveFile[];      /* "bu00:BASCUS-94358SAVE0" */
extern CardName g_BoardSaveFile2;
extern CardName g_GhostSaveFile;
extern s32 GhostSave_OpenFile(char *name, u8 *buf, u32 slot, s32 kind);
extern void Memory_Copy(u8 *dst, u8 *src, u32 size);
extern s32 BoardSave_Check(u8 *data);
extern s32 Save_Check(u8 *data);
extern s32 ChampSave_Check(u8 *data);
extern s32 GhostSave_Check(u8 *data, s32 check_body);
extern CardName g_GhostSaveFile2;
extern s32 Screenshot_Save(char *name, s32 x, s32 y, s32 w, s32 h, u8 *buf);
extern int PCwrite(int fd, void *buf, int len);
extern s32 Save_OpenFile(char *name, u8 *buf);
extern void Save_Pack(u8 *body);
typedef struct CardResults { s32 v[5]; } CardResults;
extern CardResults g_CardCheckResults;
typedef struct CardResults4 { s32 v[4]; } CardResults4;
extern CardResults4 g_CardFormatResults;
typedef struct SpriteTile { SpriteRect r; u16 tpage; } SpriteTile;
typedef struct SpriteTile2 { SpriteTile t[2]; } SpriteTile2;
extern SpriteTile2 g_MenuBackgroundTiles;
extern CardName g_BoardSaveFile;    /* "bu00:BASCUS-94358BOARDn" for writing */
extern s32 BoardSave_OpenFile(char *name, u8 *buf, s32 slot);
extern void BoardSave_Pack(Image8 *dst, u16 *clut, u8 *pixels);
typedef struct FileIds10 { s16 v[10]; } FileIds10;
extern FileIds10 g_RaceMenuCourseFiles; /* course file per course number */
typedef struct FileIds8 { s16 v[8]; } FileIds8;
extern FileIds8 g_EndingFilesA; /* file per choice, 4 tables used by mode 13 */
extern FileIds8 g_EndingFilesB;
extern FileIds8 g_EndingFilesC;
extern FileIds8 g_EndingFilesD;
typedef struct FileIds7 { s32 v[7]; } FileIds7;
extern FileIds7 g_RiderModelFiles;
extern s16 g_GoofyRiders[];    /* who stands the other way round */
/* Race setup passed to RaceFiles_Load */
typedef struct {
    s16 rider;
    s16 board;
    s16 jacket;
    s16 trousers;
    s32 unused8[4];
    s32 mode;
} RaceSetup;
/* Flat 2D mesh: groups of triangles over a shared vertex list */
typedef struct { s16 first; s16 count; } MeshGroup;
typedef struct { s16 a; s16 b; s16 c; } MeshTri;
typedef struct { s16 x; s16 y; } MeshVert;
typedef struct {
    s32 unused0;
    s32 tris;      /* byte offset of the MeshTri list */
    s32 verts;     /* byte offset of the MeshVert list */
    MeshGroup groups[1];
} Mesh2D;
typedef struct { u8 c[4]; } Rgb4;
extern Rgb4 g_MeshColor; /* default mesh colour */
extern char g_InitFile[]; /* "\\INIT.BIN;1" */
extern s32 g_FileSectorTime;
extern s32 g_FileNextSector;
extern u8 g_MainSaveMagic3[]; /* "CB2ASAVE" */
extern char g_LinkDevice[]; /* "sio:" (link cable serial port) */
extern s32 g_FileLastQueued; /* last used FileRequest slot */
extern FileRequest g_FileQueue[20];
extern s32 g_FileReading;          /* FileRequest slot being read */
extern volatile s32 g_FileCallbacks; /* CD callback count */
extern volatile s32 g_FileErrors; /* CD error count */
extern volatile s32 g_FileReseeks; /* CD reseek count */
extern s16 g_SpriteSheetClut;
extern s16 g_SpriteSheetPage;
extern u8 g_SpriteSheetR;
extern u8 g_SpriteSheetG;
extern u8 g_SpriteSheetB;
extern s32 g_SpriteSheetU;
extern s32 g_SpriteSheetV;
extern s16 g_SpriteSheetScreenW;
extern s16 g_SpriteSheetScreenH;
extern PadSent g_PadSent[2];
extern s32 g_LinkReadFile; /* the link cable, open for reading and for writing; -1 = closed */
extern s32 g_LinkWriteFile;
extern s32 g_LinkWait1;
extern s32 g_LinkWait2;
extern char g_LoadingPicturesFile[]; /* "\\LOAD\\LOAD.DAT;1" */
extern u8 g_BoardSaveMagic2[];   /* "ORGBOARD" save magic */
extern s32 g_RoundInfo[];
extern u8 g_MainSaveMagic[]; /* "CB2ASAVE" */
extern u8 g_GhostSaveMagic2[]; /* "GHOSTDAT" */
extern s32 g_HeapCount; /* number of allocations */
extern u8 *g_ScreenshotBuffer;
extern char g_ScreenshotName[256];
extern HeapBlock *g_HeapFirst; /* first heap block */
extern s32 g_HeapEnd;
extern HeapBlock *g_HeapLast; /* last heap block */
extern s32 g_ScreenshotCount;
extern s32 g_LinkState;

void main(void) {
    GameState state;
    CdlFILE file;
    s32 next;

    /* GCC inserts the __main() call (static constructors) itself */
    next = 6;
#ifdef PORT
    if (port_state_loading()) { /* a saved race */
        next = port_state_race(&state);
        Pad_StopShake();
        Screen_RestoreSettings();
        goto go_on;
    }
#endif
    System_Init();
    Sound_Init();
    Music_FindTunes();
    Link_Init();
    CdSearchFile(&file, g_InitFile);
    g_FileTable[0].pos = *(u32 *)&file.pos;
    g_FileTable[0].size = file.size;
    State_GoInit(&state, 1);
#ifdef PORT
go_on:
#endif
    do {
        state.memory = Overlay_Load(state.mode, state.memory);
        LoadingScreen_Show(next);
        Screen_KeepSettings();
        Pad_ClearShake();
#ifdef PORT
        next = port_run_overlay(&state);
#else
        next = Overlay_Main(&state);
#endif
        Pad_StopShake();
        Screen_RestoreSettings();
    } while (next != -1);
    Program_End();
}

/* Boot-time hardware and graphics init */
void System_Init(void) {
    RECT rect;

    EnterCriticalSection();
    SetVideoMode(0);
    ResetCallback();
    Pad_Init();
    ChangeClearPAD(0);
    ResetGraph(0);
    InitGeom();
    Card_Init();
    rect.w = 1024;
    rect.x = 0;
    rect.y = 0;
    rect.h = 512;
    ClearImage(&rect, 0, 0, 0);
    DrawSync(0);
    GsInitGraph(320, 240, 4, 1, 0);
    g_GsDispEnv.screen.y = 0;
    g_GsDispEnv.screen.h = 239;
    GsDefDispBuff(0, 0, 0, 240);
    GsInit3D();
    File_InitCd();
    ExitCriticalSection();
    SetDispMask(1);
}

/* Shut down all hardware callbacks and libraries */
void System_Shut(void) {
    CdSyncCallback(0);
    CdReadyCallback(0);
    DrawSyncCallback(0);
    SpuSetKey(SpuOff, 0xFFFFFF);
    SpuQuit();
    Link_Shut();
    ResetGraph(3);
    CdFlush();
    StopPAD();
    Card_Stop();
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
    Heap_Init(ends.v[mode], heapEnd);
    return heapEnd;
}

/* Save a copy of the current screen/GS settings */
void Screen_KeepSettings(void) {
    g_KeptDrawEnv = g_GsDrawEnv;
    g_KeptDispEnv = g_GsDispEnv;
    g_KeptClip = g_GsClip;
    g_KeptBufferX1 = g_GsBufferX1;
    g_KeptBufferX2 = g_GsBufferX2;
    g_KeptBufferY1 = g_GsBufferY1;
    g_KeptBufferY2 = g_GsBufferY2;
}

/* Restore the screen settings saved by Screen_KeepSettings */
void Screen_RestoreSettings(void) {
    g_GsDrawEnv = g_KeptDrawEnv;
    g_GsDispEnv = g_KeptDispEnv;
    g_GsClip = g_KeptClip;
    g_GsBufferX1 = g_KeptBufferX1;
    g_GsBufferX2 = g_KeptBufferX2;
    g_GsBufferY1 = g_KeptBufferY1;
    g_GsBufferY2 = g_KeptBufferY2;
}

/* Set the screen resolution (interlaced if taller than 256) */
void Screen_SetSize(s32 w, s32 h) {
    s32 noninterlaced = h < 257;

    g_GsDispEnv.screen.h = 239;
    g_GsDrawEnv.ofs[0] = w / 2;
    g_GsDrawEnv.ofs[1] = h / 2;
    g_GsDispEnv.disp.w = w;
    g_GsDispEnv.disp.h = h;
    g_GsDispEnv.screen.y = 0;
    g_GsDispEnv.isinter = !noninterlaced;
    g_GsDrawEnv.clip.w = w;
    g_GsDrawEnv.clip.h = h;
    g_GsDrawEnv.dtd = 1;
    g_GsDrawEnv.dfe = 0;
    g_ScreenWidth = w;
    g_ScreenHeight = h;
    g_GsClip.w = w;
    g_GsClip.h = h;
    g_GsBufferX2 = 0;
    g_GsBufferX1 = 0;
    g_GsBufferY1 = 0;
    if (noninterlaced) {
        g_GsBufferY2 = 256;
    } else {
        g_GsBufferY2 = 0;
    }
    GsInit3D();
}

void Screen_InitBuffers(DisplayBuffer *db, s32 size) {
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
    db[0].pk = Heap_Alloc(size);
    db[1].pk = Heap_Alloc(size);
}

/* Add a free-size sprite at (x, y), shaded grey by `shade` */
/* Old-style (K&R) definition: callers pass x, y, shade as plain ints */
SPRT *Draw_Sprite(ot, sprt, x, y, rect, shade)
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
SPRT *Draw_SpriteRgb(u_long *ot, SPRT *p, s16 x, s16 y, SpriteRect *rect, u8 *rgb, s32 semi) {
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
SPRT_16 *Draw_Sprite16(u_long *ot, SPRT_16 *sprt, s16 x, s16 y, SpriteUV *uv, u8 shade) {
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
DR_TPAGE *Draw_TexturePage(u_long *ot, DR_TPAGE *p, s32 tpage) {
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
   Same family as Number_Draw: logic and stores right, register allocation and
   scheduling differ (the original keeps text in t1, x in t5, p in a1/t0). */
/* Draw string `text` at (x, y) with glyph sprites cut from the font sheet at
   `font` (VRAM rect, one w x h cell per glyph code, 16 cells per row), then set
   the sheet's texture page. `rgb` (NULL = neutral) gives the colour, and rgb[3]
   is subtracted from each code (the sheet's first character). flag >= 0x80
   makes the text semi-transparent with blend mode flag & 3 */
void *Draw_Text(u_long *ot, void *prims, RECT *font, s32 clut, s32 x, s32 y, char *text, u8 *rgb, u16 flag) {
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
INCLUDE_ASM("asm/nonmatchings/game", Draw_Text);
#endif

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly. */
/* Near-match draft (steps 61, 80). Same instructions, one too few (147 vs 148).
   Step 80 fixes: w/h are stored before x/y, u0 before v0/clut, and the return
   pointer `dp = tp + 1` is computed before the GetGraphType calls (keeps y in s3
   like the original). Left: the original keeps ot in s1 and shares s2 between the
   constant 4 and tpage, and reads `value` into a0. Tried reusing u/v/i/n/x/value
   for tpage (worse). Earlier: inlining Draw_TexturePage, K&R, s16 params. */

/* Draw `value` in decimal at (x, y) with digit sprites cut from the strip at `strip`
   (VRAM rect, one w x h cell per digit), then set the strip's texture page */
DR_TPAGE *Number_Draw(u_long *ot, SPRT *p, RECT *strip, s16 clut, s32 x, s32 y, u32 value, u8 *rgb) {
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
INCLUDE_ASM("asm/nonmatchings/game", Number_Draw);
#endif

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly.
   Same family as Number_Draw / Draw_Text. */
/* Draw `value` in decimal, right-aligned in a field of `width` digits starting at
   (x, y), with digit sprites cut from the strip at `strip` (one w x h cell per
   digit); stops early when the remaining value is 0. Then sets the strip's page */
DR_TPAGE *Number_DrawRight(u_long *ot, SPRT *p, RECT *strip, s16 clut, s32 x, s32 y, s32 value, s32 width, u8 *rgb) {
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
INCLUDE_ASM("asm/nonmatchings/game", Number_DrawRight);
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
POLY_FT4 *Sprite_DrawTurned(u_long *ot, POLY_FT4 *p, TexCell *t, s32 x, s32 y, s32 angle, s32 scale, u8 *rgba) {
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
POLY_FT4 *Sprite_DrawSlanted(u_long *ot, POLY_FT4 *p, s32 step, u16 x, s32 y, TexCell *t) {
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
INCLUDE_ASM("asm/nonmatchings/game", Sprite_DrawSlanted);
#endif

/* Add a DR_ENV that sets the drawing offset to the centre of (x, y, w, h) */
DR_ENV *Draw_SetOffset(u_long *ot, DR_ENV *dr, s16 x, s16 y, s32 w, s32 h) {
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
/* Picture_Mirror8 - mirror two 4096-byte rows (swap bytes end to end).
 * NEAR MATCH: same 23 instructions and order; only registers differ (the original
 * puts the left pointer in a0 and j in a1; GCC picks v1 / a2). Tried 20+ forms:
 * declaration orders, pointer arithmetic styles, index vs pointer, j++ placement.
 * The sibling Picture_Mirror4 (nibble-swapped mirror) has the same problem. */
/* Mirror two pictures of 4096 bytes, one after the other */
void Picture_Mirror8(u8 *buf) {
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
INCLUDE_ASM("asm/nonmatchings/game", Picture_Mirror8);
#endif

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly.
   Same register-allocation problem as Picture_Mirror8. */
/* Mirror two 2048-byte rows of 4-bit pixels: swap bytes end to end and swap the
   two pixels (nibbles) inside each byte */
void Picture_Mirror4(u8 *buf) {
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
INCLUDE_ASM("asm/nonmatchings/game", Picture_Mirror4);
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
void File_Seek(s32 index) {
    CdControlF(CdlSeekL, (u_char *)&g_FileTable[index]);
}

#ifdef PORT
/* port/own_course.c: disc file `index` when a course of the player's own takes the place of the one it belongs
   to: its size and bytes, else -1 */
s32 port_own_course_disc_file(s32 index, const void **data);

/* the size of file `index`: that of the course of the player's own in its place, or on the disc */
static s32 File_Size(s32 index) {
    const void *own;
    s32 n = port_own_course_disc_file(index, &own);

    return n >= 0 ? n : (s32)g_FileTable[index].size;
}
#define FILE_SIZE(index) File_Size(index)
#else
#define FILE_SIZE(index) g_FileTable[index].size
#endif

/* Queue a read of file `index` into dest: takes the next of the 20 request
   slots, -1 if it is still busy, else returns the file's size */
s32 File_Read(s32 index, void *dest, void *arg2, s32 flags) {
    s32 next;

    next = (g_FileLastQueued + 1) % 20;
    if (g_FileQueue[next].flags != 0) {
        return -1;
    }
    g_FileQueue[next].flags = flags | 1;
    g_FileQueue[next].index = index;
    g_FileQueue[next].size = FILE_SIZE(index);
    g_FileLastQueued = next;
    g_FileQueue[next].dest = dest;
    g_FileQueue[next].arg2 = arg2;
    return FILE_SIZE(index);
}

/* Retry until the drive accepts double speed, whole-sector mode */
void File_SetDriveMode(void) {
    u_char mode;

    do {
        mode = CdlModeSpeed | CdlModeSize1;
    } while (CdControl(CdlSetmode, &mode, 0) != 1);
}

/* Service the file queue once: finish the current slot (bit 0 = still reading;
   bit 1 / bit 2 = upload as image with Image_LoadTim / Image_Load, bit 8 =
   free the buffer afterwards), then start the next slot. Returns the number of
   busy slots, 0 when the queue is empty or -2 when out of memory */
s32 File_UpdateQueue(void) {
    s32 count;
    s32 i;

    if (!(g_FileQueue[g_FileReading].flags & 1)) {
        if (g_FileQueue[g_FileReading].flags & 2) {
            Image_LoadTim(g_FileQueue[g_FileReading].dest);
            DrawSync(0);
            if (g_FileQueue[g_FileReading].flags & 0x100) {
                Heap_Free(g_FileQueue[g_FileReading].dest);
            }
            g_FileQueue[g_FileReading].flags = 0;
        }
        if (g_FileQueue[g_FileReading].flags & 4) {
            Image_Load(g_FileQueue[g_FileReading].dest);
            DrawSync(0);
            if (g_FileQueue[g_FileReading].flags & 0x100) {
                Heap_Free(g_FileQueue[g_FileReading].dest);
            }
            g_FileQueue[g_FileReading].flags = 0;
        }
        count = (g_FileReading + 1) % 20;
        if (g_FileQueue[count].flags == 0) {
            return 0;
        }
        g_FileReading = count;
        if (g_FileQueue[count].dest == NULL) {
            if (g_FileQueue[count].flags & 0x106) {
                g_FileQueue[g_FileReading].dest = g_FileQueue[g_FileReading].cur =
                    Heap_AllocHigh(FILE_SIZE(g_FileQueue[count].index));
            } else {
                g_FileQueue[g_FileReading].dest = g_FileQueue[g_FileReading].cur =
                    Heap_Alloc(FILE_SIZE(g_FileQueue[count].index));
            }
            if (g_FileQueue[g_FileReading].dest == NULL) {
                return -2;
            }
        }
        if (g_FileQueue[g_FileReading].arg2 != NULL) {
            *(s32 *)g_FileQueue[g_FileReading].arg2 = TO32(g_FileQueue[g_FileReading].dest);
        }
#ifdef PORT
        {
            const void *own;
            s32 n = port_own_course_disc_file(g_FileQueue[g_FileReading].index, &own);

            if (n >= 0) { /* no reading from the disc: it is there at once */
                __builtin_memcpy(g_FileQueue[g_FileReading].dest, own, n);
                g_FileQueue[g_FileReading].remaining = 0;
                g_FileQueue[g_FileReading].flags &= 0xFFFE;
            } else {
                File_StartRead(g_FileReading);
            }
        }
#else
        File_StartRead(g_FileReading);
#endif
    } else {
        count = VSync(-1) - g_FileSectorTime;
        if (g_FileNextSector != 0 && count >= 0xB5) {
            File_StartRead(g_FileReading);
        }
    }
    count = 0;
    for (i = 0; i < 20; i++) {
        if (g_FileQueue[i].flags != 0) {
            count++;
        }
    }
    return count;
}

/* Start reading the file of request `slot` */
void File_StartRead(s32 slot) {
    g_FileQueue[slot].lba = CdPosToInt((CdlLOC *)&g_FileTable[g_FileQueue[slot].index]);
    g_FileQueue[slot].cur = g_FileQueue[slot].dest;
    g_FileQueue[slot].remaining = g_FileQueue[slot].size;
    g_FileNextSector = CdPosToInt((CdlLOC *)&g_FileTable[g_FileQueue[slot].index]);
    CdReadyCallback((void (*)())File_OnSector);
    CdControl(CdlReadN, (u_char *)&g_FileTable[g_FileQueue[slot].index], 0);
    g_FileSectorTime = VSync(-1);
}

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly. */
/* Near-match draft (step 63). Needs CdGetSector in psyq.h, and g_FileCallbacks/5C/60 declared
   volatile (the original re-reads them after each ++). Only difference: in
   `g_FileNextSector = ++g_FileQueue[g_FileReading].lba;` the original keeps the slot offset
   in v0 and the value in v1; GCC here swaps them. Tried +=, a temp, a slot local,
   and splitting the line. */

/* CD ready callback: copy one sector into the current FileRequest, then ask for the
   next one (or re-seek if the sector isn't the expected one); restart on a disk error */
void File_OnSector(u8 intr, u8 *result) {
    CdlLOC pos;
    u_long head[0x200];
    u32 n;
    u32 words;

    CdReadyCallback(NULL);
    g_FileCallbacks++;
    if (intr != 1) {
        if (intr == 5) {
            g_FileErrors++;
            File_StartRead(g_FileReading);
        }
        return;
    }
    {
        CdGetSector(head, 3);
        if (CdPosToInt((CdlLOC *)head) != g_FileQueue[g_FileReading].lba) {
            CdIntToPos(g_FileQueue[g_FileReading].lba, &pos);
            CdReadyCallback((void (*)())File_OnSector);
            CdControl(CdlReadN, (u_char *)&pos, 0);
            g_FileReseeks++;
            return;
        }
        n = g_FileQueue[g_FileReading].remaining;
        n = (n > 0x800) ? 0x800 : n;
        words = (n + 3) >> 2;
        CdGetSector(g_FileQueue[g_FileReading].cur, words);
        g_FileQueue[g_FileReading].cur = (u8 *)g_FileQueue[g_FileReading].cur + words * 4;
        g_FileQueue[g_FileReading].remaining -= n;
        if (g_FileQueue[g_FileReading].remaining > 0) {
            CdReadyCallback((void (*)())File_OnSector);
            g_FileNextSector = ++g_FileQueue[g_FileReading].lba;
            g_FileSectorTime = VSync(-1);
        } else {
            g_FileQueue[g_FileReading].flags &= 0xFFFE;
            CdControl(CdlPause, 0, 0);
            g_FileNextSector = 0;
        }
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game", File_OnSector);
#endif

void LoadingScreen_Show(s32 type) {
    File_SetDriveMode();
    VSync(3);
    switch (type) {
        case 3:
            LoadingScreen_ShowPicture();
            break;
        case 7:
            LoadingScreen_ShowRound(0, g_RoundInfo);
            break;
        case 6:
        default:
            LoadingScreen_Wait();
            break;
    }
}

/* Default loading screen: wait frames until File_UpdateQueue runs out */
void LoadingScreen_Wait(void) {
    s32 remaining;

    for (;;) {
        remaining = File_UpdateQueue() - 1;
        Pad_Read(0, 0);
        if (remaining < 0) {
            break;
        }
        rand();
        VSync(0);
    }
}

/* Font cell (ZoomText_Draw): first glyph, glyph size, palette and page */
typedef struct {
    u8 u, v;
    s16 w;
    s16 h;
    u16 clut;
    u16 tpage;
} FontCell;
extern void *ZoomText_Draw(u_long *ot, void *p, FontCell *font, s32 step, s32 len, s32 x, s32 y,
                          u8 *text, s32 count, s32 time);
extern DR_TPAGE *Number_DrawRight(u_long *ot, SPRT *p, RECT *strip, s16 clut, s32 x, s32 y, s32 value,
                               s32 width, u8 *rgb);

/* Tables for the round intro screen (LoadingScreen_ShowRound) */
typedef struct { FontCell c[3]; } FontCell3;
typedef struct { u8 b[0x1E]; } Glyphs15;
typedef struct { u8 b[0xA]; } Glyphs5;
typedef struct { u8 b[4]; } Glyphs2;
typedef struct { TexCell c[4]; } TexCell4;
typedef struct { TexCell c[2]; } TexCell2;
typedef struct { s32 x, y; } Pos;
typedef struct { Pos p[4]; } Pos4;
extern FontCell3 g_RoundFonts; /* fonts: title, "ROUND", round number */
extern Glyphs15 g_RoundTitle;  /* "TOUR COMPETITION" as (glyph, x) pairs */
extern Glyphs5 g_RoundWord;   /* "ROUND" */
extern Glyphs2 g_RoundNumber;   /* round number (filled in) */
extern TexCell4 g_RoundStageNames;  /* stage name: 2 cells per event type */
extern TexCell4 g_RoundLabels;  /* the event's labels */
extern Pos4 g_RoundLabelPlaces;      /* ... and where they go */
extern RECT g_RoundDigits;      /* digit strip */
extern TexCell g_RoundBlinkSprite;   /* blinking cell (top right) */
extern TexCell g_RoundPtsSprite;   /* "Pts" */
extern TexCell2 g_RoundLetterSprites;  /* letters (u picks the letter) */
extern RECT g_RoundSmallFont;      /* font for "___" */
extern TexCell g_RoundPanel1;   /* panels faded in at the end */
extern TexCell g_RoundPanel2;
extern char g_RoundNoLetter[];    /* "___" */
extern void LoadingScreen_InitBuffers(DRAWENV *draw, DISPENV *disp);
extern u16 g_FrameCount;       /* frame counter for blinking */

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly.
   Near match in size (805 vs 807 instructions); the original keeps mode, sel,
   t, prev and two pointers in stack slots (sp+0x2250..0x2278) and info in fp. */
/* Round intro screen of a competition: "TOUR COMPETITION ROUND n" zooms in,
   then the stage name, the event's labels, the points (info[2], info[3]) and
   letters (info[4], info[5]), and from frame 181 two panels fade in. mode 0:
   runs while File_UpdateQueue says loading goes on, then until Start/Cross;
   mode 1: until Start/Cross after frame 180. info[0] = round - 1, info[1] =
   event type */
void LoadingScreen_ShowRound(s32 mode, s32 *info) {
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
    fonts = g_RoundFonts;
    title = g_RoundTitle;
    round = g_RoundWord;
    num = g_RoundNumber;
    names = g_RoundStageNames;
    labels = g_RoundLabels;
    pos = g_RoundLabelPlaces;
    strip = g_RoundDigits;
    blink = g_RoundBlinkSprite;
    pts = g_RoundPtsSprite;
    letters = g_RoundLetterSprites;
    font2 = g_RoundSmallFont;
    panelA = g_RoundPanel1;
    panelB = g_RoundPanel2;
    LoadingScreen_InitBuffers(draw, disp);
    buf = g_DrawBuffer;
    draw[0].dtd = 1;
    draw[1].dtd = 1;
    for (;;) {
        pad = Pad_Read(0, 0);
        trig = pad ^ (prev & pad);
        prev = pad;
        if (mode == 0 && (sel = File_UpdateQueue() - 1) < 0 && (trig & 0x840)) {
            break;
        }
        if (mode == 1 && t > 0xB4 && (trig & 0x840)) {
            break;
        }
        o = ot[buf];
        ClearOTag(o, 2);
        p = ZoomText_Draw(o, prims[buf], &fonts.c[0], 5, 0x14, 0x20, 0x18, title.b, 15, t);
        p = ZoomText_Draw(o, p, &fonts.c[1], 0, 0x19, 0x6E, 0x30, round.b, 5, t - 0x82);
        if (info[0] < 9) {
            num.b[0] = info[0] + 1;
            n = 1;
        } else {
            num.b[0] = (info[0] + 1) / 10;
            n = 2;
            num.b[2] = (info[0] + 1) % 10;
        }
        p = ZoomText_Draw(o, p, &fonts.c[2], 0, 0x19, 0xBC, 0x30, num.b, n, t - 0x96);
        p = Draw_TexturePage(o, (DR_TPAGE *)Draw_Sprite(o, p, 0x10, 0x40, (SpriteRect *)&names.c[info[1] * 2], 0x80),
                          names.c[info[1] * 2].tpage);
        p = Draw_TexturePage(o, (DR_TPAGE *)Draw_Sprite(o, p, 0x10, 0x50, (SpriteRect *)&names.c[info[1] * 2 + 1], 0x80),
                          names.c[info[1] * 2 + 1].tpage);
        if (info[1] != 0) {
            n = 4;
        } else if (info[0] != 0) {
            n = 2;
        } else {
            n = 1;
        }
        for (i = 0; i < n; i++) {
            p = Draw_TexturePage(o, (DR_TPAGE *)Draw_Sprite(o, p, pos.p[i].x, pos.p[i].y, (SpriteRect *)&labels.c[i], 0x80),
                              labels.c[i].tpage);
        }
        if (((mode == 0 && sel < 0) || mode == 1) && t > 0xB4) {
            a = (g_FrameCount & 0x1F) - 0x10;
            if (a < 0) {
                a = -a;
            }
            p = Draw_TexturePage(o, (DR_TPAGE *)Draw_Sprite(o, p, 0xE0, 0x40, (SpriteRect *)&blink, (a * 0x84 / 16 + 0x40) & 0xFF),
                              blink.tpage);
        }
        rgb[1] = 0x80;
        rgb[2] = 0x30;
        rgb[0] = 0x80;
        rgb2[3] = 0x20;
        shade = (0x10 - (g_FrameCount & 0xF)) * 6 + 0x40;
        rgb2[2] = rgb2[1] = rgb2[0] = shade;
        p = Draw_TexturePage(o, (DR_TPAGE *)Draw_SpriteRgb(o, (SPRT *)Number_DrawRight(o, p, &strip, 0x733E, 0x81, 0xB2, info[2], 2, rgb2),
                                           0x92, 0xB3, (SpriteRect *)&pts, rgb, 0),
                          pts.tpage);
        if (n >= 2) {
            p = Draw_TexturePage(o, (DR_TPAGE *)Draw_SpriteRgb(o, (SPRT *)Number_DrawRight(o, p, &strip, 0x733E, 0x81, 0xC2, info[3], 2, rgb2),
                                               0x92, 0xC3, (SpriteRect *)&pts, rgb, 0),
                              pts.tpage);
        }
        if (n >= 3) {
            letters.c[0].u = info[4] * 16 - 0x80;
            p = Draw_TexturePage(o, (DR_TPAGE *)Draw_Sprite(o, p, 0x108, 0xB0, (SpriteRect *)&letters.c[0], shade),
                              letters.c[0].tpage);
            if (info[5] >= 0) {
                letters.c[0].u = info[5] * 16 - 0x80;
                p = Draw_TexturePage(o, (DR_TPAGE *)Draw_Sprite(o, p, 0x108, 0xC0, (SpriteRect *)&letters.c[0], shade),
                                  letters.c[0].tpage);
                p = Draw_TexturePage(o, (DR_TPAGE *)Draw_Sprite(o, p, 0x11C, 0xC0, (SpriteRect *)&letters.c[1], shade),
                                  letters.c[1].tpage);
            } else {
                p = Draw_Text(o, p, &font2, 0x733E, 0x104, 0xC3, g_RoundNoLetter, rgb2, 0);
            }
        }
        if (t > 0xB4) {
            a = t - 0xB4;
            if (a > 0x80) {
                a = 0x80;
            }
            p = Draw_TexturePage(o, (DR_TPAGE *)Draw_Sprite(o, p, 0x20, 0x38, (SpriteRect *)&panelA, a & 0xFF), panelA.tpage);
            Draw_TexturePage(o, (DR_TPAGE *)Draw_Sprite(o, p, 0xB8, 0x58, (SpriteRect *)&panelB, a & 0xFF), panelB.tpage);
        }
        rand();
        DrawSync(0);
        VSync(0);
        PutDispEnv(&disp[buf]);
        PutDrawEnv(&draw[buf]);
        DrawOTag(ot[buf]);
        t++;
        g_FrameCount++;
        buf = (buf + 1) % 2;
    }
    DrawSync(0);
    g_DrawBuffer = buf;
}
#else
INCLUDE_ASM("asm/nonmatchings/game", LoadingScreen_ShowRound);
#endif

/* Set up double-buffered 320x240 display: buffers at y = 0 and y = 256 in VRAM */
void LoadingScreen_InitBuffers(DRAWENV *draw, DISPENV *disp) {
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
/* ZoomText_Draw - animated text (glyphs zoom in one by one). NEAR MATCH
 * (233 vs 239 instructions). Found so far:
 *  - the glyph byte is unsigned (srl for >> 4);
 *  - the outer loop must be a goto loop: with a `for`, GCC hoists the addPrim
 *    masks out of both loops, while the original only hoists them out of the inner loop.
 * Left: register allocation. The original spills `step` to a local stack slot (sp+0x28)
 * and keeps `count` in fp, with frame 0x68; the draft has frame 0x58. The original
 * also walks the quad with a second pointer (a3 = p - 0x28, then += 0x28 at the top)
 * and uses `p` for the OT link. Needs SpriteRect, Draw_Sprite and Draw_TexturePage
 * from src/game.c. */

/* Animated text: `text` is `count` (glyph, x offset) byte pairs. Glyph i appears
   at time i * `step`; for `len` ticks it zooms in as 6 translucent quads, then it
   is drawn as a normal sprite */
void *ZoomText_Draw(u_long *ot, void *p, FontCell *font, s32 step, s32 len, s32 x, s32 y, u8 *text, s32 count, s32 time) {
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
            p = Draw_TexturePage(ot, (DR_TPAGE *)Draw_Sprite(ot, p, xx, y, (SpriteRect *)&cell, 0x80), font->tpage);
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
INCLUDE_ASM("asm/nonmatchings/game", ZoomText_Draw);
#endif

#ifdef PORT
s32 port_other_loading(s32 random); /* port/killing_session.c */
#endif

/* Boot: show a random loading screen while loading finishes, then copy it to
   the second display buffer */
void LoadingScreen_ShowPicture(void) {
    DRAWENV draw;
    DISPENV disp;
    RECT rect;
    DR_TPAGE tp[2];
    SPRT sprt[2];
    s32 remaining;
    void *image;
#ifdef PORT
    s32 other = port_other_loading(rand());

    if (!other) {
        image = LoadScreen_ShowRandom();
        Image_LoadAt(image, 0, 0x1FF, 0, 0x100);
        DrawSync(0);
        Heap_Free(image);
    }
#else

    image = LoadScreen_ShowRandom();
    Image_LoadAt(image, 0, 0x1FF, 0, 0x100);
    DrawSync(0);
    Heap_Free(image);
#endif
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
#ifdef PORT
    if (other) { /* a rider, 120 wide */
        sprt[0].w = 120;
        sprt[0].clut = 510 << 6; /* at (0, 510) */
    }
#endif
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
#ifdef PORT
    if (other) { /* and a page about tricks, 200 wide, from the texture page at (64, 256) */
        tp[1].code[0] = (tp[1].code[0] & ~0xF) | 1;
        DrawPrim(&tp[1]);
        sprt[1].x0 = 120;
        sprt[1].w = 200;
    }
#endif
    DrawPrim(&sprt[1]);
    DrawSync(0);
    SetDispMask(1);

    for (;;) {
        remaining = File_UpdateQueue() - 1;
        Pad_Read(0, 0);
        if (remaining < 0) {
            break;
        }
        rand();
        DrawSync(0);
        VSync(0);
    }
    g_DrawBuffer = 1;
    rect.x = 0;
    rect.y = 0;
    rect.w = 320;
    rect.h = 240;
    MoveImage(&rect, 0, 256);
    DrawSync(0);
}

/* Show one of 11 random loading screens from LOAD.DAT (0x26 sectors each) */
void *LoadScreen_ShowRandom(void) {
    s32 screen = rand() % 11;

    return File_LoadPart(g_LoadingPicturesFile, 0, screen * 0x26, 0x26);
}

#include "game/sound.c"

#include "game/saves.c"

#include "game/pads.c"

#include "game/link.c"

#include "game/state.c"

#include "game/race_files.c"

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly. */
/* GhostRun_UseSetup. NEAR MATCH (same size, 45 instructions).
 * The only difference: the original loads &g_SetupBlock.sel[1] into a3 at the very top and
 * stores through it (0(a3), 8(a3)). GCC folds both a local pointer and a static
 * inline helper's pointer parameter into direct %lo(sym) addressing.
 * Tried: local `dst` pointer, static inline helper. */
/* Put the rider and the board of a recorded run into the setup of the second player (the
   ghost). Returns its course, or -1 if nothing has been recorded */
s32 GhostRun_UseSetup(GhostInfo *e) {
    s16 *dst = g_SetupBlock.sel[1].v;
#ifdef PORT /* a rival (port/rivals.c): in the upper half */
    s16 a = e->rider & 0xFF;
#else
    s16 a = e->rider;
#endif
    s16 c = e->boardType;
    s32 ret = -1;

    if (e->active != 0) {
        e->rule = 1;
        ret = e->course;
        dst[0] = a;
#ifdef PORT
        port_rival_set(1, e->rider >> 8);
#endif
        g_SetupBlock.sel[1].v[1] = c;
        g_SetupBlock.sel[1].v[2] = 0;
        g_SetupBlock.sel[1].v[3] = 0;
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
INCLUDE_ASM("asm/nonmatchings/game", GhostRun_UseSetup);
#endif

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly. */
/* Demo_LoadNext - load the next of 3 rotating race files. NEAR MATCH (75 vs 76).
 * Same problem as GhostRun_UseSetup: the original keeps &g_SetupBlock in s0 (set at the
 * very top) and stores through it at offsets 0 and 8, while the other setup
 * globals (CA, CC, CE) are addressed directly. GCC folds the pointer away.
 * Tried: local pointer, `register` pointer. */
/* Load the next of the 3 rotating race files: take its course/mode values into
   the race setup (and derive the course slot), then advance the rotation.
   Returns the rotation index used */
s16 Demo_LoadNext(void) {
    s16 *setup = (s16 *)&g_SetupBlock;
    u8 *hdr;
    s16 a, c;
    s32 idx;

    if (File_Load(g_DemoFiles[g_NextDemo], (void **)&hdr, 0) > 0) {
        g_SetupBlock.course = hdr[9];
        a = *(s16 *)(hdr + 0xA);
        setup[0] = a;
        c = *(s16 *)(hdr + 0xC);
        g_SetupBlock.sel[0].v[2] = 0;
        g_SetupBlock.sel[0].v[3] = 0;
        g_SetupBlock.sel[0].v[1] = c;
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
    idx = g_NextDemo;
    g_NextDemo = (idx + 1) % 3;
    return idx;
}
#else
INCLUDE_ASM("asm/nonmatchings/game", Demo_LoadNext);
#endif

s32 Records_FindTimePlace(RankEntry *arg0, u32 arg1) {
    s32 result = -1;
    s32 i;

    for (i = 0; i < 3; i++, arg0++) {
        if (arg1 < arg0->value) {
            result = i;
            break;
        }
    }
    return result;
}

s32 Records_FindPointsPlace(RankEntry *arg0, u32 arg1) {
    s32 result = -1;
    s32 i;

    for (i = 0; i < 3; i++, arg0++) {
        if (arg0->value < arg1) {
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
DR_TPAGE *Mesh2D_Draw(u_long *ot, POLY_F3 *p, Mesh2D *mesh, s32 x, s32 y, s32 group, s32 scale, u8 *rgb) {
    Rgb4 def;
    MeshGroup *g;
    MeshTri *tri;
    MeshVert *verts;
    POLY_F3 *poly;
    s32 i;

    def = g_MeshColor;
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
    return Draw_TexturePage(ot, (DR_TPAGE *)p, 0x20);
}
#else
INCLUDE_ASM("asm/nonmatchings/game", Mesh2D_Draw);
#endif

/* Draw a semi-transparent 16x16 cell at grid (col, row) of a menu */
DR_TPAGE *NameEntry_DrawCell(u_long *ot, TILE_16 *tile, s32 row, s32 col, u8 *rgb) {
    setTile16(tile);
    setXY0(tile, col * 16 + 120, (row + 1) * 22 + 60);
    setRGB0(tile, rgb[0], rgb[1], rgb[2]);
    setSemiTrans(tile, 1);
    addPrim(ot, tile);
    return Draw_TexturePage(ot, (DR_TPAGE *)(tile + 1), 0x20);
}

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly. */
/* MenuBackground_Draw - tiled background. NEAR MATCH (same size, 107 instructions; 44 diff words).
 * The original keeps ox in s6 and oy in fp for the whole function, hoists x - 32
 * into s7, and recomputes &tiles (addiu sp, 0x18) at every call. GCC here instead
 * hoists &tiles into s6 and reloads ox from the stack. Tried: index form, giv
 * counters cx/cy (worse), explicit x0 local (worse), casting the tile address. */
/* Draw the tiled background: a 4x5 grid of 64x48 tiles from x - 32, then a
   texture page, then a 2x5 grid at x = 224 from row y2, then another page */
DR_TPAGE *MenuBackground_Draw(u_long *ot, SPRT *p, s32 x, s32 y2, s32 ox, s32 oy) {
    SpriteTile2 tiles;
    s32 row, col;

    tiles = g_MenuBackgroundTiles;
    for (row = 0; row < 5; row++) {
        for (col = 0; col < 4; col++) {
            p = Draw_Sprite(ot, p, (x - 32) + col * 64 + ox, row * 48 + oy, &tiles.t[0].r, 0x80);
        }
    }
    p = (SPRT *)Draw_TexturePage(ot, (DR_TPAGE *)p, 0x16);
    for (row = 0; row < 5; row++) {
        for (col = 0; col < 2; col++) {
            p = Draw_Sprite(ot, p, col * 64 + ox + 0xE0, (y2 + row * 48) + oy, &tiles.t[1].r, 0x80);
        }
    }
    return Draw_TexturePage(ot, (DR_TPAGE *)p, 0x16);
}
#else
INCLUDE_ASM("asm/nonmatchings/game", MenuBackground_Draw);
#endif

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly. */
/* Draw_Panel - framed panel (bevel lines + gradient fill + blend tpage).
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
void *Draw_Panel(u_long *ot, void *p, s32 x, s32 y, s32 w, s32 h, s32 e, u8 *rgb, u32 alpha, s32 flags) {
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
INCLUDE_ASM("asm/nonmatchings/game", Draw_Panel);
#endif

/* Clear the second player's results of the two-player mode */
void VsCounts_Clear(void) {
    s32 i;

    g_SetupBlock.vsCount2 = 0;
    for (i = 0; i < 2; i++) {
        g_SetupBlock.vsResults2[i].wins[0] = 0;
        g_SetupBlock.vsResults2[i].wins[1] = 0;
        g_SetupBlock.vsResults2[i].wins[2] = 0;
        g_SetupBlock.vsResults2[i].wins[3] = 0;
    }
}

/* Count an event: per-player total, plus counter `kind` (0-3) of entry `idx` */
void VsCounts_Add(s32 player, s32 kind, s32 idx) {
    VsCounts *t;

    if (player == 0) {
        t = g_SetupBlock.vsResults1;
        g_SetupBlock.vsCount1++;
    } else {
        t = g_SetupBlock.vsResults2;
        g_SetupBlock.vsCount2++;
    }
    if (idx >= 0) {
        switch (kind) {
            case 0:
                t[idx].wins[0]++;
                break;
            case 1:
                t[idx].wins[1]++;
                break;
            case 2:
                t[idx].wins[2]++;
                break;
            case 3:
                t[idx].wins[3]++;
                break;
        }
    }
}

/* Debug: the start of the screenshots' file names, and the memory they may use */
void Screenshot_SetUp(char *str, u8 *buffer) {
    s32 i;

    for (i = 0; i < 256; i++, str++) {
        g_ScreenshotName[i] = *str;
        if (*str == 0) {
            break;
        }
    }
    g_ScreenshotBuffer = buffer;
    g_ScreenshotCount = 0;
}

/* Debug: save a 320x240 screenshot as <g_ScreenshotName>NNN.bmp (up to 1000) */
s32 Screenshot_SaveNext(s32 y) {
    char name[256];
    s32 n;
    char *src;
    char *dst;

    if ((u32)g_ScreenshotCount >= 1000) {
        return 1;
    }
    src = g_ScreenshotName;
    dst = name;
    while (*src != 0) {
        *dst++ = *src++;
    }
    n = g_ScreenshotCount;
    dst[3] = '.';
    dst[4] = 'b';
    dst[7] = 0;
    dst[5] = 'm';
    dst[6] = 'p';
    dst[2] = n % 10 + '0';
    dst[1] = n / 10 % 10 + '0';
    dst[0] = n / 10 / 10 + '0';
    DrawSync(0);
    Screenshot_Save(name, 0, y << 8, 320, 240, g_ScreenshotBuffer);
    g_ScreenshotCount++;
    return 0;
}

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly.
   Near match (116 vs 115 instructions): in the pixel loop GCC walks the output
   row with two pointers (dst and dst + 1), the original with one. */
/* BMP file header as Screenshot_Save builds it, 2 bytes into its buffer so the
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
s32 Screenshot_Save(char *name, s32 x, s32 y, s32 w, s32 h, u8 *buf) {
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
    PCwrite(fd, &bmp->b, 0x36);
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
        PCwrite(fd, out, w * 3);
    }
    PCclose(fd);
    return 0;
}
#else
INCLUDE_ASM("asm/nonmatchings/game", Screenshot_Save);
#endif

#include "game/files.c"

/* INIT.BIN: the first overlay after boot (loaded at 0x8005AB68) */
#include "common.h"
#include "psyq.h"
#include "game.h"

extern char *g_InitFileNames[324]; /* names of the disc files (File_InitTable) */

#ifdef PORT
int port_skip_uep_systems(void); /* port/disc.c */
int port_extra_clothes(void);
int port_skip_sony_presents(void);
s32 port_own_boards_find(void); /* port/own_boards.c */
void port_player_name(u8 *name); /* port/player_name.c */
s32 port_volume(s32 which);      /* the same: 0 music, 1 voices, 2 effects, from cb2.ini */
void Sound_SetVolumes(s32 effects, s32 voices, s32 cd);
void port_card_keep_copy(void);  /* port/memcard.c */
s32 AutoSave_Start(void);
extern u16 g_AutoSave;
#endif
void Warning_Show(void);
void Setup_SetDefaults(void);
s32 Logos_Show(s32 skippable);

/* Entry: on the first boot show the warning screen (no memory card: Save_Load),
   build the disc file table and run the setup; then go to the title */
s32 ovl_init_entry(GameState *state) {
    s32 first;

    srand(VSync(-1));
    first = state->file;
    if (first == -1) {
        Setup_SetDefaults();
#ifdef PORT
        s32 card = Save_Load(); /* 1 loaded, 0 there is none, -4 could not be read, -1 no card */
        if (card == -1) {
            Warning_Show();
        }
#else
        if (Save_Load() == first) {
            Warning_Show();
        }
#endif
#ifdef PORT
        port_player_name(g_SetupBlock.playerName);
        Sound_SetVolumes(port_volume(2), port_volume(1), port_volume(0)); /* not those of the memory card */
        if (g_AutoSave == 0) { /* saving is always on: make the save now */
            if (card != 0) {
                port_card_keep_copy(); /* a save that could not be read is written over: keep the card as it was */
            }
            AutoSave_Start();
        }
#endif
        File_InitTable(g_InitFileNames, 0x144);
#ifdef PORT
        if (!port_skip_uep_systems() || !port_skip_sony_presents()) /* cb2.ini */
#endif
        Logos_Show(0);
    }
    State_GoMainMenu(state, 0);
    return 6;
}

typedef struct {
    s32 x[3];
} Edges3;
extern Edges3 g_WarningEdges; /* 0, 256, 320: the two strips of the screen */
extern char g_WarningFile[]; /* "\\LOAD\\WARNING.FBD;1" */

/* Show the warning screen: load WARNING.FBD (a 4-bit image at y = 256 in VRAM)
   and draw it in two strips (sprites are at most 256 wide) */
void Warning_Show(void) {
    DRAWENV draw;
    DISPENV disp;
    SPRT sprt;
    DR_TPAGE tpage;
    Edges3 xs = g_WarningEdges;
    s32 i;

    SetDispMask(1);
    Image_LoadFile(g_WarningFile);
    SetDefDrawEnv(&draw, 0, 0, 320, 240);
    draw.dtd = 0;
    draw.dfe = 1;
    draw.r0 = draw.g0 = draw.b0 = 0x80;
    draw.isbg = 1;
    draw.r0 = draw.g0 = draw.b0 = 0;
    SetDefDispEnv(&disp, 0, 0, 320, 240);
    disp.screen.h = 240;
    disp.screen.y = 0;
    PutDrawEnv(&draw);
    PutDispEnv(&disp);
    for (i = 0; i < 2; i++) {
        SetDrawTPage(&tpage, 1, 0, getTPage(0, 0, xs.x[i] / 4, 256));
        DrawPrim(&tpage);
        SetSprt(&sprt);
        sprt.x0 = xs.x[i];
        sprt.y0 = 0;
        sprt.w = xs.x[i + 1] - xs.x[i];
        sprt.h = 240;
        sprt.u0 = 0;
        sprt.v0 = 0;
        sprt.r0 = 0x80;
        sprt.g0 = 0x80;
        sprt.b0 = 0x80;
        sprt.clut = 0x7FC0;
        DrawPrim(&sprt);
        DrawSync(0);
    }
    SetDispMask(1);
}

/* The records of a new game, copied into the setup block by Setup_SetDefaults */
typedef struct {
    s32 v[3];
} S32x3;
extern S32x3 g_DefaultSplits[10];
extern Record g_DefaultTimes[10][3];
extern Record g_DefaultTricks[10][3];
extern Record g_DefaultTotals[10][3];
extern s32 g_DefaultTrickPoints[10];
extern char *g_DefaultTrickNames[10];
extern Record g_DefaultBigAir[3][3];
extern char *g_DefaultBigAirTricks[3];
extern Record g_DefaultHalfPipe[3];
extern char *g_DefaultHalfPipeTrick;
extern ParkRecord g_DefaultPark[3];

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly. Same size;
   only the registers of the rider loop's two counters are swapped. */
/* Reset the setup and records block to the defaults (a new game without a
   memory card save) */
void Setup_SetDefaults(void) {
    s32 i;
    s32 j;
    s32 k;

    g_SetupBlock.mode = 1;
    g_SetupBlock.music = 0;
    g_SetupBlock.course = 0;
    for (i = 0; i < 2; i++) {
        g_SetupBlock.sel[i].v[0] = 0;
        g_SetupBlock.sel[i].v[1] = 0;
        g_SetupBlock.sel[i].v[2] = i;
        g_SetupBlock.sel[i].v[3] = i;
        g_SetupBlock.sel[i].v[4] = 0;
    }
    g_SetupBlock.rules = 0;
    g_SetupBlock.stages = 9;
    g_SetupBlock.coursesOpen = 3;
    g_SetupBlock.ridersOpen = 0xF;
    g_SetupBlock.handicap = 0;
    g_SetupBlock.ghost = 0;
#ifdef PORT
    g_SetupBlock.extraClothes = port_extra_clothes(); /* cb2.ini */
#else
    g_SetupBlock.extraClothes = 0;
#endif
    g_SetupBlock.hardMode = 0;
    g_SetupBlock.mirrorMode = 0;
    g_SetupBlock.noRecords = 0;
    g_SetupBlock.playerName[0] = 0;
    g_SetupBlock.playerName[1] = 0;
    g_SetupBlock.playerName[2] = 0;
    g_SetupBlock.playerName[3] = 0;
    g_SetupBlock.trickDebugWon = 0;
    g_SetupBlock.trickNamesWon = 0;
    g_SetupBlock.mirrorCoursesOpen = 0;
    g_SetupBlock.signBoards = 0;
    g_SetupBlock.mirrorWon = 0;
    g_SetupBlock.hardWon = 0;
    g_SetupBlock.ownTricks = 0;
    g_SetupBlock.ownTotals = 0;
    g_SetupBlock.ownTimes = 0;
    g_SetupBlock.showTrickNames = 0;
    g_SetupBlock.showTrickDebug = 0;
    g_SetupBlock.ownBoardStyle = -1;
    g_SetupBlock.ownBoardType = -1;
#ifdef PORT /* instead, the boards of the board editor (editor/) */
    port_own_boards_find();
#endif
    g_SetupBlock.stage = 0;
    g_SetupBlock.run = 0;
    g_SetupBlock.place = 0;
    for (i = 0; i < 8; i++) {
        g_SetupBlock.rec[i].board = 0;
        g_SetupBlock.rec[i].score[1] = -1;
        g_SetupBlock.rec[i].score[0] = -1;
        for (j = 0; j < 4; j++) {
            for (k = 0x21; k >= 0; k--) {
                g_SetupBlock.rec[i].trickName[j / 2][j % 2][k] = 0;
            }
        }
        g_SetupBlock.rec[i].points = 0;
        g_SetupBlock.rec[i].sum = 0;
        for (j = 9; j >= 0; j--) {
            g_SetupBlock.rec[i].places[j] = -1;
        }
    }
    for (i = 0; i < 10; i++) {
        for (k = 0; k < 3; k++) {
            g_SetupBlock.courseRec[i].splits[k] = g_DefaultSplits[i].v[k];
        }
        for (j = 0; j < 3; j++) {
            g_SetupBlock.courseRec[i].table[0][j].value = g_DefaultTimes[i][j].value;
            for (k = 0; k < 4; k++) {
                g_SetupBlock.courseRec[i].table[0][j].name[k] = g_DefaultTimes[i][j].name[k];
            }
            g_SetupBlock.courseRec[i].table[0][j].style = g_DefaultTimes[i][j].style;
            g_SetupBlock.courseRec[i].table[0][j].type = g_DefaultTimes[i][j].type;
        }
        for (j = 0; j < 3; j++) {
            g_SetupBlock.courseRec[i].table[1][j].value = g_DefaultTricks[i][j].value;
            for (k = 0; k < 4; k++) {
                g_SetupBlock.courseRec[i].table[1][j].name[k] = g_DefaultTricks[i][j].name[k];
            }
            g_SetupBlock.courseRec[i].table[1][j].style = g_DefaultTricks[i][j].style;
            g_SetupBlock.courseRec[i].table[1][j].type = g_DefaultTricks[i][j].type;
        }
        for (j = 0; j < 3; j++) {
            g_SetupBlock.courseRec[i].table[2][j].value = g_DefaultTotals[i][j].value;
            for (k = 0; k < 4; k++) {
                g_SetupBlock.courseRec[i].table[2][j].name[k] = g_DefaultTotals[i][j].name[k];
            }
            g_SetupBlock.courseRec[i].table[2][j].style = g_DefaultTotals[i][j].style;
            g_SetupBlock.courseRec[i].table[2][j].type = g_DefaultTotals[i][j].type;
        }
        g_SetupBlock.courseRec[i].trickPoints = g_DefaultTrickPoints[i];
        for (k = 0; k < 0x22; k++) {
            g_SetupBlock.courseRec[i].trickName[k] = 0;
            g_SetupBlock.courseRec[i].trickName2[k] = 0;
        }
        for (k = 0; k < 0x22; k++) {
            if (g_DefaultTrickNames[i][k] == 0) {
                break;
            }
            g_SetupBlock.courseRec[i].trickName[k] = g_DefaultTrickNames[i][k];
        }
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            g_SetupBlock.eventRec[i].best[j].value = g_DefaultBigAir[i][j].value;
            for (k = 0; k < 4; k++) {
                g_SetupBlock.eventRec[i].best[j].name[k] = g_DefaultBigAir[i][j].name[k];
            }
            g_SetupBlock.eventRec[i].best[j].style = g_DefaultBigAir[i][j].style;
            g_SetupBlock.eventRec[i].best[j].type = g_DefaultBigAir[i][j].type;
        }
        for (k = 0; k < 0x22; k++) {
            g_SetupBlock.eventRec[i].trickName[k] = 0;
            g_SetupBlock.eventRec[i].trickName2[k] = 0;
        }
        for (k = 0; k < 0x22; k++) {
            if (g_DefaultBigAirTricks[i][k] == 0) {
                break;
            }
            g_SetupBlock.eventRec[i].trickName[k] = g_DefaultBigAirTricks[i][k];
        }
    }
    for (j = 0; j < 3; j++) {
        g_SetupBlock.pipeRec[j].value = g_DefaultHalfPipe[j].value;
        for (k = 0; k < 4; k++) {
            g_SetupBlock.pipeRec[j].name[k] = g_DefaultHalfPipe[j].name[k];
        }
        g_SetupBlock.pipeRec[j].style = g_DefaultHalfPipe[j].style;
        g_SetupBlock.pipeRec[j].type = g_DefaultHalfPipe[j].type;
    }
    for (k = 0; k < 0x22; k++) {
        g_SetupBlock.pipeTrickName[k] = 0;
        g_SetupBlock.pipeTrickName2[k] = 0;
    }
    g_SetupBlock.pipeTrickPoints = 800;
    for (k = 0; k < 0x22; k++) {
        if (g_DefaultHalfPipeTrick[k] == 0) {
            break;
        }
        g_SetupBlock.pipeTrickName[k] = g_DefaultHalfPipeTrick[k];
    }
    for (j = 0; j < 3; j++) {
        for (k = 0; k < 4; k++) {
            g_SetupBlock.parkRec[j].name[k] = g_DefaultPark[j].name[k];
        }
        g_SetupBlock.parkRec[j].grade = g_DefaultPark[j].grade;
        g_SetupBlock.parkRec[j].made = g_DefaultPark[j].made;
        g_SetupBlock.parkRec[j].missed = g_DefaultPark[j].missed;
        g_SetupBlock.parkRec[j].time = g_DefaultPark[j].time;
    }
    g_SetupBlock.vsCount1 = 0;
    for (j = 0; j < 2; j++) {
        g_SetupBlock.vsResults1[j].wins[0] = 0;
        g_SetupBlock.vsResults1[j].wins[1] = 0;
        g_SetupBlock.vsResults1[j].wins[2] = 0;
        g_SetupBlock.vsResults1[j].wins[3] = 0;
    }
    g_SetupBlock.vsCount2 = 0;
    for (j = 0; j < 2; j++) {
        g_SetupBlock.vsResults2[j].wins[0] = 0;
        g_SetupBlock.vsResults2[j].wins[1] = 0;
        g_SetupBlock.vsResults2[j].wins[2] = 0;
        g_SetupBlock.vsResults2[j].wins[3] = 0;
    }
}
#else
INCLUDE_ASM("asm/ovl/init/nonmatchings/init", Setup_SetDefaults);
#endif

/* A column of the UEP Systems logo that flies to its place */
typedef struct {
    s32 x;
    s32 y;
    s32 angle; /* these are how it begins; it ends as a column of the logo */
    s32 size;  /* 0x100 = 1 */
} Particle;

extern s32 Pad_Read(s32 port, u8 *info); /* read pad */
extern s32 File_Load(char *name, void **out, s32 high); /* load a file */
extern s32 Heap_Free(void *ptr); /* heap free */
extern void Sound_LoadFromMemory(); /* sound: load a VAB */
extern void Sound_PlayPhraseOn(); /* sound: key on */
extern char g_PresentsFile[]; /* "\\ETC\\PRESENTS.DAT" */
extern char g_UepSoundFile[]; /* "\\SOUND\\ETC\\UEP.VB;1" */
s32 Particles_SetUp(Particle *p, s32 *gap, s32 n);
void Palette_Invert(void);
s32 Image_LoadBlended(u16 *p, s32 x, s32 y, s32 cx, s32 cy);
s32 Lzp_Unpack(u8 *src, u8 **out);

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but not yet
   compared byte for byte (772 instructions; the original keeps many locals in
   stack slots). */
/* The opening at 640x480: "Sony Computer Entertainment America Presents" shows,
   then 320 particles (Particles_SetUp) fly in and become the UEP Systems logo, then
   everything fades out. With `skippable`, a button press ends it; returns 1
   if it was skipped */
s32 Logos_Show(s32 skippable) {
    u8 *prims[2];
    u_long ot[2];
    DRAWENV draw;
    DISPENV disp;
    RECT r;
    u32 *dat;
    u8 *logo;
    u8 *text;
    s32 gap;
    void *vb;
    s32 buf;
    u32 prev;
    u32 pad;
    s32 frame;
    s32 skipped;
    Particle *parts;
    Particle *pt;
    s32 dur;
    s32 t;
    s32 end;
    s32 i;
    s32 age;
    s32 rem;
    s32 size;
    s32 ang;
    s32 w;
    s32 h;
    s32 dx;
    s32 dy;
    s32 n;
    s32 x;
    s32 c;
    u8 *p;
    POLY_FT4 *poly;
    SPRT *sprt;
    DR_TPAGE *tp;
    u_long *o;

    File_Load(g_PresentsFile, (void **)&dat, 0);
    buf = 0;
    prev = -1;
    frame = 0;
    skipped = 0;
    Lzp_Unpack((u8 *)dat + dat[1] * 4, &logo);
    Lzp_Unpack((u8 *)dat + dat[3] * 4, &text);
    Image_LoadBlended((u16 *)logo, 0x300, 0x1FD, 0x280, 0x100);
    Image_LoadBlended((u16 *)text, 0x300, 0x1FF, 0x280, 0);
    Heap_Free(dat);
    DrawSync(0);
    Heap_Free(logo);
    t = -0x87;
    Heap_Free(text);
    Palette_Invert();
    parts = Heap_Alloc(0x1400);
    dur = Particles_SetUp(parts, &gap, 320);
    File_Load(g_UepSoundFile, &vb, 0);
    Sound_LoadFromMemory(0, -1, vb, 0);
    SetDefDrawEnv(&draw, 0, 0, 640, 480);
    draw.r0 = draw.g0 = draw.b0 = 0;
    draw.isbg = 1;
    SetDefDispEnv(&disp, 0, 0, 640, 480);
    disp.screen.h = 0xEF;
    disp.screen.y = 0;
    prims[0] = Heap_Alloc(0x10000);
    prims[1] = Heap_Alloc(0x10000);
    r.w = 640;
    r.x = 0;
    r.y = 0;
    r.h = 512;
    ClearImage(&r, 0, 0, 0);
    DrawSync(0);
    PutDispEnv(&disp);
    PutDrawEnv(&draw);
    VSync(0);
#ifdef PORT
    if (port_skip_sony_presents()) { /* cb2.ini: begin with the particles */
        frame = 0x87;
        t = 0;
    }
#endif
    /* the frame when the particles have all arrived */
    while (frame <= gap * 20 + dur / 16 + 0x10E) {
#ifdef PORT
        if (port_skip_uep_systems() && frame >= 0x87) { /* cb2.ini: end before the particles */
            break;
        }
#endif
        pad = Pad_Read(0, 0);
        if (skippable != 0 && ((pad ^ (prev & pad)) & 0x940)) {
            skipped = 1;
            break;
        }
        prev = pad;
        end = dur / 16 + gap * 20 + 0x87;
        if (frame == end) {
            Sound_PlayPhraseOn(0x20000, 0);
        }
        p = prims[buf];
        o = &ot[buf];
        ClearOTag(o, 1);
        /* particles */
        if (frame >= 0x88) {
            pt = parts;
            age = t * 16;
            for (i = 0; i < 320; i++) {
                if (age >= 0 && dur >= age) {
                    rem = dur - age;
                    size = pt->size + (0x100 - pt->size) * age / dur;
                    ang = pt->angle * rem / dur;
                    h = rcos(ang) * size;
                    w = rsin(ang) * size;
                    poly = (POLY_FT4 *)p;
                    setPolyFT4(poly);
                    poly->r0 = poly->g0 = poly->b0 = ((age + 1) << 7) / (dur + 1);
                    poly->x0 = pt->x + (i - (pt->x - 160)) * age / dur - (w >> 12) / 2;
                    poly->x1 = poly->x0 + (w >> 12);
                    poly->y0 = pt->y + (240 - pt->y) * age / dur - (h >> 12) / 2;
                    poly->y1 = poly->y0 + (h >> 12);
                    dx = poly->x0 - poly->x1;
                    if (dx < 0) {
                        dx = -dx;
                    }
                    dy = poly->y0 - poly->y1;
                    if (dy < 0) {
                        dy = -dy;
                    }
                    p += sizeof(POLY_FT4);
                    if (dy < dx) {
                        poly->x2 = poly->x0;
                        poly->x3 = poly->x1;
                        poly->y3 = poly->y1 + 2;
                        poly->y2 = poly->y0 + 2;
                    } else {
                        poly->x2 = poly->x0 + 2;
                        poly->x3 = poly->x1 + 2;
                        poly->y2 = poly->y0;
                        poly->y3 = poly->y1;
                    }
                    poly->u0 = poly->u1 = poly->u2 = poly->u3 = i % 256;
                    poly->v1 = poly->v3 = 0xFF;
                    poly->v0 = poly->v2 = 0;
                    poly->clut = 0x7FB0;
                    poly->tpage = getTPage(0, 2, i / 4 + 640, 0);
                    setSemiTrans(poly, 1);
                    addPrim(o, poly);
                }
                age -= gap;
                pt++;
            }
        }
        /* the Sony text, in 256-wide strips */
#ifdef PORT
        if (frame < 0x96 && !port_skip_sony_presents()) {
#else
        if (frame < 0x96) {
#endif
            c = (frame + 1) * 8;
            n = 640;
            do {
                sprt = (SPRT *)p;
                setSprt(sprt);
                sprt->x0 = 640 - n;
                sprt->y0 = 200;
                sprt->w = (n > 256) ? 256 : n;
                sprt->h = 0x50;
                sprt->u0 = 0;
                sprt->v0 = 0;
                if (frame < 15) {
                    sprt->r0 = sprt->g0 = sprt->b0 = c;
                } else {
                    sprt->r0 = sprt->g0 = sprt->b0 = 0x80;
                }
                sprt->clut = 0x7F70;
                setSemiTrans(sprt, 1);
                addPrim(o, sprt);
                tp = (DR_TPAGE *)(p + sizeof(SPRT));
                p = (u8 *)(tp + 1);
                SetDrawTPage(tp, 0, 0, getTPage(0, 1, (640 - n) / 4 + 640, 256));
                addPrim(o, tp);
                if (n <= 256) {
                    n = 0;
                } else {
                    n -= 256;
                }
            } while (n > 0);
        }
        /* the UEP Systems logo, as far as the particles have arrived */
        n = (t * 16 - dur) / gap;
        if (n > 320) {
            n = 320;
        }
        x = 0;
        if (n > 0) {
            do {
                sprt = (SPRT *)p;
                setSprt(sprt);
                sprt->w = (n + 2 <= 256) ? n + 2 : 256;
                sprt->x0 = x + 160;
                sprt->h = 0x100;
                sprt->y0 = 0x70;
                sprt->u0 = 0;
                sprt->v0 = 0;
                end = dur / 16 + gap * 20 + 0x87;
                if (frame >= end + 120) {
                    if (frame < end + 135) {
                        c = (end - t + 1) * 8;
                    } else {
                        c = 0;
                    }
                } else {
                    c = 0x80;
                }
                sprt->r0 = sprt->g0 = sprt->b0 = c;
                sprt->clut = 0x7FF0;
                addPrim(o, sprt);
                tp = (DR_TPAGE *)(p + sizeof(SPRT));
                p = (u8 *)(tp + 1);
                SetDrawTPage(tp, 0, 0, getTPage(0, 1, x / 4 + 640, 0));
                x += 256;
                addPrim(o, tp);
                n -= 256;
            } while (n > 0);
        }
        /* background: fades to white when the particles start, back to black
           at the end */
        if (frame >= 0) {
            if (frame >= 0x87) {
                c = frame - 0x86;
                if (frame >= 0x96) {
                    end = dur / 16 + gap * 20 + 0x87;
                    if (frame >= end + 120) {
                        if (frame < end + 135) {
                            c = end - t + 1;
                            draw.r0 = draw.g0 = draw.b0 = c * 0xFF / 16;
                        } else {
                            draw.r0 = draw.g0 = draw.b0 = 0;
                        }
                    } else {
                        draw.r0 = draw.g0 = draw.b0 = 0xFF;
                    }
                } else {
                    draw.r0 = draw.g0 = draw.b0 = c * 0xFF / 16;
                }
            } else {
                draw.r0 = draw.g0 = draw.b0 = 0;
            }
        }
        VSync(0);
        ResetGraph(1);
        PutDrawEnv(&draw);
        DrawOTag(o);
        buf = (buf + 1) % 2;
        t++;
        frame++;
    }
    DrawSync(0);
    SpuSetKey(0, 0x20000);
    Heap_Free(prims[0]);
    Heap_Free(prims[1]);
    Heap_Free(parts);
    SetDefDispEnv(&disp, 0, 0, 320, 240);
    VSync(0);
    SetDispMask(0);
    PutDispEnv(&disp);
    r.w = 320;
    r.x = 0;
    r.y = 0;
    r.h = 512;
    ClearImage(&r, 0, 0, 0);
    DrawSync(0);
    SetDispMask(1);
    return skipped;
}
#else
INCLUDE_ASM("asm/ovl/init/nonmatchings/init", Logos_Show);
#endif

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but not yet
   compiled to the same bytes: its switch needs a jump table, which the
   original keeps in INIT's data section (jtbl_8005CC04), not in .rodata. */
/* Set up n particles in one of 7 patterns, picked from the frame counter:
   circles, lines, waves, random spray. *gap: how long after one the
   next starts (8-11), returns how long each flies, both in 1/16 of a frame */
s32 Particles_SetUp(Particle *p, s32 *gap, s32 n) {
    s32 seed;
    s32 i;
    s32 frames;
    s32 a;
    s32 b;
    s32 r;

    *gap = 11;
    seed = VSync(-1);
    seed += VSync(1);
    frames = 0x3C0;
    switch (seed % 7) {
        case 1:
            *gap = 10;
            frames = 0x460;
            a = seed * 19;
            for (i = 0; i < n; i++) {
                p->x = (rsin((seed << 12) / 48) * 384 >> 12) + 320;
                p->y = (rcos((seed << 12) / 34) * 384 >> 12) + 240;
                seed++;
                p->angle = rsin(a);
                a += 19;
                p->size = 0x200;
                p++;
            }
            break;
        case 2:
            *gap = 9;
            frames = 800;
            for (i = 0; i < n; i++) {
                p->x = i - (frames / *gap - 160);
                p->y = 240;
                p->angle = 0x1000;
                p->size = 0x200;
                p++;
            }
            break;
        case 3:
            *gap = 9;
            frames = 800;
            r = rand() % 2;
            for (i = 0; i < n; i++) {
                p->x = n - (i - 160);
                p->y = 240;
                p->angle = 0;
                p->size = r << 9;
                p++;
            }
            break;
        case 4:
            *gap = 9;
            frames = 0x370;
            for (i = 0; i < n; i++) {
                p->x = i - (frames / *gap - 160);
                p->y = 240;
                if (i & 1) {
                    p->angle = 0x400;
                } else {
                    p->angle = -0x400;
                }
                p->size = 0x200;
                p++;
            }
            break;
        case 5:
            *gap = 9;
            frames = 800;
            a = seed * 57;
            for (i = 0; i < n; i++) {
                p->x = i + ((rsin(a) >> 5) + 160);
                a += 57;
                p->y = 240;
                p->angle = 0;
                p->size = 0x200;
                p++;
            }
            break;
        case 6:
            *gap = 9;
            frames = 800;
            a = seed * 57;
            b = seed * 72;
            for (i = 0; i < n; i++) {
                p->x = i + ((rsin(a) >> 5) + 160);
                p->y = (rsin(b) >> 5) + 240;
                b += 72;
                a += 57;
                p->angle = 0;
                p->size = 0x200;
                p++;
            }
            break;
        default:
            *gap = 8;
            for (i = 0; i < n; i++) {
                p->x = rand() % 640;
                p->y = rand() % 480;
                p->angle = rand() % 0x2000 - 0x1000;
                p->size = rand() % 0x200 + 4;
                p++;
            }
            break;
    }
    return frames;
}
#else
INCLUDE_ASM("asm/ovl/init/nonmatchings/init", Particles_SetUp);
#endif

/* Invert the colours of the 256-colour palette at (768, 511) in VRAM and store
   the result at (768, 510); black (0) stays transparent */
void Palette_Invert(void) {
    RECT r;
    u16 clut[256];
    s32 i;

    r.x = 0x300;
    r.y = 0x1FF;
    r.w = 0x100;
    r.h = 1;
    StoreImage(&r, (u_long *)clut);
    DrawSync(0);
    for (i = 0; i < 256; i++) {
        if (clut[i] != 0) {
            clut[i] = (0x7FFF - (clut[i] & 0x7FFF)) | 0x8000;
        }
    }
    r.x = 0x300;
    r.y = 0x1FE;
    r.w = 0x100;
    r.h = 1;
    LoadImage(&r, (u_long *)clut);
    DrawSync(0);
}

/* Upload a packed image like Image_LoadAt (header, two rectangles, pixels),
   setting the semi-transparency bit of every non-black pixel first */
s32 Image_LoadBlended(u16 *p, s32 x, s32 y, s32 cx, s32 cy) {
    RECT r[2];
    s32 n;
    s32 i;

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
        for (i = 0; i < r[0].w * r[0].h; i++) {
            if (p[i] != 0) {
                p[i] |= 0x8000;
            }
        }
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

/* Unpack "LzP1" data (header: magic, unpacked size) into a new heap block,
   stored in *out. A byte with the top bit set copies 2..65 bytes from up to 512
   bytes back; otherwise 1..128 literal bytes follow. Returns the size, -1 if
   not LzP data or out of memory, -2 for another LzP version */
s32 Lzp_Unpack(u8 *src, u8 **out) {
    u32 size;
    u32 done;
    u8 *dst;
    u8 *from;
    u8 c;
    u16 len;
    s32 i;

    if (src[0] != 'L') {
        return -1;
    }
    if (src[1] != 'z') {
        return -1;
    }
    if (src[2] != 'P') {
        return -1;
    }
    if (src[3] != '1') {
        return -2;
    }
    size = *(u32 *)(src + 4);
    dst = Heap_Alloc(size + 0x400);
    if (dst == NULL) {
        return -1;
    }
    src += 8;
    *out = dst;
    for (done = 0; done < size; done += len) {
        c = *src++;
        if (c & 0x80) {
            from = dst - ((*src++ | ((c << 8) & 0x100)) + 1);
            len = ((c >> 1) & 0x3F) + 2;
            for (i = 0; i < len; i++) {
                *dst++ = *from++;
            }
        } else {
            len = (c & 0x7F) + 1;
            for (i = 0; i < len; i++) {
                *dst++ = *src++;
            }
        }
    }
    return size;
}

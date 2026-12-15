/* Loads the files of a race by its course, riders, boards and mode. Part of src/game.c. */

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly. */
/* RaceFiles_LoadChamp - race file loader. NEAR MATCH: 2 words differ (same size, 310).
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
/* Race file loader (RaceFiles_LoadChamp) */
typedef struct { char *p[10]; } NameTbl10;
typedef struct { s32 v[6]; } IdTbl6;
typedef struct { s32 v[4]; } IdTbl4;
typedef struct {
    /* pointers of 4 bytes (FROM32) */
    u8 pad0[0xC];
    s32 f0C;
    s32 f10;
    s32 f14; /* overlay/data load address */
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
} RaceFiles;
extern NameTbl10 g_ChampRaceCourseFiles;
extern NameTbl10 g_OtherCourseFiles;
extern NameTbl10 g_ChampRaceLoadFiles;
extern IdTbl6 g_ChampRaceRiderFiles;
extern IdTbl4 g_OtherRiderFiles;
extern RECT g_ImageKeepArea1;
extern RECT g_ImageKeepArea2;
extern char g_EffectFile[];
extern char g_EffectFileS1[];
extern s32 Image_LoadFile(char *name);
extern s32 File_LoadTo(char *name, u_long *buf);

#ifdef PORT
s32 port_rival_wear(s32 player, s32 rider, s32 jacket, s32 trousers); /* port/rivals.c */
void port_own_clothes_wear(s32 player, s32 rider, s32 *jacket, s32 *trousers); /* port/own_clothes.c */

/* The clothes of one of the first four riders, or of a rival in the place of one: then those loaded here do not
   matter (port/rivals.c). Jackets 3 to 5 are the extra suits of riders 2 and 3,
   which the PS1 has in place of the others after a code */
static s32 Clothes_File(s32 player, s32 rider, s32 jacket, s32 trousers) {
    port_own_clothes_wear(player, rider, &jacket, &trousers);
    if (port_rival_wear(player, rider, jacket, trousers)) {
        jacket = trousers = 0;
    }
    if (jacket >= 3) {
        return rider == 2 || rider == 3 ? 0xDE + (rider - 2) * 3 + jacket - 3 : 0xB4 + rider * 9;
    }
    return 0xB4 + rider * 9 + jacket * 3 + trousers;
}
#endif

/* Queue the files for a race: course, board textures (patched into VRAM through a
   temporary copy), and the mode's extra files. mode 0/1/2 */
void RaceFiles_LoadChamp(RaceFiles *rf, s16 *setup, s32 stage, s32 mode) {
    NameTbl10 courseTex;
    NameTbl10 courseTex2;
    NameTbl10 loadFiles;
    IdTbl6 riderFiles;
    IdTbl4 riderFiles2;
    RECT r1;
    RECT r2;
    s32 rider;
    s32 courseFile;
    s32 setFile;
    s32 extraFile;
    u_long *buf;
    RECT *rect;
    u_long *img;
    s32 clothes;
    s32 tex2File;
    s32 tex3File;
    s32 course;

    course = setup[10];
    clothes = setup[2] * 3 + setup[3];
    rider = setup[0];
    courseTex = g_ChampRaceCourseFiles;
    courseTex2 = g_OtherCourseFiles;
    loadFiles = g_ChampRaceLoadFiles;
    riderFiles = g_ChampRaceRiderFiles;
    riderFiles2 = g_OtherRiderFiles;
    r1 = g_ImageKeepArea1;
    r2 = g_ImageKeepArea2;
    courseFile = course + 0xEF;
    setFile = rider * 9 + 0xB4 + clothes;
#ifdef PORT
    setFile = Clothes_File(0, rider, setup[2], setup[3]);
#endif
    extraFile = g_GoofyRiders[rider] * 4 + 0xE8;
    tex3File = stage + 0x137;
    tex2File = stage + 0x12D;
    buf = Heap_Alloc(r2.w * 2 * r2.h * 2);
    if (mode < 0) {
        goto other;
    }
    if (mode < 2) {
        rect = &r1;
        StoreImage(rect, buf);
        DrawSync(0);
        Image_LoadFile(courseTex.p[stage]);
        Image_LoadFile(g_EffectFile);
        Image_LoadFile(g_EffectFileS1);
        LoadImage(rect, buf);
        DrawSync(0);
    } else {
    other:
        rect = &r2;
        StoreImage(rect, buf);
        DrawSync(0);
        Image_LoadFile(courseTex2.p[stage]);
        LoadImage(rect, buf);
        DrawSync(0);
        File_Read(0x90, NULL, NULL, 0x104);
    }
    Heap_Free(buf);
    rf->f14 = 0x80195394;
    File_Read(courseFile, NULL, &rf->f0C, 1);
    switch (mode) {
    case 0:
        File_Read(extraFile, FROM32(void *, rf->f14), NULL, 1);
        /* fall through */
    case 1:
        File_Read(riderFiles.v[rider], NULL, &rf->f10, 1);
        rf->f1C = rf->f14 - 0xF000;
        File_LoadTo(loadFiles.p[stage], FROM32(u_long *, rf->f1C));
        if (mode == 1) {
            DrawSync(0);
            img = FROM32(u_long *, rf->f1C);
            Image_LoadTim((u16 *)(img + img[1]));
            Image_LoadTim((u16 *)(img + img[2]));
            DrawSync(0);
        }
        break;
    case 2:
        File_Read(riderFiles2.v[rider], NULL, &rf->f10, 1);
        File_Read(g_SetupBlock.hardMode != 0 ? tex3File : tex2File, NULL, &rf->f18, 1);
        break;
    }
    File_Read(setFile, NULL, &rf->f24, 1);
    File_Read(0xE4, NULL, &rf->f20, 1);
    if (mode == 2) {
        File_Read(0x91, NULL, &rf->f28, 1);
    }
}
#else
INCLUDE_ASM("asm/nonmatchings/game", RaceFiles_LoadChamp);
#endif

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly. */
/* RaceFiles_LoadTwo - two-player race file loader. NEAR MATCH: same size (311) and
 * frame; the instruction order matches almost everywhere. Left (115 words, nearly
 * all register numbers): the original puts rf in s1, ch1/ch2 in s2/s3 and setup in
 * s4; GCC here gives ch1/ch2 s1/s2, setup s3, rf s4. Also small delay-slot
 * differences in the "default" character case.
 * Keys found: read all setup fields into temps first; compute the three course
 * file numbers BEFORE rand() (they live in saved registers across the call);
 * `g_GoofyRiders[ch1] * 4 + 0xE5 + r % 4`; who = (x == 0 || x == 1) ? 0 : x != 3
 * (folds to sltiu). The types/externs block must go into game.c with it. */
/* Two-player race file loader (RaceFiles_LoadTwo) */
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
    /* pointers of 4 bytes (FROM32) */
    u8 pad0[0xC];
    s32 f0C;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
    u32 f2C;
} RaceFiles2;
extern FileIds5 g_RiderModelFiles2;

/* Queue the files for a two-player race: course, both characters and boards,
   and each player's character voice/extra file */
void RaceFiles_LoadTwo(RaceFiles2 *rf, RaceSetup2 *setup) {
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
#ifndef PORT
    s32 c;
#endif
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
    ids7 = g_RiderModelFiles;
    ids5 = g_RiderModelFiles2;
    set1 = ch1 * 9 + 0xB4 + (b1 * 3 + c1);
    set2 = ch2 * 9 + 0xB4 + (b2 * 3 + c2);
#ifdef PORT
    set1 = Clothes_File(0, ch1, b1, c1);
    set2 = Clothes_File(1, ch2, b2, c2);
#endif
    courseFile = course + 0xEF;
    course3File = course + 0x11B;
    courseMusic = course + 0x101;
    r = rand();
    extraFile = g_GoofyRiders[ch1] * 4 + 0xE5 + r % 4;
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

    who = (g_LinkState == 0 || g_LinkState == 1) ? 0 : g_LinkState != 3;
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
#ifndef PORT
        if (rf->f2C < 2 && g_SetupBlock.extraClothes != 0) {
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
#endif
        break;
    }
    File_Read(f, NULL, &rf->f24, 1);

    who = g_LinkState != 2;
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
#ifndef PORT
        if (rf->f2C < 2 && g_SetupBlock.extraClothes != 0) {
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
#endif
        break;
    }
    File_Read(f, NULL, &rf->f28, 1);
    File_Read(0xE4, NULL, &rf->f20, 1);
}
#else
INCLUDE_ASM("asm/nonmatchings/game", RaceFiles_LoadTwo);
#endif

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly. */
/* RaceFiles_Load - race file loader. NEAR MATCH (same size; 23 words differ).
 * Only register allocation differs: in the original, setup->jacket is loaded into
 * v1 and the u4*3+u6 sum is built in v0; here it is the other way round.
 * Lessons found while matching: each switch case calls File_Read itself, the
 * sums are grouped as course*9 + (...) and table*4 + (rand()%4 + 0xE5), the
 * constant 0xED needs its own variable (kept in s5), and the last switch needs
 * its own variable. Needs RaceSetup / FileIds7 / g_GoofyRiders from src/game.c. */
#ifdef PORT
/* port/own_course.c: part 0 (the course) or 1 (its texture sheet) of a course of the player's own, else -1 */
s32 port_own_course_file(s32 course, s32 part, const void **data);
#endif
/* Load the files for a race: course `course`, the rider and mode in `setup` */
void RaceFiles_Load(GameState *state, RaceSetup *setup, s32 course) {
    s32 rider;
    s32 u4;
    s32 u6;
    FileIds7 tbl;
    s32 courseFile;
    s32 id;
    s32 extra;
    s32 variant;
    s32 base;
    s32 last;

    rider = setup->rider;
    u4 = setup->jacket;
    u6 = setup->trousers;
    tbl = g_RiderModelFiles;
    courseFile = course + 0xEF;
    id = course + 0x101;
    extra = u4 * 3 + u6 + 0xB4 + rider * 9;
#ifdef PORT
    extra = Clothes_File(0, rider, u4, u6);
#endif
    variant = g_GoofyRiders[rider] * 4 + (rand() % 4 + 0xE5);
#ifdef PORT
    {
        const void *own;
        s32 n = port_own_course_file(course, 1, &own);
        u16 *img = n > 0 ? Heap_AllocHigh(n) : NULL;
        if (img) {
            __builtin_memcpy(img, own, n);
            Image_Load(img);
            DrawSync(0);
            Heap_Free(img);
        } else {
            File_Read(id, 0, NULL, 0x104);
        }
    }
#else
    File_Read(id, 0, NULL, 0x104);
#endif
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
#ifdef PORT
    {
        const void *own;
        s32 n = port_own_course_file(course, 0, &own);
        void *at = n > 0 ? Heap_Alloc(n) : NULL;
        if (at) {
            __builtin_memcpy(at, own, n);
            state->files[0] = TO32(at);
        } else {
            File_Read(courseFile, 0, &state->files[0], 1);
        }
    }
#else
    File_Read(courseFile, 0, &state->files[0], 1);
#endif
    File_Read(tbl.v[rider], 0, &state->files[1], 1);
    switch (setup->mode) {
        case 6:
            File_Read(variant, 0, &state->files[2], 1);
            break;
        case 8:
            if (rider < 6) {
                File_Read(variant, 0, &state->files[2], 1);
                break;
            }
            File_Read(base, 0, &state->files[3], 1);
            break;
        default:
            File_Read(variant, 0, &state->files[2], 1);
            File_Read(base, 0, &state->files[3], 1);
            break;
    }
    switch (rider) {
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
#ifndef PORT
            if (g_SetupBlock.extraClothes != 0) {
                switch (rider) {
                    case 2:
                        last = setup->jacket + 0xDE;
                        break;
                    case 3:
                        last = setup->jacket + 0xE1;
                        break;
                }
            }
#endif
            break;
    }
    File_Read(last, 0, &state->files[5], 1);
    File_Read(0xE4, 0, &state->files[4], 1);
}
#else
INCLUDE_ASM("asm/nonmatchings/game", RaceFiles_Load);
#endif

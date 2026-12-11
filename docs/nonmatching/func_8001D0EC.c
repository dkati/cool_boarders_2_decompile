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

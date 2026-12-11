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
            func_8001EC78(img + img[1]);
            func_8001EC78(img + img[2]);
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

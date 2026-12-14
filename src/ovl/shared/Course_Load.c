extern s16 g_GoofyRiders[];
extern s32 Image_LoadTimAt(u16 *p, s32 cx, s32 cy, s32 x, s32 y);
extern s32 Image_LoadAt(u16 *p, s32 x, s32 y, s32 cx, s32 cy);
extern s32 Heap_Free(void *ptr);
extern u8 Pack_Open(u8 *h);
extern void Rider_MirrorPictures(s32 a, s32 b);
extern s32 Anim_Relocate();
extern void Walls_Set();
extern s32 Course_AllocParts(void);
extern void GsMapModelingData();
extern void GsLinkObject4();
extern u8 *g_RiderModel;
extern u8 *g_RiderModel2nd;
extern u8 *g_AnimationsFile;
extern u8 *g_Animations2nd;
extern u8 *g_Animations;
extern u8 *g_CourseFile;
extern u8 *g_PieceModels, *g_CourseHead, *g_CourseWalls;
extern u8 *g_ArrowModel;
extern u8 *g_CourseExtraModel;
extern u8 *g_FlyerModel;
extern u32 g_ArrowObject[];
extern u8 g_ArrowPlace[];
extern u8 *g_ArrowPlaceUsed;
extern u32 *g_CoursePictures;

#ifdef PORT
void port_own_board_load(s32 player, s32 cx, s32 cy, s32 x, s32 y);
void port_other_board_load(s32 player, s32 n, s32 cx, s32 cy, s32 x, s32 y); /* port/killing_session.c */
u8 *port_rival_model(s32 player, u8 *loaded);
#endif

#ifdef NON_MATCHING
/* Course start-up (race modes): like the hp/omt one (Course_Load2) plus
   a second course texture. Uploads both riders' boards and palettes to
   VRAM, frees the files, relocates the course packs, maps and links the
   course models and picks what else the course has (a flying
   object, pictures that change). */
s32 Course_Load(u8 *f, s16 *pl) {
    s32 course = pl[10];
    s32 b1 = pl[4] + 4;
    s32 b2 = pl[9] + 4;
    s32 c1 = (s16)(pl[1] / 3) + 1;
    s32 c2 = (s16)(pl[6] / 3) + 1;
    s32 alt1 = -(g_GoofyRiders[pl[0]] != 0);
    s32 alt2 = -(g_GoofyRiders[pl[5]] != 0);
    u32 *t;
    u8 *h, *l;
    s32 i, n;
#ifndef PORT
    RECT r;
#endif

    Image_LoadAt(FROM32(u16 *, *(s32 *)(f + 0x24)), 0x300, 0x1ED, 0x240, 0);
    DrawSync(0);
    Image_LoadAt(FROM32(u16 *, *(s32 *)(f + 0x28)), 0x300, 0x1F4, 0x260, 0);
    DrawSync(0);
    Heap_Free(FROM32(void *, *(s32 *)(f + 0x24)));
    Heap_Free(FROM32(void *, *(s32 *)(f + 0x28)));
    t = FROM32(u32 *, *(s32 *)(f + 0x20));
    *(s32 *)(f + 0x24) = 0;
    *(s32 *)(f + 0x28) = 0;
    Pack_Open((u8 *)t);
    if (pl[0] != 5) {
        Image_LoadTimAt(FROM32(u16 *, t[b1]), 0x300, 0x1EF, 0x200, 0);
        DrawSync(0);
        if (c1 < 4) {
            Image_LoadTimAt(FROM32(u16 *, t[c1]), 0x300, 0x1F0, 0x200, 0x80);
            DrawSync(0);
        }
    }
    if (pl[5] != 5) {
        Image_LoadTimAt(FROM32(u16 *, t[b2]), 0x300, 0x1F6, 0x200, 0x40);
        DrawSync(0);
        if (c2 < 4) {
            Image_LoadTimAt(FROM32(u16 *, t[c2]), 0x300, 0x1F7, 0x220, 0x80);
            DrawSync(0);
        }
    }
    Heap_Free(FROM32(void *, *(s32 *)(f + 0x20)));
    *(s32 *)(f + 0x20) = 0;
#ifdef PORT /* the boards of the board editor: port/own_boards.c */
    if (pl[4] == 0x17 && pl[0] != 5) {
        port_own_board_load(0, 0x300, 0x1EF, 0x200, 0);
    }
    if (pl[0] != 5) {
        port_other_board_load(0, pl[4], 0x300, 0x1EF, 0x200, 0);
    }
    if (pl[9] == 0x17 && pl[5] != 5) {
        port_own_board_load(1, 0x300, 0x1F6, 0x200, 0x40);
    }
    if (pl[5] != 5 && g_Setup->mode == 3) {
        port_other_board_load(1, pl[9], 0x300, 0x1F6, 0x200, 0x40);
    }
#else
    if (pl[4] == 0x17) {
        r.x = 0x300;
        r.y = 0x1EF;
        r.w = 0x100;
        r.h = 1;
        LoadImage(&r, (u_long *)0x801F1E00);
        r.x = 0x200;
        r.y = 0;
        r.w = 0x40;
        r.h = 0x40;
        LoadImage(&r, (u_long *)0x801F2000);
    }
#endif
    Rider_MirrorPictures(alt1, alt2);
    g_RiderModel = FROM32(u8 *, *(s32 *)(f + 0x10));
    g_RiderModel2nd = FROM32(u8 *, *(s32 *)(f + 0x14));
#ifdef PORT /* port/rivals.c: the model and the clothes of a rival */
    g_RiderModel = port_rival_model(0, g_RiderModel);
    g_RiderModel2nd = port_rival_model(1, g_RiderModel2nd);
#endif
    g_AnimationsFile = FROM32(u8 *, *(s32 *)(f + 0x18));
    Pack_Open(g_AnimationsFile);
    g_Animations2nd = FROM32(u8 *, *(s32 *)(f + 0x1C));
    Pack_Open(g_Animations2nd);
    g_Animations = g_AnimationsFile;
    if (g_AnimationsFile != NULL && (n = g_AnimationsFile[3]) != 0) {
        for (i = 1; i <= n; i++) {
            Anim_Relocate(FROM32(void *, ((s32 *)g_Animations)[i]));
        }
    }
    if (g_Animations2nd != NULL && (n = g_Animations2nd[3]) != 0) {
        for (i = 1; i <= n; i++) {
            Anim_Relocate(FROM32(void *, ((s32 *)g_Animations2nd)[i]));
        }
    }
    g_CourseFile = FROM32(u8 *, *(s32 *)(f + 0xC));
    Pack_Open(g_CourseFile);
    h = g_CourseFile;
    g_PieceModels = FROM32(u8 *, *(s32 *)(h + 4));
    g_CourseHead = FROM32(u8 *, *(s32 *)(h + 8));
    g_CourseWalls = FROM32(u8 *, *(s32 *)(h + 0xC));
    Walls_Set(FROM32(u8 *, *(s32 *)(h + 8)), FROM32(void *, *(s32 *)(h + 0xC)));
    g_ArrowModel = FROM32(u8 *, *(s32 *)(g_CourseFile + 0x18));
    GsMapModelingData(g_ArrowModel + 4);
    GsLinkObject4(g_ArrowModel + 0xC, g_ArrowObject, 0);
    g_ArrowPlaceUsed = g_ArrowPlace;
#ifdef PORT
    g_ArrowObject[1] = TO32(g_ArrowPlace); /* the PS1 has both at one place */
#endif
    g_ArrowObject[0] = 0;
    g_CourseExtraModel = FROM32(u8 *, *(s32 *)(g_CourseFile + 0x14));
    GsMapModelingData(g_CourseExtraModel + 4);
    l = NULL;
    switch (course) {
    case 9:
        g_CoursePictures = FROM32(u32 *, *(s32 *)(g_CourseFile + 0x10));
        break;
    case 13:
        g_CoursePictures = FROM32(u32 *, *(s32 *)(g_CourseFile + 0x6C));
        break;
    case 3:
    case 4:
        g_CoursePictures = NULL;
        l = FROM32(u8 *, *(s32 *)(g_CourseFile + 0x10));
        break;
    default:
        g_CoursePictures = NULL;
        break;
    }
    g_FlyerModel = l;
    if (g_FlyerModel != NULL) {
        GsMapModelingData(g_FlyerModel + 4);
    }
    return Course_AllocParts();
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Course_Load);
#endif

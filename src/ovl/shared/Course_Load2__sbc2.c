extern s16 g_GoofyRiders[];
extern s32 Image_LoadTimAt(u16 *p, s32 cx, s32 cy, s32 x, s32 y);
extern s32 Image_LoadAt(u16 *p, s32 x, s32 y, s32 cx, s32 cy);
extern s32 Heap_Free(void *ptr);
extern u8 Pack_Open(u8 *h);
extern s32 Anim_Relocate();
extern void Walls_Set();
extern s32 Course_AllocParts(void);
extern void GsMapModelingData();
extern u8 *g_CourseFile;
extern u8 *g_PieceModels2, *g_CourseHead2;
extern u8 *g_FlyerModel;
extern u32 *g_CoursePictures;
extern void GsLinkObject4();
extern u32 g_ArrowObject2[];
extern u8 g_ArrowPlace2[];
extern s32 Image_Load();
extern void Rider_MirrorBoard(); /* called with both values, uses the first */
extern void Racer_LoadBoard(s32 slot, s32 board, u32 *t, s32 a);
extern void Track_Set();
extern s32 *g_RacerAnimations;
extern s32 g_UnusedAnimation;
extern u8 *g_RacerCourseWalls;
extern s32 *g_RacerModels;
extern u8 *g_RacerAnimationsFile, *g_RacerArrowModel, *g_RacerArrowPlace, *g_CourseExtraModel3;

#ifdef PORT
void port_own_board_load(s32 player, s32 cx, s32 cy, s32 x, s32 y);
void port_other_board_load(s32 player, s32 n, s32 cx, s32 cy, s32 x, s32 y); /* port/killing_session.c */
s32 port_rival_look(s32 who);
void port_rival_racers(s32 *models);
u8 *port_guest_moves(void); /* port/rival_guests.h */
static s32 *g_RacerAnimations2nd; /* Snowman's, when the player is Snowman */
#endif

#ifdef NON_MATCHING
/* Course start-up, like the HP and OMT one in Course_Load2.c, but
   rider 1's colours go to a place of their own and the boards of the other
   seven riders are loaded too */
s32 Course_Load2(u8 *f, s16 *pl) {
    s32 course = pl[10];
    s32 board = pl[4] + 4;
    s32 alt1 = -(g_GoofyRiders[pl[0]] != 0);
    s32 alt2 = -(g_GoofyRiders[pl[5]] != 0);
    u32 *t;
    u8 *h;
    s32 i, n;
#ifndef PORT
    RECT r;
#endif

    Image_LoadAt(FROM32(u16 *, *(s32 *)(f + 0x24)), 0x300, 0x1ED + pl[0] * 2, 0x200 + pl[0] * 0x20, 0);
    DrawSync(0);
    Heap_Free(FROM32(void *, *(s32 *)(f + 0x24)));
    *(s32 *)(f + 0x24) = 0;
    Image_Load(FROM32(void *, *(s32 *)(f + 0x28)));
    DrawSync(0);
    Heap_Free(FROM32(void *, *(s32 *)(f + 0x28)));
    *(s32 *)(f + 0x28) = 0;
    t = FROM32(u32 *, *(s32 *)(f + 0x20));
    Pack_Open((u8 *)t);
    Image_LoadTimAt(FROM32(u16 *, t[board]), 0x300, 0x1FD, 0x140, 0);
    DrawSync(0);
    for (i = 0; i < 8; i++) {
        if (i != pl[0]) {
            Racer_LoadBoard(i, *(s16 *)((u8 *)g_Contest + i * 0xA8 + 0xC), t, alt1);
        }
    }
#ifdef PORT /* the rider whose place a rival has rides among the others */
    if (port_rival_look(pl[0]) != pl[0]) {
        Racer_LoadBoard(pl[0], *(s16 *)((u8 *)g_Contest + port_rival_look(pl[0]) * 0xA8 + 0xC), t, alt1);
    }
#endif
    Heap_Free(FROM32(void *, *(s32 *)(f + 0x20)));
    *(s32 *)(f + 0x20) = 0;
#ifdef PORT /* the boards of the board editor: port/own_boards.c */
    if (pl[4] == 0x17 && pl[0] != 5) {
        port_own_board_load(0, 0x300, 0x1FD, 0x140, 0);
    }
    if (pl[0] != 5) {
        port_other_board_load(0, pl[4], 0x300, 0x1FD, 0x140, 0);
    }
#else
    if (pl[4] == 0x17) {
        r.x = 0x300;
        r.y = 0x1FD;
        r.w = 0x100;
        r.h = 1;
        LoadImage(&r, (u_long *)0x801F1E00);
        r.x = 0x140;
        r.y = 0;
        r.w = 0x40;
        r.h = 0x40;
        LoadImage(&r, (u_long *)0x801F2000);
    }
#endif
    Rider_MirrorBoard(alt1, alt2);
    g_RacerModels = FROM32(s32 *, *(s32 *)(f + 0x10));
    Pack_Open((u8 *)g_RacerModels);
#ifdef PORT /* port/rivals.c: the player's rider and a rival change places */
    port_rival_racers(g_RacerModels);
#endif
    g_RacerAnimationsFile = FROM32(u8 *, *(s32 *)(f + 0x14));
    Pack_Open(g_RacerAnimationsFile);
    g_UnusedAnimation = 0;
    g_RacerAnimations = (s32 *)g_RacerAnimationsFile;
    if (g_RacerAnimationsFile != NULL) {
        n = g_RacerAnimationsFile[3];
        for (i = 1; i <= n; i++) {
            Anim_Relocate(FROM32(void *, g_RacerAnimations[i]));
        }
    }
#ifdef PORT
    g_RacerAnimations2nd = (s32 *)port_guest_moves();
    if (g_RacerAnimations2nd != NULL) {
        Pack_Open((u8 *)g_RacerAnimations2nd);
        for (i = 1; i <= ((u8 *)g_RacerAnimations2nd)[3]; i++) {
            Anim_Relocate(FROM32(void *, g_RacerAnimations2nd[i]));
        }
    }
#endif
    g_CourseFile = FROM32(u8 *, *(s32 *)(f + 0xC));
    Pack_Open(g_CourseFile);
    h = g_CourseFile;
    g_PieceModels2 = FROM32(u8 *, *(s32 *)(h + 4));
    g_CourseHead2 = FROM32(u8 *, *(s32 *)(h + 8));
    g_RacerCourseWalls = FROM32(u8 *, *(s32 *)(h + 0xC));
    Walls_Set(g_CourseHead2, g_RacerCourseWalls);
    g_RacerArrowModel = FROM32(u8 *, *(s32 *)(g_CourseFile + 0x18));
    GsMapModelingData(g_RacerArrowModel + 4);
    GsLinkObject4(g_RacerArrowModel + 0xC, g_ArrowObject2, 0);
    g_RacerArrowPlace = g_ArrowPlace2;
#ifdef PORT
    g_ArrowObject2[1] = TO32(g_ArrowPlace2); /* the PS1 has both at one place */
#endif
    g_ArrowObject2[0] = 0;
    g_CourseExtraModel3 = FROM32(u8 *, *(s32 *)(g_CourseFile + 0x14));
    GsMapModelingData(g_CourseExtraModel3 + 4);
    h = NULL;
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
        h = FROM32(u8 *, *(s32 *)(g_CourseFile + 0x10));
        break;
    default:
        g_CoursePictures = NULL;
        break;
    }
    g_FlyerModel = h;
    if (g_FlyerModel != NULL) {
        GsMapModelingData(g_FlyerModel + 4);
    }
    Track_Set(FROM32(void *, *(s32 *)(f + 0x18)));
    return Course_AllocParts();
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Course_Load2);
#endif

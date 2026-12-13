extern s16 D_80010CE4[];
extern s32 func_8001ED74(u16 *p, s32 cx, s32 cy, s32 x, s32 y);
extern s32 Image_LoadAt(u16 *p, s32 x, s32 y, s32 cx, s32 cy);
extern s32 Heap_Free(void *ptr);
extern u8 s_comb_80091424(u8 *h);
extern s32 Anim_Relocate();
extern void Walls_Set();
extern s32 s_comb_80063D2C(void);
extern void GsMapModelingData();
extern u8 *sd_comb_800A4AA0;
extern s32 sd_bp_8009E9BC, sd_bp_8009E9C0;
extern u8 *sd_comb_800A4B20;
extern s32 sd_comb_800A5D2C;
extern void Rider_MirrorPictures(s32 a, s32 b);
extern u8 *g_RiderModel;
extern u8 *sd_hp_8009A7F4;
extern u8 *g_Animations2nd;
extern u8 *g_Animations;
extern u8 *g_ArrowModel;
extern u8 *sd_comb_800A5EB4;

#ifdef NON_MATCHING
/* Course start-up, like the HP and OMT one in s_bp_8006268C.c, but the
   course comes in 13 parts that are set up one after the other; the last
   one stays in use */
s32 s_bp_8006268C(u8 *f, s16 *pl) {
    s32 course = pl[10];
    s32 b1 = pl[4] + 4;
    s32 b2 = pl[9] + 4;
    s32 c1 = (s16)(pl[1] / 3) + 1;
    s32 c2 = (s16)(pl[6] / 3) + 1;
    s32 alt1 = -(D_80010CE4[pl[0]] != 0);
    s32 alt2 = -(D_80010CE4[pl[5]] != 0);
    u32 *t;
    u8 *h;
    s32 i, n;
    RECT r;

    Image_LoadAt(*(u16 **)(f + 0x20), 0x300, 0x1ED, 0x240, 0);
    DrawSync(0);
    Heap_Free(*(void **)(f + 0x20));
    *(void **)(f + 0x20) = NULL;
    t = *(u32 **)(f + 0x1C);
    s_comb_80091424((u8 *)t);
    if (pl[0] != 5) {
        func_8001ED74((u16 *)t[b1], 0x300, 0x1EF, 0x200, 0);
        DrawSync(0);
        if (c1 < 4) {
            func_8001ED74((u16 *)t[c1], 0x300, 0x1F0, 0x200, 0x80);
            DrawSync(0);
        }
    }
    if (pl[5] != 5) {
        func_8001ED74((u16 *)t[b2], 0x300, 0x1F6, 0x200, 0x40);
        DrawSync(0);
        if (c2 < 4) {
            func_8001ED74((u16 *)t[c2], 0x300, 0x1F7, 0x220, 0x80);
            DrawSync(0);
        }
    }
    Heap_Free(*(void **)(f + 0x1C));
    *(void **)(f + 0x1C) = NULL;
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
    Rider_MirrorPictures(alt1, alt2);
    g_RiderModel = *(u8 **)(f + 0x10);
    s_comb_80091424(g_RiderModel);
    sd_hp_8009A7F4 = *(u8 **)(f + 0x14);
    if (sd_hp_8009A7F4 != NULL) {
        s_comb_80091424(sd_hp_8009A7F4);
    }
    g_Animations2nd = *(u8 **)(f + 0x18);
    if (g_Animations2nd != NULL) {
        s_comb_80091424(g_Animations2nd);
    }
    g_Animations = sd_hp_8009A7F4;
    if (sd_hp_8009A7F4 != NULL) {
        n = sd_hp_8009A7F4[3];
        for (i = 1; i <= n; i++) {
            Anim_Relocate(((void **)g_Animations)[i]);
        }
    }
    if (g_Animations2nd != NULL) {
        n = g_Animations2nd[3];
        for (i = 1; i <= n; i++) {
            Anim_Relocate(((void **)g_Animations2nd)[i]);
        }
    }
    sd_comb_800A4AA0 = *(u8 **)(f + 0xC);
    s_comb_80091424(sd_comb_800A4AA0);
    for (i = 0; i < 13; i++) {
        S80061FB0_T *m = &D_8009DD18[i];
        s32 *tri;

        h = sd_comb_800A4AA0 + i * 8;
        m->tmd = *(s32 *)(h + 4);
        m->unk10 = 0xFFFF7C2C;
        m->head = *(s32 *)(h + 8);
        m->unkC = 0x4CD2;
        Walls_Set(m->head, NULL);
        tri = (s32 *)g_CoursePieces;
        m->parts = g_CoursePieces;
        for (n = 0; n < 8; n++) {
            m->corner[n][0] = tri[0];
            m->corner[n][1] = tri[1];
            m->corner[n][2] = tri[2];
            tri += 0x38 / 4;
        }
    }
    D_8009C8CC = NULL;
    sd_bp_8009E9C0 = D_8009DD18[12].tmd;
    sd_bp_8009E9BC = D_8009DD18[12].head;
    Walls_Set(sd_bp_8009E9BC, NULL);
    g_ArrowModel = NULL;
    sd_comb_800A5EB4 = *(u8 **)(sd_comb_800A4AA0 + 0x14);
    GsMapModelingData(sd_comb_800A5EB4 + 4);
    h = NULL;
    switch (course) {
    case 9:
        sd_comb_800A5D2C = *(s32 *)(sd_comb_800A4AA0 + 0x10);
        break;
    case 13:
        sd_comb_800A5D2C = *(s32 *)(sd_comb_800A4AA0 + 0x6C);
        break;
    case 3:
    case 4:
        sd_comb_800A5D2C = 0;
        h = *(u8 **)(sd_comb_800A4AA0 + 0x10);
        break;
    default:
        sd_comb_800A5D2C = 0;
        break;
    }
    sd_comb_800A4B20 = h;
    if (sd_comb_800A4B20 != NULL) {
        GsMapModelingData(sd_comb_800A4B20 + 4);
    }
    return s_comb_80063D2C();
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_bp_8006268C);
#endif

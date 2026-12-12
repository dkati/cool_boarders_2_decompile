extern s16 D_80010CE4[];
extern s32 func_8001ED74(u16 *p, s32 cx, s32 cy, s32 x, s32 y);
extern s32 func_8001EFE4(u16 *p, s32 x, s32 y, s32 cx, s32 cy);
extern s32 func_8001F378(void *ptr);
extern u8 s_comb_80091424(u8 *h);
extern s32 s_comb_80097B44();
extern void s_comb_80070C78();
extern s32 s_comb_80063D2C(void);
extern void GsMapModelingData();
extern u8 *sd_comb_800A4AA0;
extern s32 sd_bp_8009E9BC, sd_bp_8009E9C0;
extern u8 *sd_comb_800A4B20;
extern s32 sd_comb_800A5D2C;
extern void s_comb_80065604(s32 a, s32 b);
extern u8 *sd_comb_800A4AB0;
extern u8 *sd_hp_8009A7F4;
extern u8 *sd_comb_800A4A9C;
extern u8 *sd_comb_800A4A98;
extern u8 *sd_comb_800A4ABC;
extern u8 *sd_comb_800A5EB4;
extern void GsLinkObject4();
extern u32 sd_bp_8009E9D8[];
extern u8 sd_bp_8009E9E8[];
extern s32 sd_comb_800A4AAC;
extern u8 *sd_comb_800A4AC4;
extern s32 D_8009FCD8[32];
extern u_long D_8009FD18[]; /* the second half of D_8009FCD8 */

#ifdef NON_MATCHING
/* Course start-up, like the HP and OMT one in s_bp_8006268C.c, and
   then two lists of 16 words are cleared and a row of 16 pixels is read
   back from video memory */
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

    func_8001EFE4(*(u16 **)(f + 0x20), 0x300, 0x1ED, 0x240, 0);
    DrawSync(0);
    func_8001F378(*(void **)(f + 0x20));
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
    func_8001F378(*(void **)(f + 0x1C));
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
    s_comb_80065604(alt1, alt2);
    sd_comb_800A4AB0 = *(u8 **)(f + 0x10);
    s_comb_80091424(sd_comb_800A4AB0);
    sd_hp_8009A7F4 = *(u8 **)(f + 0x14);
    if (sd_hp_8009A7F4 != NULL) {
        s_comb_80091424(sd_hp_8009A7F4);
    }
    sd_comb_800A4A9C = *(u8 **)(f + 0x18);
    if (sd_comb_800A4A9C != NULL) {
        s_comb_80091424(sd_comb_800A4A9C);
    }
    sd_comb_800A4A98 = sd_hp_8009A7F4;
    if (sd_hp_8009A7F4 != NULL) {
        n = sd_hp_8009A7F4[3];
        for (i = 1; i <= n; i++) {
            s_comb_80097B44(((void **)sd_comb_800A4A98)[i]);
        }
    }
    if (sd_comb_800A4A9C != NULL) {
        n = sd_comb_800A4A9C[3];
        for (i = 1; i <= n; i++) {
            s_comb_80097B44(((void **)sd_comb_800A4A9C)[i]);
        }
    }
    sd_comb_800A4AA0 = *(u8 **)(f + 0xC);
    s_comb_80091424(sd_comb_800A4AA0);
    h = sd_comb_800A4AA0;
    sd_bp_8009E9BC = *(s32 *)(h + 4);
    sd_bp_8009E9C0 = *(s32 *)(h + 8);
    sd_comb_800A4AAC = *(s32 *)(h + 0xC);
    s_comb_80070C78(sd_bp_8009E9C0, sd_comb_800A4AAC);
    sd_comb_800A4ABC = *(u8 **)(sd_comb_800A4AA0 + 0x18);
    GsMapModelingData(sd_comb_800A4ABC + 4);
    GsLinkObject4(sd_comb_800A4ABC + 0xC, sd_bp_8009E9D8, 0);
    sd_comb_800A4AC4 = sd_bp_8009E9E8;
    sd_bp_8009E9D8[0] = 0;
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
    for (i = 0; i < 16; i++) {
        D_8009FCD8[i] = 0;
        D_8009FCD8[16 + i] = 0;
    }
    r.x = 0x310;
    r.y = 0x1C3;
    r.w = 0x10;
    r.h = 1;
    StoreImage(&r, D_8009FD18);
    return s_comb_80063D2C();
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_bp_8006268C);
#endif

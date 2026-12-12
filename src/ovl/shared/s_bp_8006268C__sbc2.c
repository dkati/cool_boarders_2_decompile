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
extern void GsLinkObject4();
extern u32 sd_bp_8009E9D8[];
extern u8 sd_bp_8009E9E8[];
extern s32 func_8001EEE0();
extern void func_80066614(); /* called with both values, uses the first */
extern void func_800666A4(s32 slot, s32 board, u32 *t, s32 a);
extern void s_comb_8007EA70();
extern void ***D_8009A550;
extern s32 D_8009A554;
extern s32 D_8009A564;
extern u8 **D_8009A568;
extern u8 *D_8009A56C, *D_8009A570, *D_8009A578, *D_8009B93C;

#ifdef NON_MATCHING
/* Course start-up, like the HP and OMT one in s_bp_8006268C.c, but
   rider 1's colours go to a place of their own and the boards of the other
   seven riders are loaded too */
s32 s_bp_8006268C(u8 *f, s16 *pl) {
    s32 course = pl[10];
    s32 board = pl[4] + 4;
    s32 alt1 = -(D_80010CE4[pl[0]] != 0);
    s32 alt2 = -(D_80010CE4[pl[5]] != 0);
    u32 *t;
    u8 *h;
    s32 i, n;
    RECT r;

    func_8001EFE4(*(u16 **)(f + 0x24), 0x300, 0x1ED + pl[0] * 2, 0x200 + pl[0] * 0x20, 0);
    DrawSync(0);
    func_8001F378(*(void **)(f + 0x24));
    *(void **)(f + 0x24) = NULL;
    func_8001EEE0(*(void **)(f + 0x28));
    DrawSync(0);
    func_8001F378(*(void **)(f + 0x28));
    *(void **)(f + 0x28) = NULL;
    t = *(u32 **)(f + 0x20);
    s_comb_80091424((u8 *)t);
    func_8001ED74((u16 *)t[board], 0x300, 0x1FD, 0x140, 0);
    DrawSync(0);
    for (i = 0; i < 8; i++) {
        if (i != pl[0]) {
            func_800666A4(i, *(s16 *)((u8 *)sd_sbc1_80090BFC + i * 0xA8 + 0xC), t, alt1);
        }
    }
    func_8001F378(*(void **)(f + 0x20));
    *(void **)(f + 0x20) = NULL;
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
    func_80066614(alt1, alt2);
    D_8009A568 = *(u8 ***)(f + 0x10);
    s_comb_80091424((u8 *)D_8009A568);
    D_8009A56C = *(u8 **)(f + 0x14);
    s_comb_80091424(D_8009A56C);
    D_8009A554 = 0;
    D_8009A550 = (void ***)D_8009A56C;
    if (D_8009A56C != NULL) {
        n = D_8009A56C[3];
        for (i = 1; i <= n; i++) {
            s_comb_80097B44(((void **)D_8009A550)[i]);
        }
    }
    sd_comb_800A4AA0 = *(u8 **)(f + 0xC);
    s_comb_80091424(sd_comb_800A4AA0);
    h = sd_comb_800A4AA0;
    sd_bp_8009E9BC = *(s32 *)(h + 4);
    sd_bp_8009E9C0 = *(s32 *)(h + 8);
    D_8009A564 = *(s32 *)(h + 0xC);
    s_comb_80070C78(sd_bp_8009E9C0, D_8009A564);
    D_8009A570 = *(u8 **)(sd_comb_800A4AA0 + 0x18);
    GsMapModelingData(D_8009A570 + 4);
    GsLinkObject4(D_8009A570 + 0xC, sd_bp_8009E9D8, 0);
    D_8009A578 = sd_bp_8009E9E8;
    sd_bp_8009E9D8[0] = 0;
    D_8009B93C = *(u8 **)(sd_comb_800A4AA0 + 0x14);
    GsMapModelingData(D_8009B93C + 4);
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
    s_comb_8007EA70(*(void **)(f + 0x18));
    return s_comb_80063D2C();
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_bp_8006268C);
#endif

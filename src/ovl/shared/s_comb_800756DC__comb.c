extern void s_comb_80060940();
extern void s_comb_80062E8C();
extern void s_comb_80069D40();
extern void s_comb_80075894();
extern void s_comb_8007A218();

#ifdef NON_MATCHING
/* Put the rider back on the course: at respawn spot i, or (i < 0 or no such
   spot) where s_comb_80075894 says */
void s_comb_800756DC(u8 *r, s32 pad, s32 i) {
    s8 num = *(s8 *)(r + 0x491E);
    u8 voice = r[0x491F];
    s32 t;

    if (i >= 0 && sd_comb_800A4CB0->p[i].unk0 >= 0) {
        s_comb_80060940(r, 0);
        *(s16 *)(r + 0x1D8) = 0;
        *(s16 *)(r + 0x1DC) = 0;
        s_comb_800966A8((SVECTOR *)(r + 0x1D8));
        if (((s8 *)&sd_comb_800A4CB0->p[i])[5] != 0) {
            s_comb_80062E8C(r, 0);
            s_comb_80062E8C(r, 0);
            s_comb_80062E8C(r, 0);
            s_comb_80062E8C(r, 0);
        }
        if (num == 0 && voice != 0) {
            s_comb_80069D40(0x10);
        }
    } else {
        s_comb_80075894(r, pad);
    }
    *(s32 *)(r + 0x48B8) = 0;
    if (num <= 0) {
        r[0x7AC] = 0;
    }
    s_comb_8007A218(*(void **)(r + 0x4914), 0, 0, 0, 1);
    t = *(s32 *)(r + 0xCBC);
    if (t < 7500) {
        *(s32 *)(r + 0xCBC) = t + 1;
        *(s16 *)(r + 0xE20 + t * 2) = *(s32 *)(r + 0x28);
    }
    /* the last two positions */
    memcpy(r + 0xD8, r + 0x80, 0x58);
    memcpy(r + 0x80, r + 0x28, 0x58);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_800756DC);
#endif

extern u16 sd_comb_8009FF62;
extern s32 s_comb_8006A740();

#ifdef NON_MATCHING
/* Turn the held direction keys into the rider's lean (0x748 left/right,
   0x744 up/down). Each has two smoothed followers; the stronger one wins.
   With the jump key held on the ground, the second pair starts from 0
   when it would push the first one further. */
void s_comb_8006A4F8(u8 *r, s32 pad) {
    s32 keys = *(s32 *)(r + 0x28);
    s32 *lean = (s32 *)(r + 0x734);
    s32 sh = pad * 16;
    s32 l = keys & (sd_comb_8009FF58[3] << sh);
    s32 rt = keys & (sd_comb_8009FF58[2] << sh);
    s32 up = keys & (sd_comb_8009FF58[0] << sh);
    s32 dn = keys & (sd_comb_8009FF58[1] << sh);
    s32 jump = 0;
    s32 x, y, a, b, c, d;

    if (*(s16 *)(r + 0x3E) == 0) {
        jump = keys & (sd_comb_8009FF62 << sh);
    }
    a = s_comb_8006A740(r + 0x774, lean[5], l, rt, jump);
    c = s_comb_8006A740(r + 0x78C, lean[4], up, dn, jump);
    x = lean[5];
    y = lean[4];
    if (jump != 0) {
        x &= (*(s32 *)(r + 0x778) * x) >> 31;
        y &= (*(s32 *)(r + 0x790) * y) >> 31;
    }
    b = s_comb_8006A740(r + 0x780, x, l, rt, jump);
    d = s_comb_8006A740(r + 0x798, y, up, dn, jump);
    lean[5] = (a < 0 ? -a : a) >= (b < 0 ? -b : b) ? a : b;
    lean[4] = (c < 0 ? -c : c) >= (d < 0 ? -d : d) ? c : d;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8006A4F8);
#endif

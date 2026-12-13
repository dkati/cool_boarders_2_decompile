/* for: bp hp omt sbc1 sbc2 tm */
#define H(o) (*(s16 *)((u8 *)p + (o)))
#define W(o) (*(s32 *)((u8 *)p + (o)))
extern void s_comb_80065968();
extern void s_bp_80060464();
extern void s_comb_80060940();
extern void s_bp_80061E1C();

/* Before the start: turn with left/right of pad (pad 0 or 1), and a
   button press pushes the rider forward */
void s_bp_80073CE4(void *p, s32 pad) {
    u8 *s = *(u8 **)((u8 *)p + 0x6D8);
    s32 btn = W(0x28);
    s32 old = W(0x80);

    s32 k;

    H(0x1D8) = 0;
    H(0x1DC) = 0;
    s_comb_800966A8((SVECTOR *)((u8 *)p + 0x1D8));

    if (btn & (sd_comb_8009FF58[3] << pad * 16)) {
        H(0x1DA) += 0x28;
    }
    if (btn & (sd_comb_8009FF58[2] << pad * 16)) {
        H(0x1DA) -= 0x28;
    }
    *(MATRIX *)((u8 *)p + 0x18C) = g_IdentityMatrix;
    RotMatrixY(H(0x1DA), (MATRIX *)((u8 *)p + 0x18C));
    W(0x188) = 0;
    k = H(RO(0xC54)) + 7;
    W(0x6C4) = k;
    s_bp_80061ABC(p);
    s_comb_80065968((u8 *)p + 0x1E4, k, 2, 0);
    s_bp_80060464(p, 0, 0);
    **(s32 **)(s + 0x28) = 0;
    if ((btn ^ old) & btn & (sd_comb_8009FF58[5] << pad * 16)) {
        s_comb_80060940(p, 0);
        s_bp_80061E1C(p, 0);
        s_bp_80061E1C(p, 0);
        s_bp_80061E1C(p, 0);
        s_bp_80061E1C(p, 0);
    }
}
#undef H
#undef W

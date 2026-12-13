/* for: comb free hp vs */
#ifdef OVL_HP
#define RI_SPEED s_bp_800612DC
#define RI_GROUND s_bp_8006B29C
#else
#define RI_SPEED s_comb_800622D8
#define RI_GROUND s_comb_8006CB0C
#endif
#define H(o) (*(s16 *)(r + (o)))
#define W(o) (*(s32 *)(r + (o)))
extern s32 s_comb_8006E230();
extern s32 s_comb_8006FAAC();
extern void s_comb_80060BD8();
extern void s_comb_80065968();
extern void s_comb_8007A218();
extern void RI_SPEED();
extern void RI_GROUND();
extern long SquareRoot12();

#ifdef NON_MATCHING
/* Put the rider on the course (model pose `pose`, a2; if from == -1 keep
   the speed and recompute it, else find the ground under 0x2C), reset the
   body and board matrices, the list and the last two motion states */
void s_comb_8007379C(u8 *r, s32 pose, s32 a2, s32 from) {
    u8 *cam = *(u8 **)(r + 0x6D8);
    u8 q[0x58];
    s32 *pos = (s32 *)(r + 0x2C);
    s32 *prev = (s32 *)(r + 0x84);
    s32 y, y2, vx, vz, keep, flag, i;

    W(RO(0x48D8)) = 0;
    W(RO(0x48D8) + 4) = 0;
    W(RO(0x48D8) + 8) = 0;
    *(s32 *)(q + 0x4) = 0;
    *(s32 *)(q + 0x8) = 0x800;
    *(s32 *)(q + 0xC) = 0;
    *(s16 *)(q + 0x14) = -1;
    *(s16 *)(q + 0x16) = 2;
    *(s32 *)(q + 0x4C) = 0;
    *(s32 *)(q + 0x18) = 0;
    *(s32 *)(q + 0x54) = 0;
    *(s32 *)(q + 0x50) = 0;
    s_comb_800966A8((SVECTOR *)(r + 0x1D8));
    s_comb_8006FAAC(r);
    if (from == -1) {
        vx = ((W(RO(0x48E8)) >> 4) / 30) >> 6;
        vz = ((W(RO(0x48E8) + 8) >> 4) / 30) >> 6;
        W(RO(0x48E8) + 0x10) = SquareRoot12(vx * vx + vz * vz);
        RI_SPEED(r);
        RI_GROUND(r);
    } else {
        y = s_comb_8006E230(pos, H(0x3C), q, 0);
        *(s32 *)(q + 0x4) = 0;
        *(s32 *)(q + 0xC) = 0;
        *(s16 *)(q + 0x14) = -1;
        *(s16 *)(q + 0x16) = 2;
        *(s32 *)(q + 0x4C) = 0;
        *(s32 *)(q + 0x18) = 0;
        *(s32 *)(q + 0x54) = 0;
        *(s32 *)(q + 0x50) = 0;
        y2 = s_comb_8006E230(pos, H(0x3C), q, 1);
        if (*(s16 *)(q + 0x14) >= 0 && y2 < y && y2 >= W(0x30)) {
            y = y2;
        }
        pos[1] = y;
    }
    s_comb_80060BD8(cam, pos);
    s_comb_80065968(r + 0x1E4, pose, a2, 0);
    keep = W(RO(0xC64) + 0x18);
    W(0x6C4) = pose;
    *(MATRIX *)(r + 0x18C) = g_IdentityMatrix;
    *(MATRIX *)(r + RO(0xC64)) = g_IdentityMatrix;
    RotMatrixY(H(0x1DA), (MATRIX *)(r + 0x18C));
    RotMatrixX(H(RO(0xCB0)), (MATRIX *)(r + RO(0xC64)));
    W(RO(0xC64) + 0x18) = keep;
    W(0x188) = 0;
    W(RO(0xC64) - 4) = 0;
#if !defined(OVL_HP) && !defined(OVL_VS)
    if (H(0x3E) == 0 || H(0x3E) < 0) {
        flag = 1;
    } else {
        flag = H(0x3E) >= 3;
    }
    s_comb_8007A218(*(void **)(r + RO(0x4914)), pos[0] - prev[0], pos[1] - prev[1], pos[2] - prev[2], flag);
#endif
    for (i = 0; i < 2; i++) {
        /* motion states at 0x28 + n * 0x58: n = 1 -> 2, then 0 -> 1 */
        u8 *d = r + 0xD8 - i * 0x58;
        u8 *s = r + 0x80 - i * 0x58;
        s32 k;
        for (k = 0; k < 0x28; k += 4) {
            *(s32 *)(d + k) = *(s32 *)(s + k);
        }
    }
}
#undef H
#undef W
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8007379C);
#endif
#undef RI_SPEED
#undef RI_GROUND

/* for: hp omt sbc1 */
typedef struct {
    u8 pad0[0x3E];
    s16 unk3E;
    u8 pad40[0x148];
    s32 unk188;
    MATRIX m1;        /* 0x18C, the rider */
    u8 pad1AC[0x2C];
    s16 unk1D8, unk1DA, unk1DC;
    u8 pad1DE[RO(0xC54) - 0x1DE];
    s16 unkC4C;       /* backwards */
    u8 padC4E[0xA];
    s32 unkC58;
    MATRIX m2;        /* RO(0xC64), the board */
    u8 padC7C[0x2C];
    s16 unkCA8, padCAA, unkCAC;
    u8 padCAE[RO(0x4904) - RO(0xCB6)];
    s16 unk48FC;
} S80068814;

#ifdef NON_MATCHING
/* Rebuild the rider's and board's rotation matrices (a rider in the air,
   unk3E set, turns about Y first) */
void s_omt_80068814(S80068814 *p) {
    s32 ty = p->m2.t[1];
    s32 a;

    p->m2 = g_IdentityMatrix;
    p->m1 = g_IdentityMatrix;
    if (p->unk3E == 0) {
        RotMatrixX(p->unk1D8, &p->m1);
        RotMatrixZ(p->unk1DC, &p->m1);
        RotMatrixY(p->unk1DA, &p->m1);
    } else {
        RotMatrixY(p->unk1DA, &p->m1);
        if (p->unk48FC == 0) {
            a = p->unk1D8;
            if (p->unkC4C != 0) {
                a = -a;
            }
            RotMatrixX(a, &p->m1);
        }
        a = p->unk1DC;
        if (p->unkC4C != 0) {
            a = -a;
        }
        RotMatrixZ(a, &p->m1);
    }
    RotMatrixY(p->unk1DA - p->unkCAC, &p->m2);
    RotMatrixX(p->unkCA8, &p->m2);
    RotMatrixY(p->unkCAC - p->unk1DA, &p->m2);
    p->m2.t[1] = ty;
    p->unkC58 = 0;
    p->unk188 = 0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_omt_80068814);
#endif

typedef struct {
    u8 pad0[0x188];
    s32 unk188;
    MATRIX m1;        /* 0x18C, the rider */
    u8 pad1AC[0x2C];
    s16 unk1D8, unk1DA, unk1DC;
    u8 pad1DE[0xC60 - 0x1DE];
    s32 unkC60;
    MATRIX m2;        /* 0xC64, the board */
    u8 pad[0x2C];
    s16 unkCB0, padCB0, unkCB4;
} S800699A0;

/* Rebuild the rider's and board's rotation matrices from their angles */
void s_comb_800699A0(S800699A0 *p) {
    s32 ty = p->m2.t[1];

    p->m2 = g_IdentityMatrix;
    p->m1 = g_IdentityMatrix;
    RotMatrixX(p->unk1D8, &p->m1);
    RotMatrixZ(p->unk1DC, &p->m1);
    RotMatrixY(p->unk1DA, &p->m1);
    RotMatrixY(p->unk1DA - p->unkCB4, &p->m2);
    RotMatrixX(p->unkCB0, &p->m2);
    RotMatrixY(p->unkCB4 - p->unk1DA, &p->m2);
    p->m2.t[1] = ty;
    p->unkC60 = 0;
    p->unk188 = 0;
}

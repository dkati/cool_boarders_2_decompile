/* for: hp omt sbc1 */
typedef struct {
    u8 pad0[0x3E];
    s16 air;
    u8 pad40[0x148];
    s32 coordFlag;
    MATRIX m1;        /* 0x18C, the rider */
    u8 pad1AC[0x2C];
    s16 roll, yaw, pitch;
    u8 pad1DE[RIDER_SWITCH - 0x1DE];
    s16 switched;       /* backwards */
    u8 padC4E[0xA];
    s32 boardFlag;
    MATRIX m2;        /* RIDER_BOARD_MATRIX, the board */
    u8 padC7C[0x2C];
    s16 tilt, padCAA, tiltYaw;
    u8 padCAE[RIDER_SLIDING - RIDER_CHECKPOINT];
    s16 unk48FC;
} S80068814;

#ifdef NON_MATCHING
/* Rebuild the rider's and board's rotation matrices (a rider in the air,
   air set, turns about Y first) */
void Rider_SetMatricesTilted(S80068814 *p) {
    s32 ty = p->m2.t[1];
    s32 a;

    p->m2 = g_IdentityMatrix;
    p->m1 = g_IdentityMatrix;
    if (p->air == 0) {
        RotMatrixX(p->roll, &p->m1);
        RotMatrixZ(p->pitch, &p->m1);
        RotMatrixY(p->yaw, &p->m1);
    } else {
        RotMatrixY(p->yaw, &p->m1);
        if (p->unk48FC == 0) {
            a = p->roll;
            if (p->switched != 0) {
                a = -a;
            }
            RotMatrixX(a, &p->m1);
        }
        a = p->pitch;
        if (p->switched != 0) {
            a = -a;
        }
        RotMatrixZ(a, &p->m1);
    }
    RotMatrixY(p->yaw - p->tiltYaw, &p->m2);
    RotMatrixX(p->tilt, &p->m2);
    RotMatrixY(p->tiltYaw - p->yaw, &p->m2);
    p->m2.t[1] = ty;
    p->boardFlag = 0;
    p->coordFlag = 0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_SetMatricesTilted);
#endif

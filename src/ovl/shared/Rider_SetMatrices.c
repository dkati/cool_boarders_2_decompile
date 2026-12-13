typedef struct {
    u8 pad0[0x188];
    s32 coordFlag;
    MATRIX m1;        /* 0x18C, the rider */
    u8 pad1AC[0x2C];
    s16 roll, yaw, pitch;
    u8 pad1DE[0xC60 - 0x1DE];
    s32 boardFlag;
    MATRIX m2;        /* 0xC64, the board */
    u8 pad[0x2C];
    s16 tilt, padCB0, tiltYaw;
} S800699A0;

/* Rebuild the rider's and board's rotation matrices from their angles */
void Rider_SetMatrices(S800699A0 *p) {
    s32 ty = p->m2.t[1];

    p->m2 = g_IdentityMatrix;
    p->m1 = g_IdentityMatrix;
    RotMatrixX(p->roll, &p->m1);
    RotMatrixZ(p->pitch, &p->m1);
    RotMatrixY(p->yaw, &p->m1);
    RotMatrixY(p->yaw - p->tiltYaw, &p->m2);
    RotMatrixX(p->tilt, &p->m2);
    RotMatrixY(p->tiltYaw - p->yaw, &p->m2);
    p->m2.t[1] = ty;
    p->boardFlag = 0;
    p->coordFlag = 0;
}

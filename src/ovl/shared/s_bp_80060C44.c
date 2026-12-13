/* for: bp hp omt sbc1 sbc2 tm */
extern VECTOR sd_bp_800959CC;

#ifdef NON_MATCHING
/* Set up the rider's camera (pointer at 0x6D8): it rises and rolls with
   speed above 70, and tilts up to 0x400 down below it */
void s_bp_80060C44(u8 *r) {
    u8 *cam = *(u8 **)(r + 0x6D8);
    s16 speed = *(s16 *)(*(u8 **)(r + RO(0x4920)) + 0x64);
    VECTOR pos, rot;
    MATRIX *m = (MATRIX *)(cam + 0x38);
    s32 d;

    memset(&rot, 0, sizeof(rot));
    rot.vx = 0;
    rot.vz = 0;
    rot.vy = -*(s16 *)(cam + 0x84);
    pos = rot;
    rot = sd_bp_800959CC;
    *m = g_IdentityMatrix;
    if (speed > 70) {
        pos.vy -= (speed - 70) * 100;
        rot.vz = (speed - 70) * 17;
    } else {
        d = (70 - speed) * 0xC00 / 70;
        rot.vx -= d > 0x400 ? 0x400 : d;
    }
    RotMatrixZ(rot.vz, m);
    RotMatrixX(rot.vx, m);
    m->t[0] = pos.vx;
    m->t[1] = pos.vy;
    *(s32 *)(cam + 0x7C) = 0;
    *(s32 *)(cam + 0x34) = 0;
    m->t[2] = pos.vz;
    *(s16 *)(cam + 0x2C) = rot.vx;
    *(s16 *)(cam + 0x2E) = rot.vy;
    *(s32 *)(cam + 0x24) = 0;
    *(s16 *)(cam + 0x30) = rot.vz;
    *(s32 *)(cam + 0x1A4) = *(s16 *)(r + 0x3C);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_bp_80060C44);
#endif

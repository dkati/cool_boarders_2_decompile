/* for: comb free sbc2 vs */
typedef struct {
    u8 pad0[RIDER_WIDTH];
    s32 h;
} S8006BD38;
extern MATRIX g_GsViewMatrix;

#ifdef NON_MATCHING
/* Is the point h above the camera's target on screen? -1 if so. */
s32 Rider_IsOnScreen(void *unused, S8006BD38 *p, s32 a2, s32 a3) {
    SVECTOR w;
    SVECTOR v;
    long z;
    long flag;
    s32 r;

    memset(&v, 0, sizeof(v));
    v.vx = 0;
    v.vz = 0;
    v.vy = -p->h;
    w = v;
    r = 0;
    PushMatrix();
    SetRotMatrix(&g_GsViewMatrix);
    RotTransPers(&w, (long *)&v, &z, &flag);
    if (flag >= 0) {
        z = v.vx;
        flag = v.vy;
        if ((u32)(z + 0xB3) < 0x167 && (u32)(flag + 0x77) < 0x10D) {
            r = -1;
        }
    }
    PopMatrix();
    return r;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_IsOnScreen);
#endif

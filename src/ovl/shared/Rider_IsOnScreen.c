/* for: comb free sbc2 vs */
extern MATRIX g_GsViewMatrix;

#ifdef PORT
extern int port_side_room(void);
#endif
#ifdef NON_MATCHING
/* Is the point h above the camera's target on screen? -1 if so. */
s32 Rider_IsOnScreen(void *unused, Rider *p, s32 a2, s32 a3) {
    SVECTOR w;
    SVECTOR v;
    long z;
    long flag;
    s32 r;

    memset(&v, 0, sizeof(v));
    v.vx = 0;
    v.vz = 0;
    v.vy = -p->width;
    w = v;
    r = 0;
    PushMatrix();
    SetRotMatrix(&g_GsViewMatrix);
    RotTransPers(&w, (long *)&v, &z, &flag);
    if (flag >= 0) {
        z = v.vx;
        flag = v.vy;
#ifdef PORT
        z = z * 160 / (160 + port_side_room()); /* port/video.c: the picture can be wider */
#endif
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

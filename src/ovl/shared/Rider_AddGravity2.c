/* for: bp hp omt sbc1 sbc2 tm */
#define W(o) (*(s32 *)(r + (o)))
extern s32 g_GravityFast2; /* downhill pull, fast */
extern s32 g_GravitySlow2; /* downhill pull, slow */
extern s32 g_GravityAir2; /* pull while landing */
extern void Ground_NearestPoint();

#ifdef NON_MATCHING
/* Gravity for this frame: a pull (in units per second, scaled to the
   frame) that, on the ground, is replaced by the step to the ground found
   below the moved position; on the board edge it is cut to 3/10 sideways.
   Added to the speed at RIDER_PUSH. */
void Rider_AddGravity2(u8 *r) {
    s32 edge = W(RIDER_LEAN);
    s16 air = *(s16 *)(r + RIDER_LAST_AIR);
    s32 st[0x58 / 4], mv[0x58 / 4], g[4];
    s32 d[3];
    s32 i;

    d[0] = 0;
    if (air != 0 && air >= 0 && air < 3) {
        d[2] = 0;
        d[1] = g_GravityAir2;
    } else {
        d[1] = W(RIDER_VELOCITY + 0x4) > 0xA000 ? g_GravityFast2 : g_GravitySlow2;
        d[2] = 0;
    }
    for (i = 0; i < 3; i++) {
        d[i] = (d[i] << 4) / 14400;
    }
    if (air == 0) {
        s32 *src = (s32 *)(r + (W(0x148) == 0 ? 0x80 : 0x130));
        for (i = 0; i < 0x58 / 4; i++) {
            st[i] = src[i];
        }
        for (i = 0; i < 0x58 / 4; i++) {
            mv[i] = st[i];
        }
        mv[1] += d[0];
        mv[2] += d[1];
        mv[3] += d[2];
        if (st[0x4C / 4] - mv[2] < 0) {
            Ground_NearestPoint(mv, g);
            d[0] = g[0] - st[1];
            d[1] = g[1] - st[2];
            d[2] = g[2] - st[3];
        }
    }
    for (i = 0; i < 3; i++) {
        d[i] = (d[i] * 14400) >> 4;
    }
    if (edge > 0) {
        d[0] = d[0] * 3 / 10;
        d[2] = d[2] * 3 / 10;
    }
    W(RIDER_PUSH) += d[0];
    W(RIDER_PUSH + 4) += d[1];
    W(RIDER_PUSH + 8) += d[2];
}
#undef W
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_AddGravity2);
#endif

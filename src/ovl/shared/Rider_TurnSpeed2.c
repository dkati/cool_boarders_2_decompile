/* for: bp hp omt sbc1 sbc2 tm */
#define W(o) (*(s32 *)((u8 *)p + (o)))

#ifdef NON_MATCHING
/* Turn the rider's speed towards the way he faces, by at most maxturn;
   the speed drops with the angle (more if div is small). -1 if facing
   forwards (within 90 degrees). */
s32 Rider_TurnSpeed2(void *p, s32 maxturn, s32 div) {
    s32 vx = W(RIDER_VELOCITY);
    s32 vz = W(RIDER_VELOCITY + 0x8);
    u16 dir = *(u16 *)((u8 *)p + 0x1DA);
    s32 sp = SquareRoot12((vx >> 6) * (vx >> 6) + (vz >> 6) * (vz >> 6));
    s32 a = ratan2(-vx, -vz);
    s32 d = ((a - (s16)dir) << 20) >> 20;
    s32 ad = d;
    s32 t;
    s32 ang;

    if (d < 0) {
        ad = -ad;
    }
    t = ad;
    if (ad > 0x400) {
        t = 0x800 - ad;
    }
    sp = sp * (0x400 - t / div) >> 10;
    if (maxturn < t) {
        t = maxturn;
        if (d < 0) {
            t = -t;
        }
        if (ad >= 0x400) {
            ang = a + t;
        } else {
            ang = a - t;
        }
    } else if (ad < 0x400) {
        ang = (s16)dir;
    } else {
        ang = (((s16)dir - 0x800) << 20) >> 20;
    }
    W(RIDER_VELOCITY) = -(sp * rsin(ang)) >> 12;
    W(RIDER_VELOCITY + 0x8) = -(sp * rcos(ang)) >> 12;
    return -(ad < 0x400);
}
#undef W
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_TurnSpeed2);
#endif

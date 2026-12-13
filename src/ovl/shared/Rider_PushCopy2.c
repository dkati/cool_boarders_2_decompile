/* for: bp hp omt sbc1 sbc2 tm */
#define H(o) (*(s16 *)((u8 *)p + (o)))
#define W(o) (*(s32 *)((u8 *)p + (o)))
extern void s_comb_80096580();

#ifdef NON_MATCHING
/* Push the rider sideways in direction dir (0-3), turned by the rider's
   rotation */
void Rider_PushCopy2(void *p, s32 dir) {
    SVECTOR v;
    s32 s = 0x64000;
    s32 x;
    s32 z;

    if (H(RIDER_SWITCH) == 0) {
        s = -0x64000;
    }
    x = 0;
    z = 0;
    switch (dir) {
    case 0:
        z = s / 0x3840;
        break;
    case 1:
        z = -s / 0x3840;
        break;
    case 2:
        x = -s / 0x3840;
        break;
    case 3:
        x = s / 0x3840;
        break;
    }
    v.vx = x;
    v.vy = 0;
    v.vz = z;
    s_comb_80096580(&v, &v);
    W(RIDER_PUSH) += v.vx * 0x3840;
    W(RIDER_PUSH + 0x4) += v.vy * 0x3840;
    W(RIDER_PUSH + 0x8) += v.vz * 0x3840;
}
#undef H
#undef W
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_PushCopy2);
#endif

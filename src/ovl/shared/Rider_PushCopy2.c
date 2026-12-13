/* for: bp hp omt sbc1 sbc2 tm */
extern void World_Turn();

#ifdef NON_MATCHING
/* Push the rider sideways in direction dir (0-3), turned by the rider's
   rotation */
void Rider_PushCopy2(Rider *p, s32 dir) {
    SVECTOR v;
    s32 s = 0x64000;
    s32 x;
    s32 z;

    if (p->switched == 0) {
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
    World_Turn(&v, &v);
    p->push[0] += v.vx * 0x3840;
    p->push[1] += v.vy * 0x3840;
    p->push[2] += v.vz * 0x3840;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_PushCopy2);
#endif

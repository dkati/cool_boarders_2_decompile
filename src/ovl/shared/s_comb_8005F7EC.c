/* for: comb free sbc2 vs */
extern u8 *sd_comb_800A5B10[3];
extern s32 sd_comb_800A5D10;
#if OVL_RIDER == 0
#define RIDER_POST s_comb_80071A38
#else
#define RIDER_POST s_bp_8006FF34
#endif
extern s32 RIDER_POST();
extern void s_comb_800728EC();

#ifdef NON_MATCHING
/* Riders bumping into each other: pair riders that are close in height
   and whose paths cross, then push each off the other (harder the more
   head-on), and turn it to its new direction of travel */
void s_comb_8005F7EC(void) {
    s32 pair[RIDERS];
    s16 va[4], vb[4];
    s32 thick = *(s32 *)(sd_comb_800A5B10[0] + RO(0x4900));
    s32 i, j, dy, a, f;
    u8 *ri, *rj;

    for (i = RIDERS - 1; i >= 0; i--) {
        pair[i] = -1;
    }
    for (i = 0; i < RIDERS; i++) {
        ri = sd_comb_800A5B10[i];
        for (j = 0; j < RIDERS; j++) {
            if (i == j || pair[j] >= 0) {
                continue;
            }
            rj = sd_comb_800A5B10[j];
            dy = *(s32 *)(ri + 0x88) - *(s32 *)(rj + 0x88);
            if (dy < 0) {
                dy = -dy;
            }
            if (dy < thick && RIDER_POST(ri, ri + 0xDC, ri + 0x84, rj + 0x84, 0x3C) != 0) {
                pair[i] = j;
                pair[j] = i;
                break;
            }
        }
    }
    for (i = 0; i < RIDERS; i++) {
        if (pair[i] < 0) {
            continue;
        }
        ri = sd_comb_800A5B10[i];
        if (*(s16 *)(*(u8 **)(ri + RO(0x4920)) + 0x64) >= 0) {
            continue;
        }
        rj = sd_comb_800A5B10[pair[i]];
        va[0] = *(s32 *)(ri + 0x84) - *(s32 *)(ri + 0xDC);
        va[1] = *(s32 *)(ri + 0x88) - *(s32 *)(ri + 0xE0);
        va[2] = *(s32 *)(ri + 0x8C) - *(s32 *)(ri + 0xE4);
        vb[0] = *(s32 *)(rj + 0x84) - *(s32 *)(rj + 0xDC);
        vb[1] = *(s32 *)(rj + 0x88) - *(s32 *)(rj + 0xE0);
        vb[2] = *(s32 *)(rj + 0x8C) - *(s32 *)(rj + 0xE4);
        a = ((ratan2(va[0], va[2]) - ratan2(vb[0], vb[2])) << 20) >> 20;
        if (a > 0) {
            vb[0] = -vb[0];
            vb[2] = -vb[2];
            vb[1] = -vb[1];
        }
        if (a < 0) {
            a = -a;
        }
        if (a > 0x400) {
            a = 0x800 - a;
        }
        f = a * 3 * 30 / 1024 + *(s16 *)(*(u8 **)(ri + RO(0xC38)) + 0xA);
        if (f < 0) {
            f = 0;
        }
        if (f > 90) {
            f = 90;
        }
        sd_comb_800A5D10 = f;
        s_comb_800728EC(ri, va, vb, 0x46);
        sd_comb_800A5D10 = 0;
        a = ratan2((s16)*(s32 *)(ri + RO(0x48E8)), (s16)*(s32 *)(ri + RO(0x48E8) + 8));
        if (*(s16 *)(ri + RO(0xC54)) == 0) {
            a = (s16)(((a - 0x800) << 20) >> 20);
        }
        *(s16 *)(ri + 0x1DA) = a;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8005F7EC);
#endif
#undef RIDER_POST

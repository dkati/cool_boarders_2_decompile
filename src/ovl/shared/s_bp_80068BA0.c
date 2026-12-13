/* for: bp omt sbc1 sbc2 tm */
extern s32 sd_bp_80097BAC[]; /* motor 0 strength per trick slot (14) */
extern u16 sd_bp_80097BE0[]; /* motor 1 strength per 10% of the bar */
extern u16 sd_bp_80097C00[]; /* motor 0 strength per heading error */
extern void s_comb_8006A1A0();
extern s32 s_comb_8006A230();

#ifdef NON_MATCHING
/* Fill the controller-vibration request v from the rider: heading error,
   the trick in each of the two hands (strongest one 1.5x), distance to
   the last mark, the power bar, and the lean/turn input. */
s32 s_bp_80068BA0(u8 *r, u8 *v) {
    u8 *in = r + RIDER_FALL_KIND;
    s32 *pos = (s32 *)(r + RIDER_POS);
    s32 d, i, k, s, dx, dz, pct;

    if (*(s32 *)(r + RIDER_SPIN) != 0) {
        d = ((*(s16 *)(r + RIDER_YAW) - ratan2(*(s32 *)(r + RIDER_VELOCITY), *(s32 *)(r + RIDER_VELOCITY + 8))) << 20) >> 20;
        if (d < 0) {
            d = -d;
        }
        if (d > 0x400) {
            d = 0x800 - d;
        }
        v[6] = sd_bp_80097C00[d >> 7];
    } else {
        v[6] = 0;
    }
    for (i = 0; i < 2; i++) {
        s = *(s16 *)(r + RIDER_TRICKS + 0x2 + i * 4);
        if (s == 0) {
            s = *(s16 *)(r + RIDER_TRICKS + i * 4);
        }
        *(s16 *)(v + 0x1C + i * 2) = -1;
        if (s >= 0) {
            for (k = 0; k < 13; k++) {
                if (s == *(s16 *)(r + RIDER_COMMANDS + 0x6 + k * 0x48)) {
                    *(s16 *)(v + 0x1C + i * 2) = k;
                    break;
                }
            }
            s = sd_bp_80097BAC[k];
            if (i != 0) {
                v[4 + i] = s + s / 2;
            } else {
                v[4] = s;
            }
        }
    }
    v[3] = v[4] != 0 ? *(s32 *)(in + 0x24) + 0x14 : 0;
    dx = pos[0] - *(s32 *)(v + 0x28);
    dz = pos[2] - *(s32 *)(v + 0x2C);
    *(u16 *)(v + 0x10) = (u32)SquareRoot0(dx * dx + dz * dz) >> 8;
    pct = *(s32 *)(v + 0x18) * 100 / *(s32 *)(r + RIDER_BOARD + 0x20);
    if (pct < 50) {
        k = pct / 10;
    } else {
        if (pct >= 99) {
            pct = 100;
        }
        k = (pct - 50) / 5 + 5;
    }
    v[0] = sd_bp_80097BE0[k];
    s = *(s32 *)(in + 0x1C);
    *(s16 *)(v + 0x20) = s;
    *(s16 *)(v + 0xA) = (s >= 0 ? s : -s) * 25 * 2;
    v[2] = (v[1] == 0 ? -(s > 0) : s >> 31) & 0x1E;
    v[7] = 0;
    s = *(s32 *)(in + 0x18);
    *(s16 *)(v + 0x22) = s;
    *(s16 *)(v + 0xC) = (s >= 0 ? s : -s) * 25 * 8;
    if (*(s32 *)(in + 0x1C) != 0 && *(s32 *)(in + 0x18) != 0) {
        *(s16 *)(v + 0xE) = *(s16 *)(v + 0x24) != 0 ? 100 : 50;
    }
    if (*(s32 *)(in + 4) != 0) {
        s_comb_8006A1A0(v);
    }
    return s_comb_8006A230(v);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_bp_80068BA0);
#endif

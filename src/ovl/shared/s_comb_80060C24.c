/* for: bp comb free hp omt sbc1 sbc2 tm vs */
#ifdef NON_MATCHING
/* Smooth a value with the last 4 readings (s16 at 0x108): when the history
   all lies on one side of ref, clamp it to v; then shift v in and move ref
   towards the oldest reading (by at least 5, plus 1/64 of the gap; HP: 1/32 down, 1/16 up) */
s16 s_comb_80060C24(u8 *obj, s16 v, s16 ref) {
    s16 *h = (s16 *)(obj + 0x108);
    s32 dir = h[0] - ref;
    s32 i, j, d, old;

    for (i = 1; i < 4; i++) {
        if (h[i] != ref) {
            d = h[i] - ref;
            if (dir == 0) {
                dir = d;
            } else if (dir * d < 0) {
                dir = 0;
                break;
            }
        }
    }
    if (dir != 0) {
        if (i != 4) {
            for (j = 3; j >= 0; j--) {
                h[j] = ref;
            }
        } else if (dir > 0) {
            for (i = 0; i < 4; i++) {
                if (v < h[i]) {
                    for (j = i; j < 4; j++) {
                        h[j] = v;
                    }
                    break;
                }
            }
        } else {
            for (i = 0; i < 4; i++) {
                if (h[i] < v) {
                    for (j = i; j < 4; j++) {
                        h[j] = v;
                    }
                    break;
                }
            }
        }
    }
    old = h[0];
    for (i = 0; i < 3; i++) {
        h[i] = h[i + 1];
    }
    h[i] = v;
    if (old >= ref) {
        d = old - ref;
        if (d >= 6) {
            return ref + 5 + d / BY_RIDER(64, 64, 64, 32);
        }
    } else {
        d = ref - old;
        if (d >= 6) {
            return ref - 5 - d / BY_RIDER(64, 64, 64, 16);
        }
    }
    return old;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80060C24);
#endif

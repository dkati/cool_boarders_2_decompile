/* for: bp hp omt sbc1 sbc2 tm */
extern s16 sd_bp_80097C10[]; /* pairs: finished trick, trick that may still run */
extern u16 sd_comb_8009FF6E, sd_comb_8009FF70, sd_comb_8009FF72, sd_comb_8009FF74; /* the d-pad keys */

#ifdef NON_MATCHING
/* Trick button combos: step each of the 13 command entries (0x48 bytes
   at RO(0x890): timer, window, step, length, state, trick id, key list)
   on the newly pressed keys. A finished command returns its trick id and
   resets every other entry not allowed to follow it. */
s16 s_bp_80069028(u8 *r) {
    s32 keep[8];
    s32 cur = *(s32 *)(r + 0x28);
    s32 pressed;
    s32 done = -(*(s16 *)(r + 0x3E) == 0);
    s16 hit = 0;
    s32 i, k, n, key, dpad;
    u8 *e;

    for (i = 3; i >= 0; i--) {
        keep[i] = -1;
    }
    if (done == 0) {
        pressed = (cur ^ *(s32 *)(r + 0x80)) & cur;
        for (i = 0; i < 13; i++) {
            e = r + RO(0x890) + i * 0x48;
        again:
            key = ((u32 *)(e + 8))[e[2]];
            if (e[2] < e[3] && (pressed & key)) {
                e[0] = 0;
                if (e[2] == e[3] - 1) {
                    done = -1;
                    n = 1;
                    hit = *(s16 *)(e + 6);
                    *(s16 *)(e + 4) = -1;
                    keep[0] = hit;
                    for (k = 0; k < 5; k++) {
                        if (hit == sd_bp_80097C10[k * 2]) {
                            n++;
                            keep[n - 1] = sd_bp_80097C10[k * 2 + 1];
                        }
                    }
                    for (; n < 4; n++) {
                        keep[n] = -1;
                    }
                } else {
                    e[2]++;
                    dpad = sd_comb_8009FF70 | sd_comb_8009FF6E | sd_comb_8009FF72 | sd_comb_8009FF74;
                    if (!(key & dpad) && (((u32 *)(e + 8))[e[2]] & dpad)) {
                        goto again;
                    }
                }
            } else if (*(s16 *)(e + 4) == -1) {
                if ((key & cur) == key) {
                    hit = *(s16 *)(e + 6);
                    e[0] = 0;
                } else {
                    e[0] = e[1] + 1;
                }
            } else {
                e[0]++;
            }
            if (e[1] < e[0]) {
                e[0] = 0;
                e[2] = 0;
                *(s16 *)(e + 4) = 0;
            }
        }
        if (done == 0) {
            return hit;
        }
    }
    for (i = 0; i < 13; i++) {
        e = r + RO(0x890) + i * 0x48;
        for (k = 0; k < 4; k++) {
            if (*(s16 *)(e + 6) == keep[k]) {
                break;
            }
        }
        if (k >= 4) {
            e[0] = 0;
            e[2] = 0;
            *(s16 *)(e + 4) = 0;
        }
    }
    return hit;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_bp_80069028);
#endif

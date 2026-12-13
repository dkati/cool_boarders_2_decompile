/* for: bp hp omt sbc1 sbc2 tm */
extern s16 g_GrabPairs2[]; /* pairs: finished trick, trick that may still run */
extern u16 g_ButtonR1, g_ButtonR2, g_ButtonL1, g_ButtonL2; /* the four shoulder buttons */

#ifdef NON_MATCHING
/* Trick button combos: step each of the 13 command entries (0x48 bytes
   at RIDER_COMMANDS: timer, window, step, length, state, trick id, key list)
   on the newly pressed keys. A finished command returns its trick id and
   resets every other entry not allowed to follow it. */
s16 Trick_ReadButtons2(u8 *r) {
    s32 keep[8];
    s32 cur = *(s32 *)(r + RIDER_KEYS);
    s32 pressed;
    s32 done = -(*(s16 *)(r + RIDER_AIR) == 0);
    s16 hit = 0;
    s32 i, k, n, key, shoulder;
    u8 *e;

    for (i = 3; i >= 0; i--) {
        keep[i] = -1;
    }
    if (done == 0) {
        pressed = (cur ^ *(s32 *)(r + RIDER_LAST)) & cur;
        for (i = 0; i < 13; i++) {
            e = r + RIDER_COMMANDS + i * 0x48;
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
                        if (hit == g_GrabPairs2[k * 2]) {
                            n++;
                            keep[n - 1] = g_GrabPairs2[k * 2 + 1];
                        }
                    }
                    for (; n < 4; n++) {
                        keep[n] = -1;
                    }
                } else {
                    e[2]++;
                    shoulder = g_ButtonR2 | g_ButtonR1 | g_ButtonL1 | g_ButtonL2;
                    if (!(key & shoulder) && (((u32 *)(e + 8))[e[2]] & shoulder)) {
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
        e = r + RIDER_COMMANDS + i * 0x48;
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
INCLUDE_ASM(OVL_ASM_DIR, Trick_ReadButtons2);
#endif

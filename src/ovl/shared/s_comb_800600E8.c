#define H(o) (*(s16 *)(r + (o)))
#define W(o) (*(s32 *)(r + (o)))
extern s32 sd_comb_8009FFA4;    /* last checkpoint anyone passed */
extern s32 sd_comb_800A4A7C[];  /* times of the leader */

#ifdef NON_MATCHING
/* A rider passed a checkpoint in a race of two: note the time, show the
   gap between the two, and give the extra time of the checkpoint to the
   first one there; returns the time left */
s32 s_comb_800600E8(s32 left, s32 now) {
    s32 i, j, lap;
    s32 first = 0, second = 0;
    s32 at = 0, time = 0;
    u8 *r;

    for (i = 0; i < 2; i++) {
        r = sd_comb_800A5B10[i];
        lap = H(0xCB6);
        if (lap < 4) {
            W(0xE10 + lap * 4) = now;
            if (H(0x491C) == 1) {
                sd_comb_800A4A7C[lap] = now;
            }
        }
        if (lap >= 2 && H(0xCB8) < lap) {
            if (lap < 4) {
                if (lap <= sd_comb_8009FFA4) {
                    W(0x7E4) = 0;
                } else {
                    sd_comb_8009FFA4 = lap;
                    left += ((s32 *)sd_comb_800A5AE0)[lap - 1];
                    for (j = 0; j < 2; j++) {
                        *(s32 *)(sd_comb_800A5B10[j] + 0x7E0) = 0;
                    }
                }
            } else {
                H(0xCD2) = W(0xCBC);
            }
        } else if (W(0x7E4) == 0) {
            W(0x7E4) = -1;
        }
    }
    for (i = 0; i < 2; i++) {
        r = sd_comb_800A5B10[i];
        if (H(0x491C) == 1) {
            first = i;
        }
        if (W(0x7E4) == 0) {
            lap = H(0xCB6) - 1;
            W(0x7E8) = W(0xE10 + lap * 4) - sd_comb_800A4A7C[lap];
            if (H(0x491C) == 2) {
                at = lap;
                time = W(0xE10 + lap * 4);
                second = i;
            }
        }
    }
    if (at != 0) {
        r = sd_comb_800A5B10[first];
        W(0x7E8) = sd_comb_800A4A7C[at] - time;
        W(0x7E4) = 0;
        if (W(0x7E8) == 0) {
            r = sd_comb_800A5B10[second];
            W(0x7E8) = 0;
            W(0x7E4) = 0;
        }
    }
    return left;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_800600E8);
#endif
#undef H
#undef W

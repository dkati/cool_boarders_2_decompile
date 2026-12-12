/* for: bp free hp omt sbc1 tm */
#define H(o) (*(s16 *)(r + (o)))
#define W(o) (*(s32 *)(r + (o)))
extern s32 sd_bp_8009D664;    /* state of the race */
extern s32 sd_bp_8009E998[];  /* times of the leader */
extern s32 *sd_bp_8009FA40;   /* best split times */

#ifdef NON_MATCHING
/* A rider passed a checkpoint: note the time, show the split (against the
   best one) and give the extra time of the checkpoint; returns the time
   left */
s32 s_bp_8005F5BC(s32 left, s32 now) {
    s32 i, lap, prev;
    u8 *r;

    for (i = 0; i < RIDERS; i++) {
        r = sd_comb_800A5B10[i];
        lap = H(RO(0xCB6));
        prev = H(RO(0xCB8));
        if (lap < 4) {
            W(RO(0xE10) + prev * 4) = now;
            if (H(RO(0x491C)) == 1) {
                sd_bp_8009E998[prev] = now;
            }
        }
        if (lap >= 2 && prev < lap) {
            if (lap < 4) {
                W(0x7E0) = 0;
                W(0x7E4) = 0;
                W(0x7E8) = now - W(RO(0xE10) + lap * 4 - 8) - sd_bp_8009FA40[lap - 2];
            }
            if (i == 0) {
                if (lap < 4) {
                    W(RO(0xE10) + lap * 4) = now;
                    left += ((s32 *)sd_comb_800A5AE0)[lap - 1];
                } else {
                    sd_bp_8009D664 = 5; /* finished */
                }
            }
        } else if (W(0x7E4) == 0) {
            W(0x7E4) = -1;
        }
    }
    return left;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_bp_8005F5BC);
#endif
#undef H
#undef W

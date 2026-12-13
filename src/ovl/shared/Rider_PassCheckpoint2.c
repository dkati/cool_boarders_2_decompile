/* for: bp free hp omt sbc1 tm */
#define H(o) (*(s16 *)(r + (o)))
#define W(o) (*(s32 *)(r + (o)))
extern s32 g_RaceEnd;    /* state of the race */
extern s32 sd_bp_8009E998[];  /* times of the leader */
extern s32 *sd_bp_8009FA40;   /* best split times */

#ifdef NON_MATCHING
/* A rider passed a checkpoint: note the time, show the split (against the
   best one) and give the extra time of the checkpoint; returns the time
   left */
s32 Rider_PassCheckpoint2(s32 left, s32 now) {
    s32 i, lap, prev;
    u8 *r;

    for (i = 0; i < RIDERS; i++) {
        r = g_Riders[i];
        lap = H(RIDER_CHECKPOINT);
        prev = H(RIDER_LAST_CHECKPOINT);
        if (lap < 4) {
            W(RIDER_SPLITS + prev * 4) = now;
            if (H(RIDER_PLACE) == 1) {
                sd_bp_8009E998[prev] = now;
            }
        }
        if (lap >= 2 && prev < lap) {
            if (lap < 4) {
                W(RIDER_CHECKPOINT_SIGN) = 0;
                W(RIDER_GAP) = 0;
                W(RIDER_GAP_TIME) = now - W(RIDER_SPLITS + lap * 4 - 8) - sd_bp_8009FA40[lap - 2];
            }
            if (i == 0) {
                if (lap < 4) {
                    W(RIDER_SPLITS + lap * 4) = now;
                    left += ((s32 *)sd_comb_800A5AE0)[lap - 1];
                } else {
                    g_RaceEnd = 5; /* finished */
                }
            }
        } else if (W(RIDER_GAP) == 0) {
            W(RIDER_GAP) = -1;
        }
    }
    return left;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_PassCheckpoint2);
#endif
#undef H
#undef W

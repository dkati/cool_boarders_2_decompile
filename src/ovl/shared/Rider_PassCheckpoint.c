#define H(o) (*(s16 *)(r + (o)))
#define W(o) (*(s32 *)(r + (o)))
extern s32 g_LastCheckpoint;    /* last checkpoint anyone passed */
extern s32 g_LeaderSplits[];  /* times of the leader */

#ifdef NON_MATCHING
/* A rider passed a checkpoint in a race of two: note the time, show the
   gap between the two, and give the extra time of the checkpoint to the
   first one there; returns the time left */
s32 Rider_PassCheckpoint(s32 left, s32 now) {
    s32 i, j, lap;
    s32 first = 0, second = 0;
    s32 at = 0, time = 0;
    u8 *r;

    for (i = 0; i < 2; i++) {
        r = g_Riders[i];
        lap = H(RIDER_CHECKPOINT);
        if (lap < 4) {
            W(RIDER_SPLITS + lap * 4) = now;
            if (H(RIDER_PLACE) == 1) {
                g_LeaderSplits[lap] = now;
            }
        }
        if (lap >= 2 && H(RIDER_LAST_CHECKPOINT) < lap) {
            if (lap < 4) {
                if (lap <= g_LastCheckpoint) {
                    W(RIDER_GAP) = 0;
                } else {
                    g_LastCheckpoint = lap;
                    left += ((s32 *)g_SectionTimes)[lap - 1];
                    for (j = 0; j < 2; j++) {
                        *(s32 *)(g_Riders[j] + 0x7E0) = 0;
                    }
                }
            } else {
                H(RIDER_FINISH) = W(RIDER_TIME);
            }
        } else if (W(RIDER_GAP) == 0) {
            W(RIDER_GAP) = -1;
        }
    }
    for (i = 0; i < 2; i++) {
        r = g_Riders[i];
        if (H(RIDER_PLACE) == 1) {
            first = i;
        }
        if (W(RIDER_GAP) == 0) {
            lap = H(RIDER_CHECKPOINT) - 1;
            W(RIDER_GAP_TIME) = W(RIDER_SPLITS + lap * 4) - g_LeaderSplits[lap];
            if (H(RIDER_PLACE) == 2) {
                at = lap;
                time = W(RIDER_SPLITS + lap * 4);
                second = i;
            }
        }
    }
    if (at != 0) {
        r = g_Riders[first];
        W(RIDER_GAP_TIME) = g_LeaderSplits[at] - time;
        W(RIDER_GAP) = 0;
        if (W(RIDER_GAP_TIME) == 0) {
            r = g_Riders[second];
            W(RIDER_GAP_TIME) = 0;
            W(RIDER_GAP) = 0;
        }
    }
    return left;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_PassCheckpoint);
#endif
#undef H
#undef W

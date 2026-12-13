#define H(o) (*(s16 *)(r + (o)))
#define W(o) (*(s32 *)(r + (o)))
extern s32 g_RaceEnd;    /* state of the race */
extern s32 g_LeaderTimes[];      /* times of the leader */
extern void Speech_Say();
extern int rand();

#ifdef NON_MATCHING
/* A rider passed a checkpoint (SBC2, three riders): note the time, give
   the extra time of the checkpoint and let the speaker comment on the
   player's place; returns the time left */
s32 Rider_PassCheckpoint2(s32 left, s32 now) {
    s32 i, lap;
    u8 *r = g_Riders[0];
    s32 place = *(s16 *)(*(u8 **)(r + RIDER_START) + 0x58);

    for (i = 0; i < RIDERS; i++) {
        r = g_Riders[i];
        lap = H(RIDER_CHECKPOINT);
        if (lap < 4) {
            W(RIDER_SPLITS + lap * 4) = now;
            if (H(RIDER_PLACE) == 1) {
                g_LeaderTimes[lap] = now;
            }
        }
        if (lap >= 2 && H(RIDER_LAST_CHECKPOINT) < lap) {
            if (lap == 4) {
                W(RIDER_SPLITS + 3 * 4) = now;
            }
            if (lap < 4) {
                W(RIDER_CHECKPOINT_SIGN) = 0;
            }
            if (i == 0) {
                if (lap < 4) {
                    left += ((s32 *)g_SectionTimes)[lap - 1];
                    Speech_Say(rand() & 1 ? 0x19 : 0x1A);
                    if (place == 1) {
                        Speech_Say(rand() & 1 ? 0x1B : 0x1C);
                    }
                    if (place >= 7) {
                        Speech_Say(rand() & 1 ? 0x1D : 0x1E);
                    }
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

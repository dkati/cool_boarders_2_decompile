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
    Rider *r;

    for (i = 0; i < 2; i++) {
        r = g_Riders[i];
        lap = r->checkpoint;
        if (lap < 4) {
            r->record.splits[lap] = now;
            if (r->place == 1) {
                g_LeaderSplits[lap] = now;
            }
        }
        if (lap >= 2 && r->lastCheckpoint < lap) {
            if (lap < 4) {
                if (lap <= g_LastCheckpoint) {
                    r->gap = 0;
                } else {
                    g_LastCheckpoint = lap;
                    left += ((s32 *)g_SectionTimes)[lap - 1];
                    for (j = 0; j < 2; j++) {
                        g_Riders[j]->checkpointSign = 0;
                    }
                }
            } else {
                r->record.finish = r->time;
            }
        } else if (r->gap == 0) {
            r->gap = -1;
        }
    }
    for (i = 0; i < 2; i++) {
        r = g_Riders[i];
        if (r->place == 1) {
            first = i;
        }
        if (r->gap == 0) {
            lap = r->checkpoint - 1;
            r->gapTime = r->record.splits[lap] - g_LeaderSplits[lap];
            if (r->place == 2) {
                at = lap;
                time = r->record.splits[lap];
                second = i;
            }
        }
    }
    if (at != 0) {
        r = g_Riders[first];
        r->gapTime = g_LeaderSplits[at] - time;
        r->gap = 0;
        if (r->gapTime == 0) {
            r = g_Riders[second];
            r->gapTime = 0;
            r->gap = 0;
        }
    }
    return left;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_PassCheckpoint);
#endif

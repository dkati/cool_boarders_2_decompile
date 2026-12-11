/* Near-match drafts (step 61).
   func_80017DE8 (format the card) is func_800178CC + func_80017CFC + func_80017A00
   inlined, then format("bu00:"). Marking 178CC and 17A00 `inline` (GCC 2.7 still emits
   them) reproduces the extra pointer copy the original has for the inlined parameter.
   Still wrong in both: the original computes j*4 (the index into `results`) inside
   the wait loop, in the delay slot of the TestEvent call, and keeps it in a saved
   register. Here it is computed after the loop. */

s32 func_80017CFC(s32 *events) {
    CardResults4 results;
    s32 i;
    s32 j;
    s32 retry;
    s32 *p;

    results = D_80010238;
    for (i = 0, p = events; i < 4; i++) {
        TestEvent(*p++);
    }
    retry = 0;
    do {
        _card_load(0);
        j = 0;
    wait:
        p = events;
        while (TestEvent(*p) == 0) {
            j++;
            p++;
            if (j >= 4) {
                j = 0;
                goto wait;
            }
        }
        if (j == 0) {
            break;
        }
        retry++;
    } while (retry < 16);
    return results.v[j];
}

s32 func_80017DE8(void) {
    s32 events[8];
    CardResults4 results;
    s32 i;
    s32 j;
    s32 r;
    s32 retry;
    s32 *p;

    func_800178CC(events);
    results = D_80010238;
    for (i = 0; i < 4; i++) {
        TestEvent(events[i]);
    }
    retry = 0;
    do {
        _card_load(0);
        j = 0;
    wait:
        p = events;
        while (TestEvent(*p) == 0) {
            j++;
            p++;
            if (j >= 4) {
                j = 0;
                goto wait;
            }
        }
        if (j == 0) {
            break;
        }
        retry++;
    } while (retry < 16);
    r = results.v[j];
    func_80017A00(events);
    j = -1;
    if (r == 1) {
        j = format(D_80010248) - 1;
    }
    return j;
}

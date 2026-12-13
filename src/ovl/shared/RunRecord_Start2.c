/* for: bp hp omt sbc1 sbc2 tm */
extern void bzero();
extern void Trick_Clear();

#ifdef NON_MATCHING
/* Start a run record (at RIDER_RECORD): clear it, note the
   course and mode, set up its tracks and the live one, the running sums
   of the per-part times, and take a saved record (e.g. the ghost) when it
   is for this course and mode */
void RunRecord_Start2(Rider *r, u16 *start, u8 *saved) {
    u8 *rec = &r->record;
    s16 mode = g_Race->course;
    s32 *part = (s32 *)g_SectionTimes;
    s32 i, j;

    r->frames = 0;
    r->time = 0;
    bzero(rec, REC_SIZE);
    r->record.active = 0;
    r->record.mirror = g_Mirrored;
    *(s8 *)&r->record.course = mode;
    r->record.rider = start[0];
    r->record.finish = 0;
    r->record.frames = 0;
    r->record.falls = 0;
    r->record.rule = 0;
    r->record.boardType = start[1];
    for (i = 0; i < REC_TRACKS; i++) {
        Trick_Clear(rec + 0x14 + i * TRICK_SIZE);
    }
    Trick_Clear(&r->jump);
    r->tricks = rec + 0x14;
#ifdef PORT
    /* Some modes have no part table (NULL). The PS1 then reads RAM address 0,
       the mirror of 0x80000000, where the PC port keeps PS1 RAM too. */
    if (part == NULL) {
        part = (s32 *)0x80000000;
    }
#endif
    for (i = 0; i < 4; i++) {
        *(s32 *)(rec + REC_SUMS + i * 4) = 0;
        for (j = 0; j < i; j++) {
            *(s32 *)(rec + REC_SUMS + i * 4) += part[j];
        }
    }
    if (saved != NULL && *(s32 *)saved != 0 && saved[9] == g_Race->course
        && (s8)saved[8] == g_Mirrored) {
        *(RunRecord *)rec = *(RunRecord *)saved;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, RunRecord_Start2);
#endif

/* for: bp hp omt sbc1 sbc2 tm */
extern void bzero();
extern void Trick_Clear();

#ifdef NON_MATCHING
/* Start a run record: clear it, note the
   course and mode, set up its tracks and the live one, the running sums
   of the per-part times, and take a saved record (e.g. the ghost) when it
   is for this course and mode */
void RunRecord_Start2(Rider *r, u16 *start, RunRecord *saved) {
    RunRecord *rec = &r->record;
    s16 mode = g_Race->course;
    s32 *part = (s32 *)g_SectionTimes;
    s32 i, j;

    r->frames = 0;
    r->time = 0;
    bzero(rec, sizeof(RunRecord));
    r->record.active = 0;
    r->record.mirror = g_Mirrored;
    r->record.course = mode;
    r->record.rider = start[0];
    r->record.finish = 0;
    r->record.frames = 0;
    r->record.falls = 0;
    r->record.rule = 0;
    r->record.boardType = start[1];
    for (i = 0; i < REC_TRACKS; i++) {
        Trick_Clear(&rec->tracks[i]);
    }
    Trick_Clear(&r->jump);
    r->tricks = rec->tracks;
#ifdef PORT
    /* Some modes have no part table (NULL). The PS1 then reads RAM address 0,
       the mirror of 0x80000000, where the PC port keeps PS1 RAM too. */
    if (part == NULL) {
        part = (s32 *)0x80000000;
    }
#endif
    for (i = 0; i < 4; i++) {
        rec->splits[i] = 0;
        for (j = 0; j < i; j++) {
            rec->splits[i] += part[j];
        }
    }
    if (saved != NULL && saved->active != 0 && saved->course == g_Race->course
        && saved->mirror == g_Mirrored) {
        *rec = *saved;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, RunRecord_Start2);
#endif

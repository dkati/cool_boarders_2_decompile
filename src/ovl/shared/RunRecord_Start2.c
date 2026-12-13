/* for: bp hp omt sbc1 sbc2 tm */
#define H(o) (*(s16 *)(r + (o)))
#define W(o) (*(s32 *)(r + (o)))
#define B(o) (*(s8 *)(r + (o)))
extern void bzero();
extern void s_comb_80074F6C();

#ifdef NON_MATCHING
/* Start a run record (at RIDER_RECORD): clear it, note the
   course and mode, set up its tracks and the live one, the running sums
   of the per-part times, and take a saved record (e.g. the ghost) when it
   is for this course and mode */
void RunRecord_Start2(u8 *r, u16 *start, u8 *saved) {
    u8 *rec = r + RIDER_RECORD;
    s16 mode = g_Race->course;
    s32 *part = (s32 *)sd_comb_800A5AE0;
    s32 i, j;

    W(RIDER_FRAMES) = 0;
    W(RIDER_TIME) = 0;
    bzero(rec, REC_SIZE);
    W(RIDER_RECORD) = 0;
    B(RIDER_RECORD + 0x8) = g_Mirrored;
    B(RIDER_RECORD + 0x9) = mode;
    H(RIDER_RECORD + 0xA) = start[0];
    H(RIDER_FINISH) = 0;
    H(RIDER_RECORD_END) = 0;
    H(RIDER_FALLS) = 0;
    W(RIDER_RECORD + 0x4) = 0;
    H(RIDER_RECORD + 0xC) = start[1];
    for (i = 0; i < REC_TRACKS; i++) {
        s_comb_80074F6C(rec + 0x14 + i * 0x34);
    }
    s_comb_80074F6C(r + RIDER_JUMP);
    *(u8 **)(r + RIDER_TRICK_LIST) = rec + 0x14;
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
        *(ShBlock3BF4 *)rec = *(ShBlock3BF4 *)saved;
    }
}
#undef H
#undef W
#undef B
#else
INCLUDE_ASM(OVL_ASM_DIR, RunRecord_Start2);
#endif

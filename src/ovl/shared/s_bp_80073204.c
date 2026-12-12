/* for: bp omt sbc1 sbc2 tm */
#define H(o) (*(s16 *)(r + (o)))
#define W(o) (*(s32 *)(r + (o)))
#define B(o) (*(s8 *)(r + (o)))
extern void bzero();
extern void s_comb_80074F6C();

#ifdef NON_MATCHING
/* Start a run record (the 0x3BF4-byte block at RO(0xCC4)): clear it, note the
   course and mode, set up its 6 tracks and the live one, the running sums
   of the per-part times, and take a saved record (e.g. the ghost) when it
   is for this course and mode */
void s_bp_80073204(u8 *r, u16 *start, u8 *saved) {
    u8 *rec = r + RO(0xCC4);
    s16 mode = sd_comb_800A5D5C->unk14;
    s32 *part = (s32 *)sd_comb_800A5AE0;
    s32 i, j;

    W(RO(0xCC0)) = 0;
    W(RO(0xCBC)) = 0;
    bzero(rec, 0x3BF4);
    W(RO(0xCC4)) = 0;
    B(RO(0xCCC)) = sd_comb_8009A4FC;
    B(RO(0xCCD)) = mode;
    H(RO(0xCCE)) = start[0];
    H(RO(0xCD2)) = 0;
    H(RO(0xCD4)) = 0;
    H(RO(0xCD6)) = 0;
    W(RO(0xCC8)) = 0;
    H(RO(0xCD0)) = start[1];
    for (i = 0; i < 6; i++) {
        s_comb_80074F6C(rec + 0x14 + i * 0x34);
    }
    s_comb_80074F6C(r + RO(0x854));
    *(u8 **)(r + RO(0x850)) = rec + 0x14;
#ifdef PORT
    /* Some modes have no part table (NULL). The PS1 then reads RAM address 0,
       the mirror of 0x80000000, where the PC port keeps PS1 RAM too. */
    if (part == NULL) {
        part = (s32 *)0x80000000;
    }
#endif
    for (i = 0; i < 4; i++) {
        *(s32 *)(rec + 0x14C + i * 4) = 0;
        for (j = 0; j < i; j++) {
            *(s32 *)(rec + 0x14C + i * 4) += part[j];
        }
    }
    if (saved != NULL && *(s32 *)saved != 0 && saved[9] == sd_comb_800A5D5C->unk14
        && (s8)saved[8] == sd_comb_8009A4FC) {
        *(ShBlock3BF4 *)rec = *(ShBlock3BF4 *)saved;
    }
}
#undef H
#undef W
#undef B
#else
INCLUDE_ASM(OVL_ASM_DIR, s_bp_80073204);
#endif

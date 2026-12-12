#define H(o) (*(s16 *)(r + (o)))
#define W(o) (*(s32 *)(r + (o)))
extern s32 sd_bp_8009D664;    /* state of the race */
extern s32 D_8009A52C[];      /* times of the leader */
extern void func_800166DC();
extern int rand();

#ifdef NON_MATCHING
/* A rider passed a checkpoint (SBC2, three riders): note the time, give
   the extra time of the checkpoint and let the speaker comment on the
   player's place; returns the time left */
s32 s_bp_8005F5BC(s32 left, s32 now) {
    s32 i, lap;
    u8 *r = sd_comb_800A5B10[0];
    s32 place = *(s16 *)(*(u8 **)(r + RO(0x4920)) + 0x58);

    for (i = 0; i < RIDERS; i++) {
        r = sd_comb_800A5B10[i];
        lap = H(RO(0xCB6));
        if (lap < 4) {
            W(RO(0xE10) + lap * 4) = now;
            if (H(RO(0x491C)) == 1) {
                D_8009A52C[lap] = now;
            }
        }
        if (lap >= 2 && H(RO(0xCB8)) < lap) {
            if (lap == 4) {
                W(RO(0xE10) + 3 * 4) = now;
            }
            if (lap < 4) {
                W(0x7E0) = 0;
            }
            if (i == 0) {
                if (lap < 4) {
                    left += ((s32 *)sd_comb_800A5AE0)[lap - 1];
                    func_800166DC(rand() & 1 ? 0x19 : 0x1A);
                    if (place == 1) {
                        func_800166DC(rand() & 1 ? 0x1B : 0x1C);
                    }
                    if (place >= 7) {
                        func_800166DC(rand() & 1 ? 0x1D : 0x1E);
                    }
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

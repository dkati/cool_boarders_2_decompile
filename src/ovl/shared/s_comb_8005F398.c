#define H(r, o) (*(s16 *)((r) + (o)))
#define W(r, o) (*(s32 *)((r) + (o)))
extern s32 sd_comb_8009FF98;

#ifdef NON_MATCHING
/* In a two-rider race at the finish (state 3 or 4), work out the place
   (1 or 2) of rider p from the two riders' totals (state 4: final score) */
s16 s_comb_8005F398(u8 *p) {
    s32 tot[2];
    s32 sc[2];
    s16 course = sd_comb_800A5D5C->unk14;
    s32 i;
    s32 j;
    s32 n;
    s16 k;
    s16 v;
    s16 a;
    s16 b;
    u8 *r;

    if (sd_comb_8009FF98 < 5 && sd_comb_8009FF98 >= 3) {
        for (i = 0; i < 2; i++) {
            r = sd_comb_800A5B10[i];
            k = H(r, 0xCB6);
            if (k >= 4) {
                k = 3;
            }
            n = H(r, 0x88A);
            tot[i] = 0;
            for (j = 0; j < n; j++) {
                tot[i] += W(*(u8 **)(r + 0x850) + j * 0x34, 0x14);
            }
            if (sd_comb_8009FF98 == 4) {
                sc[i] = s_comb_8005FC1C(course, tot[i], W(r, 0xE10 + k * 4) - W(r, 0xE10), H(r, 0xCD6));
            } else {
                sc[i] = tot[i];
            }
        }
        if (sc[0] == sc[1]) {
            a = 1;
            b = 1;
        } else if (sc[0] >= sc[1]) {
            a = 1;
            b = 2;
        } else {
            a = 2;
            b = 1;
        }
        v = b;
        if (p == sd_comb_800A5B10[0]) {
            v = a;
        }
        H(p, 0x491C) = v;
        H(*(u8 **)(p + 0x4920), 0x58) = v;
    } else {
        v = H(p, 0x491C);
    }
    return v;
}
#undef H
#undef W
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8005F398);
#endif

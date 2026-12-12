/* for: bp hp omt sbc1 tm */
extern s32 sd_comb_800A5AE8;
extern u8 *sd_comb_800A5B10[2];
extern s32 s_comb_8007DBB8();

#ifdef NON_MATCHING
/* Race places: by progress along the course, and when two riders are on
   the same triangle by who is ahead along the course direction */
void s_bp_8005EA24(void) {
    s32 tri[1], rank[1], prog[1];
    s16 course = sd_comb_800A5D5C->unk14;
    s32 i, j, k, n, a, t;
    s16 *nb;
    u8 *ri, *rj, *c0, *c1;

    for (i = 0; i < 1; i++) {
        rank[i] = i + 1;
        tri[i] = *(s16 *)(sd_comb_800A5B10[i] + 0x94);
        prog[i] = s_comb_8007DBB8(course, tri[i]);
    }
    for (i = 0; i < 1; i++) {
        for (j = 0; j < 1; j++) {
            if (j == i) {
                continue;
            }
            if (prog[i] < prog[j]) {
                if (rank[i] < rank[j]) {
                    t = rank[i];
                    rank[i] = rank[j];
                    rank[j] = t;
                }
            } else if (tri[i] == tri[j]) {
                n = tri[i];
                c0 = (u8 *)(sd_comb_800A5AE8 + n * 0x38);
                nb = (s16 *)(c0 + 0xC);
                for (k = 0; k < 3; k++) {
                    if (n < nb[k]) {
                        n = nb[k];
                    }
                }
                ri = sd_comb_800A5B10[i];
                rj = sd_comb_800A5B10[j];
                c1 = (u8 *)(sd_comb_800A5AE8 + n * 0x38);
                a = ratan2(*(s32 *)(rj + 0x84) - *(s32 *)(ri + 0x84), *(s32 *)(rj + 0x8C) - *(s32 *)(ri + 0x8C));
                a -= ratan2(*(s32 *)(c1 + 0) - *(s32 *)(c0 + 0), *(s32 *)(c1 + 8) - *(s32 *)(c0 + 8));
                a = (a << 20) >> 20;
                if ((u32)(a + 0x400) >= 0x801 ? rank[j] < rank[i] : rank[i] < rank[j]) {
                    t = rank[i];
                    rank[i] = rank[j];
                    rank[j] = t;
                }
            }
        }
    }
    for (i = 0; i < 1; i++) {
        *(s16 *)(sd_comb_800A5B10[i] + RO(0x491C)) = rank[i];
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_bp_8005EA24);
#endif

typedef struct {
    s32 unk0;
    u8 *unk4;
} S8006AB40;
extern void s_comb_80076FA0();

#ifdef NON_MATCHING
/* Draw n / 1000 with 2 digits (at most 99) */
void s_comb_8006AB40(S8006AB40 *w, u32 n, s32 x, s32 y) {
    u8 *p = w->unk4 + 0xC;

    n /= 1000;
    if (n >= 100) {
        n = 99;
    }
    s_comb_80076FA0(p, n, x, y - 0x68, 2);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8006AB40);
#endif

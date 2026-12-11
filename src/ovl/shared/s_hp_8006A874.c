typedef struct {
    s32 unk0;
    u8 *unk4;
} S_hp_8006A874;
extern void s_comb_80076FA0();

#ifdef NON_MATCHING
/* Draw n / 1000 with 3 digits (at most 999) */
void s_hp_8006A874(S_hp_8006A874 *w, u32 n, s32 x, s32 y) {
    u8 *p = w->unk4 + 0xC;

    n /= 1000;
    if (n >= 1000) {
        n = 999;
    }
    s_comb_80076FA0(p, n, x - 10, y - 0x68, 3);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_hp_8006A874);
#endif

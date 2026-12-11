typedef struct {
    u8 b[4];
} S80078470;
extern S80078470 sd_comb_80099210;
extern s32 sd_comb_800A5D28;
extern void s_comb_80077EE4();
extern void s_comb_8007735C();
extern void s_comb_80095E90();

#ifdef NON_MATCHING
void s_comb_80078470(ShWidget *w, s32 x, s32 y, s32 a3, s32 a4, s32 a5) {
    u8 *ot = w->unk4 + 0xC;
    S80078470 c = sd_comb_80099210;

    s_comb_80077EE4(w, x, y, a3);
    y += 9;
    s_comb_80077EE4(w, x, y, a4);
    y += 9;
    s_comb_8007735C(ot, a5, x, y, 5, -1);
    s_comb_80095E90(w->unk4 + 0xC, sd_comb_800A5D28, &c, x + 0x28, y, 0);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80078470);
#endif

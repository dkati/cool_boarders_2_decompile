typedef struct {
    s32 v;
    s32 pad;
} S80081270; /* two interleaved tables: 8009FEC0 and 8009FEC4 */
extern S80081270 sd_comb_8009FEC0[];
extern S80081270 sd_comb_8009FEC4[];
extern u16 sd_comb_8009FF40;
extern s32 sd_comb_800A57C8;
extern s32 sd_comb_800A57CC;
extern s32 sd_comb_800A57D0;
extern s32 sd_comb_800A57D4;
extern s16 sd_comb_800A57D8;

#ifdef NON_MATCHING
void s_comb_80081270(s16 arg0) {
    sd_comb_800A57D0 = 0;
    sd_comb_800A57D4 = 0;
    sd_comb_800A57D8 = arg0;
    sd_comb_8009FF40++;
    sd_comb_800A57CC = sd_comb_8009FEC4[sd_comb_800A5D5C->unk14].v;
    sd_comb_800A57C8 = sd_comb_8009FEC0[sd_comb_800A5D5C->unk14].v;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80081270);
#endif

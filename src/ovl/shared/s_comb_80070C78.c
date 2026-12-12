typedef struct {
    u32 unk0;
    u16 unk4;
    u16 unk6;
    s32 unk8; /* offset */
    s32 unkC; /* offset */
} S80070C78;
extern u8 *sd_comb_800A4B80;
extern u8 *sd_comb_800A4B84;
extern u16 sd_comb_800A4B88;
extern u16 sd_comb_800A4B8C;
extern s32 sd_comb_800A5AE8;

#ifdef NON_MATCHING
void s_comb_80070C78(s32 arg0, S80070C78 *h) {
    sd_comb_800A5AE8 = arg0 + 8;
    if (h == NULL) { /* Trick Master has none; the original reads address 0 */
        sd_comb_800A4B80 = NULL;
        sd_comb_800A4B84 = NULL;
        sd_comb_800A4B88 = 0;
        sd_comb_800A4B8C = 0;
        return;
    }
    sd_comb_800A4B80 = (u8 *)h + h->unk8;
    sd_comb_800A4B88 = h->unk4;
    sd_comb_800A4B8C = h->unk6;
    sd_comb_800A4B84 = (u8 *)h + h->unkC;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80070C78);
#endif

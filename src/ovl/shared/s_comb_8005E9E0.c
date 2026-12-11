extern s16 sd_comb_800980DC[];
extern s16 sd_comb_800980DE[];
extern s32 sd_comb_800A5D2C;
extern u32 *s_comb_8007F2D4();
extern void s_comb_80080FD8();
extern void s_comb_800810C4();
extern void s_comb_80081184();

#ifdef NON_MATCHING
/* Course event (kind, id): run what the 4-entry table lists for it */
void s_comb_8005E9E0(s32 a0, s32 a1, s32 kind, s32 id) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (kind == sd_comb_800980DC[i * 2] && id == sd_comb_800980DE[i * 2]) {
            switch (kind) {
            case 2:
                D_80058ACC = s_comb_8007F2D4(a0, *(s16 *)&sd_comb_8009A4FC, D_80058ACC, a1);
                break;
            case 7:
                s_comb_80080FD8();
                break;
            case 9:
                s_comb_800810C4();
                break;
            }
        }
    }
    if (kind == 9 && ((u32)(id - 0x8E) < 3 || (u32)(id - 0xB4) < 5)) {
        s_comb_80081184(sd_comb_800A5D2C);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8005E9E0);
#endif

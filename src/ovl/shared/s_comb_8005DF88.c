/* for: bp comb free hp omt sbc1 sbc2 vs */
typedef struct {
    u8 pad0[0xC];
    s16 nb[3];
} S8005DF88_T;
extern s32 sd_comb_800A4A28;
#ifdef OVL_SBC2
extern u8 g_RacerInPlace; /* the last of 8 bytes */
#endif
extern void *sd_comb_800A4A2C;
extern s32 sd_comb_800A4A90;
extern s32 g_CoursePieces;
extern s32 sd_comb_800A5D64;
extern void s_comb_8005E0D8();
extern void GsSetLightMatrix();

#ifdef NON_MATCHING
/* Set up the course pieces around triangle idx and the one it is in */
void s_comb_8005DF88(s32 a0, s32 a1, s32 a2, s32 a3, s32 idx) {
    S8005DF88_T *t;
    s32 i;

#ifdef OVL_SBC2
    for (i = 7; i >= 0; i--) {
        (&g_RacerInPlace)[i - 7] = 0x80;
    }
#endif
    sd_comb_800A4A28 = 0;
    for (i = 19; i >= 0; i--) {
        ((s32 *)sd_comb_800A4A2C)[i] = -1;
    }
    GsSetLightMatrix(&g_IdentityMatrix);
    sd_comb_800A4A90 = -1;
    for (i = 0; i < 3; i++) {
        t = (S8005DF88_T *)(g_CoursePieces + idx * 0x38);
        if (t->nb[i] >= 0) {
            s_comb_8005E0D8(a0, a1, a2, t->nb[i], -1, 0, 1, 0, 0);
        }
    }
    sd_comb_800A4A90 = idx;
    s_comb_8005E0D8(a0, a1, a2, idx, -1, 0, sd_comb_800A5D64, a3, 2);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8005DF88);
#endif

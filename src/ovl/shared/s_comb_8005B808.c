/* for: comb free sbc2 vs */
#ifdef OVL_SBC2
#define RACE_BLOCKS sd_bp_8009D670
#define RACE_BUF0 sd_bp_8009E928
#define RACE_BUF1 sd_bp_8009E92C
#else
#define RACE_BLOCKS sd_comb_8009FFB8
#define RACE_BUF0 sd_comb_800A4A0C
#define RACE_BUF1 sd_comb_800A4A10
#endif
#ifdef OVL_VS
#define RACE_BUFS 2
#else
#define RACE_BUFS 1
#endif
extern void *RACE_BLOCKS[RIDERS];
extern void *RACE_BUF0[RACE_BUFS][2];
extern void *RACE_BUF1[RACE_BUFS][2];
extern void *sd_comb_800A4A2C;
extern void s_comb_8007AC50();
extern void s_comb_80079B90();

/* Free the riders' memory and the race's blocks */
void s_comb_8005B808(void) {
    s32 i;

    for (i = 0; i < RIDERS; i++) {
        s_comb_8007AC50(*(void **)(sd_comb_800A5B10[i] + RO(0x4914)));
        func_8001F378(RACE_BLOCKS[i]);
        func_8001F378(sd_comb_800A5B10[i]);
    }
    for (i = 0; i < RACE_BUFS; i++) {
        func_8001F378(RACE_BUF0[i][0]);
        func_8001F378(RACE_BUF1[i][0]);
    }
    func_8001F378(sd_comb_800A4A2C);
    s_comb_80079B90();
}
#undef RACE_BLOCKS
#undef RACE_BUF0
#undef RACE_BUF1
#undef RACE_BUFS

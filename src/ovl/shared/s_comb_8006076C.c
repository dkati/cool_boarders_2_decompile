/* for: bp comb free hp omt sbc1 sbc2 tm vs */
#if OVL_RIDER == 0
#define RUN_AGAIN s_comb_80074FD0
#else
#define RUN_AGAIN s_bp_80073420
#endif
extern u8 *sd_comb_800A5B10[3];
extern s32 RUN_AGAIN();

#ifdef NON_MATCHING
/* Give the player's rider its name / id (4 letters) and start it again */
void s_comb_8006076C(u8 *id) {
    u8 *r = sd_comb_800A5B10[0];
    s32 i;

    for (i = 0; i < 4; i++) {
        r[RO(0xCC4) + i] = id[i];
    }
    RUN_AGAIN(r);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8006076C);
#endif
#undef RUN_AGAIN

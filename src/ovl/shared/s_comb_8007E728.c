#ifdef NON_MATCHING
extern void func_80015D84();

/* Once a picture; fade > 0 = fade out in so many pictures. Returns the volume */
s32 s_comb_8007E728(s32 fade, s32 slow) {
    s32 vol;

    if (fade > 0) {
        sd_comb_8009C580 = fade;
        sd_comb_8009C57C = -1;
        sd_comb_800A4D78 = 0;
    }
    if ((sd_comb_8009C57C > 0 && sd_comb_800A4D78 < sd_comb_8009C57C) ||
        (sd_comb_8009C580 > 0 && sd_comb_800A4D78 < sd_comb_8009C580)) {
        sd_comb_800A4D78++;
    } else {
        sd_comb_800A4D78 = 0;
    }
    vol = sd_comb_8009C584;
    if (sd_comb_8009C57C > 0) {
        if (sd_comb_800A4D78 < sd_comb_8009C57C) {
            if (slow == 0) {
                sd_comb_800A4D78++;
            }
            vol = vol * sd_comb_800A4D78 / sd_comb_8009C57C;
        } else {
            sd_comb_8009C57C = -1;
        }
    } else if (fade > 0) {
        if (sd_comb_800A4D78 < sd_comb_8009C580) {
            if (slow == 0) {
                sd_comb_800A4D78++;
            }
            vol = vol * (sd_comb_8009C580 - sd_comb_800A4D78) / sd_comb_8009C580;
        } else {
            sd_comb_8009C580 = -1;
            vol = 0;
        }
    }
    func_80015D84(0x100000, vol);
    return vol;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8007E728);
#endif

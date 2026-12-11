extern char sd_comb_80098B90[];
extern void s_comb_80095E90();

#ifdef NON_MATCHING
/* A message that slides in from the right while *t counts */
void s_comb_8006C358(ShWidget *w, s32 *t, s32 paused, s32 val, s32 a4) {
    char buf[0x18];
    s32 x;
    s32 full = 0;

    if (*t > 0) {
        x = 0xB0 - *t * 8;
        if (x < 0x60) {
            x = 0x60;
            full = -1;
        }
        sprintf(buf, sd_comb_80098B90, val);
        s_comb_8009624C(sd_comb_800A5D34, 0, 0x60, 0x60, 0);
        s_comb_80095E90(w->unk4 + 0xC, sd_comb_800A5D34, buf, x, -0x20, 0);
        s_comb_8009624C(sd_comb_800A5D34, 0, 0x80, 0x80, 0x80);
    } else {
        *t = 0;
    }
    if (paused == 0) {
        if (a4 == -1) {
            if (full == a4) {
                *t = 60;
            } else if (*t < 60) {
                (*t)++;
            }
        } else {
            *t = *t - 1;
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8006C358);
#endif

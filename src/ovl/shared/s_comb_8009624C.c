#ifdef NON_MATCHING
/* Set the colour of entry i and switch its flag bit 1 on or off */
void s_comb_8009624C(s32 i, s32 on, u8 r, u8 g, u8 b) {
    ShColor *e = &sd_comb_800A5B38[i];

    e->r = r;
    e->g = g;
    e->b = b;
    if (on != 0) {
        e->flags |= 2;
    } else {
        e->flags &= ~2;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8009624C);
#endif

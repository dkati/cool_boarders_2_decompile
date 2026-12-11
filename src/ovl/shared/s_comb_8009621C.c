typedef struct {
    u8 pad0[4];
    u8 r, g, b;
    u8 pad7[0x2D];
} S8009621C;
extern S8009621C sd_comb_800A5B38[];

#ifdef NON_MATCHING
/* Set the colour of entry i */
void s_comb_8009621C(s32 i, u8 r, u8 g, u8 b) {
    S8009621C *e = sd_comb_800A5B38;

    e += i;
    e->r = r;
    e->g = g;
    e->b = b;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8009621C);
#endif

extern void s_comb_80096D78();

#ifdef NON_MATCHING
/* Text s with colour entry i at column col / row row (col < 0: centred) */
void s_comb_80095F24(u32 *ot, s32 i, char *s, s32 col, s32 row, s32 wrap) {
    ShColor *c = &sd_comb_800A5B38[i];
    s16 dx = c->unk20;
    s16 dy = c->unk22;
    s32 x;
    s32 y;

    if (col < 0) {
        x = -(strlen(s) >> 1) * c->unk10;
    } else {
        x = col * c->unk10 - (D_80058E10 >> 1);
    }
    y = 0;
    if (row >= 0) {
        y = row * c->unk12 - (D_80058E18 >> 1);
    }
    s_comb_80095D20(ot, c, s, x, y, dx, dy, wrap);
    s_comb_80096D78(ot, &c->prim);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80095F24);
#endif

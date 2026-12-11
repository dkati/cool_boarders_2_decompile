extern void s_comb_80078A7C();
extern void s_comb_80096D78();

#ifdef NON_MATCHING
/* Text s at column col / row row with the current colour entry */
void s_comb_80078924(ShWidget *w, char *s, s32 col, s32 row, s32 a4) {
    u8 *ot = w->unk4 + 0xC;
    ShColor *c = &sd_comb_800A5B38[sd_comb_800A5D34];
    s16 dx = c->unk20;
    s16 dy = c->unk22;
    s32 x;
    s32 y;

    if (col < 0) {
        x = -strlen(s) * c->unk10;
    } else {
        x = col * c->unk10 - (D_80058E10 >> 1);
    }
    y = 0;
    if (row >= 0) {
        y = row * c->unk12 - (D_80058E18 >> 1);
    }
    s_comb_80078A7C(ot, c, s, x, y, dx, dy, a4);
    s_comb_80096D78(ot, &c->prim);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80078924);
#endif

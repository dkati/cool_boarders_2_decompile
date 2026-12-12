extern void s_comb_80096DE8();

#ifdef NON_MATCHING
/* Add a coloured entry from a TIM image; returns its index or -1 */
s32 s_comb_800960E4(u32 *tim, s16 x, s16 y, s16 a3, u16 a4, s32 a5) {
    ShColor *c;
    u32 *p;
    s32 n;

    if (sd_comb_800A5B30 < 8) {
        c = &sd_comb_800A5B38[sd_comb_800A5B30];
        s_comb_80096DE8(tim, c, &c->prim, a5);
        p = tim + 1;
        c->unk10 = x;
        c->unk12 = y;
        if ((*p >> 3) & 1) {
            p++;
            c->unk2C = ((u16 *)p)[2];
            c->unk30 = ((u16 *)p)[3];
            p += *p >> 2;
        } else {
            p++;
        }
        c->unk24 = ((u16 *)p)[2];
        c->unk20 = a3;
        c->unk22 = a4;
        n = sd_comb_800A5B30++;
        c->unk28 = ((u16 *)p)[3];
    } else {
        n = -1;
    }
    return n;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_800960E4);
#endif

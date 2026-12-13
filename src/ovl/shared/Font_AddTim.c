extern void Image_LoadSprite();

#ifdef NON_MATCHING
/* Add a coloured entry from a TIM image; returns its index or -1 */
s32 Font_AddTim(u32 *tim, s16 x, s16 y, s16 a3, u16 a4, s32 a5) {
    ShFont *c;
    u32 *p;
    s32 n;

    if (g_FontCount < 8) {
        c = &g_Fonts[g_FontCount];
        Image_LoadSprite(tim, c, &c->prim, a5);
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
        n = g_FontCount++;
        c->unk28 = ((u16 *)p)[3];
    } else {
        n = -1;
    }
    return n;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Font_AddTim);
#endif

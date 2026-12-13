#ifdef NON_MATCHING
/* Set the colour of entry i and switch its flag bit 1 on or off */
void Font_SetColorMode(s32 i, s32 on, u8 r, u8 g, u8 b) {
    ShFont *e = &g_Fonts[i];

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
INCLUDE_ASM(OVL_ASM_DIR, Font_SetColorMode);
#endif

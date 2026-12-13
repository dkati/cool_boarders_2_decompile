
#ifdef NON_MATCHING
/* Set the colour of entry i */
void Font_SetColor(s32 i, u8 r, u8 g, u8 b) {
    ShFont *e = g_Fonts;

    e += i;
    e->r = r;
    e->g = g;
    e->b = b;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Font_SetColor);
#endif

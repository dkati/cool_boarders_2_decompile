extern void Draw_AddMode();

#ifdef NON_MATCHING
void Text_Draw(u32 *ot, s32 i, u8 *a2, s32 a3, s32 a4, s32 a5) {
    Text_DrawLetters(ot, &g_Fonts[i], a2, a3, a4,
                    g_Fonts[i].stepX, g_Fonts[i].stepY, a5);
    Draw_AddMode(ot, &g_Fonts[i].prim);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Text_Draw);
#endif

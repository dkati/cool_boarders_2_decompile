/* for: main_sel mode_sel omt */
extern S800896C0_F g_SmallFont2;
extern S800896C0_C g_SmallFont2Colour;
extern void *Draw_Text();
#ifdef OVL_MAIN_SEL
#define SMALL_CLUT 0x73FA
#else
#define SMALL_CLUT 0x733E
#endif

#ifdef NON_MATCHING
/* Print text in the other small font at x, y; returns the end of the packets */
void *BigAirRecords_DrawText(u_long *ot, void *pk, s32 x, s32 y, char *text) {
    S800896C0_F font = g_SmallFont2;
    S800896C0_C rgb = g_SmallFont2Colour;

    return Draw_Text(ot, pk, &font, SMALL_CLUT, x, y + 2, text, &rgb, 0);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, BigAirRecords_DrawText);
#endif
#undef SMALL_CLUT

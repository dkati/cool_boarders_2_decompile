/* for: mode_sel tm */
typedef struct { u8 c[4]; } S80088E38_C;
#ifdef OVL_MODE_SEL
#define SMALL_CLUT 0x74FB
#else
#define SMALL_CLUT 0x7330
#endif
extern RECT g_ParkCountsFont;
extern RECT g_ParkCountsDigits;
extern S80088E38_C g_ParkCountsColour;
extern char g_CompletedLetter[];
extern char g_UncompletedLetter[];
extern void *Draw_Text();
extern void *Number_DrawRight();

#ifdef NON_MATCHING
/* Two small numbers below each other, each with its mark in front */
void *ParkRecords_DrawTrickCounts(u_long *ot, void *p, s32 x, s32 y, s32 a, s32 b) {
    RECT font = g_ParkCountsFont;
    RECT digits = g_ParkCountsDigits;
    S80088E38_C rgb = g_ParkCountsColour;

    p = Draw_Text(ot, p, &font, SMALL_CLUT, x, y + 2, g_CompletedLetter, &rgb, 0);
    p = Number_DrawRight(ot, p, &digits, SMALL_CLUT, x + 8, y + 2, a, 4, NULL);
    p = Draw_Text(ot, p, &font, SMALL_CLUT, x, y + 0xC, g_UncompletedLetter, &rgb, 0);
    return Number_DrawRight(ot, p, &digits, SMALL_CLUT, x + 8, y + 0xC, b, 4, NULL);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, ParkRecords_DrawTrickCounts);
#endif
#undef SMALL_CLUT

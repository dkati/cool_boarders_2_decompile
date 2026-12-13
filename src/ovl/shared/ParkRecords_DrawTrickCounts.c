/* for: mode_sel tm */
typedef struct { u8 c[4]; } S80088E38_C;
#ifdef OVL_MODE_SEL
#define SMALL_CLUT 0x74FB
#else
#define SMALL_CLUT 0x7330
#endif
extern RECT sd_tm_80093754;
extern RECT sd_tm_8009375C;
extern S80088E38_C sd_tm_80093764;
extern char sd_tm_80093768[];
extern char sd_tm_8009376C[];
extern void *Draw_Text();
extern void *Number_DrawRight();

#ifdef NON_MATCHING
/* Two small numbers below each other, each with its mark in front */
void *ParkRecords_DrawTrickCounts(u_long *ot, void *p, s32 x, s32 y, s32 a, s32 b) {
    RECT font = sd_tm_80093754;
    RECT digits = sd_tm_8009375C;
    S80088E38_C rgb = sd_tm_80093764;

    p = Draw_Text(ot, p, &font, SMALL_CLUT, x, y + 2, sd_tm_80093768, &rgb, 0);
    p = Number_DrawRight(ot, p, &digits, SMALL_CLUT, x + 8, y + 2, a, 4, 0);
    p = Draw_Text(ot, p, &font, SMALL_CLUT, x, y + 0xC, sd_tm_8009376C, &rgb, 0);
    return Number_DrawRight(ot, p, &digits, SMALL_CLUT, x + 8, y + 0xC, b, 4, 0);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, ParkRecords_DrawTrickCounts);
#endif
#undef SMALL_CLUT

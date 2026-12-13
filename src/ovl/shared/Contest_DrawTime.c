extern u8 g_ContestSecMark[10]; /* icon: u, v, w, h, clut, tpage */
extern u8 g_ContestSecColour[4];
extern char g_ContestPoint[];  /* the separator text */
extern s16 g_ContestDigitWidth;
extern u8 g_ContestFont[];
extern u8 g_ContestDigits[];
extern u8 g_ContestPointColour[];
extern void *Draw_SpriteRgb();
extern void *Draw_Text();
extern void *Number_Draw();
extern void *Number_DrawRight();
typedef struct { u8 b[10]; } S80089310_R;
typedef struct { u8 b[4]; } S80089310_C;

#ifdef NON_MATCHING
/* Draw a time in tenths (t >= 0) right-aligned before x + 4 digits: an
   icon, the tenths digit, the separator, then the two-digit seconds */
void *Contest_DrawTime(u_long *ot, void *p, s32 x, s32 y, s32 t) {
    u8 rect[10];
    u8 rgb[4];
    s32 w;

    *(S80089310_R *)rect = *(S80089310_R *)g_ContestSecMark;
    *(S80089310_C *)rgb = *(S80089310_C *)g_ContestSecColour;
    if (t < 0) {
        return p;
    }
    w = g_ContestDigitWidth;
    x += w * 4;
    p = Draw_SpriteRgb(ot, p, x, y, rect, rgb, 0);
    p = Draw_TexturePage(ot, p, *(u16 *)(rect + 8));
    x -= g_ContestDigitWidth;
    p = Number_Draw(ot, p, g_ContestDigits, 0x733E, x, y, (t / 10) % 10, NULL);
    x -= g_ContestDigitWidth;
    p = Draw_Text(ot, p, g_ContestFont, 0x733E, x, y, g_ContestPoint, g_ContestPointColour, 0);
    x -= g_ContestDigitWidth * 2;
    return Number_DrawRight(ot, p, g_ContestDigits, 0x733E, x, y, t / 10 / 10, 2, NULL);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Contest_DrawTime);
#endif

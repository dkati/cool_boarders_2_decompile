/* for: hp main_sel mode_sel */
typedef struct {
    u8 c[4];
} S80088E54_C;
#ifdef OVL_HP
#define LINE_FONT g_TrickNameFont
#define LINE_RGB g_TrickNameColour
#else
#define LINE_FONT g_MenuTrickNameFont
#define LINE_RGB g_MenuTrickNameColour
#endif
#ifdef OVL_MAIN_SEL
#define LINE_CLUT 0x73FA
#else
#define LINE_CLUT 0x733E
#endif
extern RECT LINE_FONT;
extern S80088E54_C LINE_RGB;
extern void *Draw_Text();

#ifdef NON_MATCHING
/* Draw a name line of 34 characters in the small font; returns the next
   free primitive */
void *HalfPipeRecords_DrawTrickName(u_long *ot, void *p, s32 x, s32 y, u8 *text) {
    RECT font = LINE_FONT;
    S80088E54_C rgb = LINE_RGB;
    char s[0x23];
    s32 i;

    for (i = 0; i < 0x22; i++) {
        s[i] = text[i];
    }
    s[i] = 0;
    return Draw_Text(ot, p, &font, LINE_CLUT, x, y + 2, s, &rgb, 0);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, HalfPipeRecords_DrawTrickName);
#endif
#undef LINE_FONT
#undef LINE_RGB
#undef LINE_CLUT

/* for: bp comb free hp main_sel mode_sel omt tm vs */
typedef struct {
    u8 uv[2][4];
} ArrowPictures;
extern ArrowPictures g_ArrowPictures;
extern void *Draw_Sprite16();
extern void *Draw_TexturePage();

#ifdef OVL_MAIN_SEL
#define ARROWS_PAGE 0x1D
#elif defined(OVL_MODE_SEL)
#define ARROWS_PAGE 8
#else
#define ARROWS_PAGE 0x17
#endif

/* Two 16x16 sprites side by side, w apart, centred on x */
void *Records_DrawArrows(u32 *ot, void *p, s32 x, s32 y, s32 w) {
    ArrowPictures t = g_ArrowPictures;
    s32 i;

    x = x - w / 2 - 8;
    for (i = 0; i < 2; i++) {
        p = Draw_Sprite16(ot, p, x, y, t.uv[i], 0x80);
        x += w;
    }
    return Draw_TexturePage(ot, p, ARROWS_PAGE);
}
#undef ARROWS_PAGE

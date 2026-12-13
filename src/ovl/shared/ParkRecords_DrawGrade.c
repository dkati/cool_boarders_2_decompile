typedef struct { u8 b[0x6E]; } GradePictureBytes;
extern GradePictureBytes g_ParkGradePictures; /* 11 sprite rects: u, v, w, h, clut, tpage */
extern u16 g_FrameCount;
extern void *Draw_SpriteRgb();
extern void *Draw_TexturePage();

#ifdef NON_MATCHING
/* Draw menu label `item` as 16 vertical strips; when `blink` is set the
   strips pulse in a wave (item 0 keeps its blue) */
void *ParkRecords_DrawGrade(u_long *ot, void *p, s32 x, s32 y, s32 item, s32 blink) {
    GradePictureBytes tab = g_ParkGradePictures;
    u8 *src = tab.b + item * 10;
    SpriteBytes r = *(SpriteBytes *)src;
    s16 w = *(s16 *)(src + 2);
    s32 phase = g_FrameCount & 0x1F;
    u8 rgb[4];
    s32 k, c;

    *(s16 *)(r.b + 2) = w / 16;
    for (k = 0; k < 16; k++) {
        r.b[0] = src[0] + w * k / 16;
        if (blink != 0) {
            c = -0x70 - phase * 3;
            rgb[0] = c;
            rgb[1] = c;
            rgb[2] = item == 0 ? 0x90 : c;
            phase = (phase + 0x1F) % 32;
        } else {
            rgb[0] = 0x7F;
            rgb[1] = 0x7F;
            rgb[2] = 0x7F;
        }
        p = Draw_SpriteRgb(ot, p, x, y, r.b, rgb, 0);
        x += w / 16;
    }
    return Draw_TexturePage(ot, p, *(u16 *)(src + 8));
}
#else
INCLUDE_ASM(OVL_ASM_DIR, ParkRecords_DrawGrade);
#endif

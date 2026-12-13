extern u8 sd_comb_80099A0C[10]; /* icon: u, v, w, h, clut, tpage */
extern u8 sd_comb_80099A18[4];  /* icon colour */
extern char sd_comb_80099A1C[];  /* the separator text */
extern s16 sd_comb_8009FF48;     /* digit width */
extern u8 sd_comb_8009FF44[];    /* font for the separator */
extern u8 sd_comb_8009FF4C[];    /* digit strip */
extern u8 sd_comb_8009FF54[];    /* separator colour */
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

    *(S80089310_R *)rect = *(S80089310_R *)sd_comb_80099A0C;
    *(S80089310_C *)rgb = *(S80089310_C *)sd_comb_80099A18;
    if (t < 0) {
        return p;
    }
    w = sd_comb_8009FF48;
    x += w * 4;
    p = Draw_SpriteRgb(ot, p, x, y, rect, rgb, 0);
    p = Draw_TexturePage(ot, p, *(u16 *)(rect + 8));
    x -= sd_comb_8009FF48;
    p = Number_Draw(ot, p, sd_comb_8009FF4C, 0x733E, x, y, (t / 10) % 10, 0);
    x -= sd_comb_8009FF48;
    p = Draw_Text(ot, p, sd_comb_8009FF44, 0x733E, x, y, sd_comb_80099A1C, sd_comb_8009FF54, 0);
    x -= sd_comb_8009FF48 * 2;
    return Number_DrawRight(ot, p, sd_comb_8009FF4C, 0x733E, x, y, t / 10 / 10, 2, 0);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Contest_DrawTime);
#endif

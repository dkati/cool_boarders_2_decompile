/* for: sbc2 */
extern TexCell g_EndMenuTitle2;
extern void *Draw_TexturePage();
extern void *Sprite_DrawTurned();

#ifdef NON_MATCHING
/* SBC2: only the title, shrinking into place over the first 15 frames */
u32 *EndMenu_Draw(u_long *ot, u32 *p, s32 *step, s32 hold) {
    TexCell title = g_EndMenuTitle2;
    s32 t = *step;
    s32 k;

    if (t < 0) {
        return p;
    }
    if (t < 15) {
        k = 13 - t;
        p = Sprite_DrawTurned(ot, p, &title, 0, -k * k - 0x1C, 0, (15 - t) * 32 + 0x100, NULL);
    } else {
        p = Sprite_DrawTurned(ot, p, &title, 0, -0x20, 0, 0x100, NULL);
    }
    p = Draw_TexturePage(ot, p, title.tpage);
    if (hold == 0) {
        (*step)++;
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, EndMenu_Draw);
#endif

extern void Hud_DrawFakiePicture();

#ifdef NON_MATCHING
/* The word that he rides the other way round, at the edge: move v by 4 (down if dir is set), keep it within 80..160, draw at x+v, y-52 */
s32 Hud_DrawFakieSign(DrawTable *w, s32 dir, s32 v, s32 x, s32 y) {
    if (dir != 0) {
        v -= 4;
    } else {
        v += 4;
    }
    if (v < 80) {
        v = 80;
    }
    if (v > 160) {
        v = 160;
    }
    Hud_DrawFakiePicture(w, v + x, y - 0x34);
    return v;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Hud_DrawFakieSign);
#endif

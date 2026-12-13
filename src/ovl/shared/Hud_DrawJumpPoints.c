/* for: comb free hp omt sbc1 tm vs */
extern s32 g_ShowTrickDebug;
extern u32 *JumpPoints_Draw();
#ifdef OVL_VS
extern u32 *JumpPoints_DrawSmall();
#endif
extern void Hud_DrawTrickDebug();

#ifdef NON_MATCHING
/* The points of the last jump; with two views (split = how they lie) only the number */
void Hud_DrawJumpPoints(DrawTable *w, ShTrick *s, s32 *a2, s32 dir, s32 a4
#ifdef OVL_VS
                     , s32 split
#endif
) {
    s32 v = s->total;

    if (dir < 0) {
        v = -v;
    } else if (dir == 0) {
        v = 0;
    }
    if (*a2 >= 0) {
#ifdef OVL_VS
        g_NextPrim = JumpPoints_DrawSmall(w->org + 3, g_NextPrim, split != 1, v, a2, a4);
#else
        g_NextPrim = JumpPoints_Draw(w->org + 3, g_NextPrim, v, a2, a4);
#endif
    }
    if (g_ShowTrickDebug != 0) {
        Hud_DrawTrickDebug(w, s);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Hud_DrawJumpPoints);
#endif

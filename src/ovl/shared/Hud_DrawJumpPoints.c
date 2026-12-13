/* for: comb free hp omt sbc1 tm vs */
extern s32 g_ShowTrickDebug;
extern u32 *JumpPoints_Draw();
#ifdef OVL_VS
extern u32 *func_80086A58();
#endif
extern void Hud_DrawTrickDebug();

#ifdef NON_MATCHING
void Hud_DrawJumpPoints(ShWidget *w, ShTrick *s, s32 *a2, s32 dir, s32 a4
#ifdef OVL_VS
                     , s32 who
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
        g_NextPrim = func_80086A58(w->unk4 + 0xC, g_NextPrim, who != 1, v, a2, a4);
#else
        g_NextPrim = JumpPoints_Draw(w->unk4 + 0xC, g_NextPrim, v, a2, a4);
#endif
    }
    if (g_ShowTrickDebug != 0) {
        Hud_DrawTrickDebug(w, s);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Hud_DrawJumpPoints);
#endif

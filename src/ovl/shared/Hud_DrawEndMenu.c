/* for: comb free hp sbc2 tm vs */
extern u32 *EndMenu_Draw();
#ifdef OVL_TM
#define OT_LAYER(w) ((w)->org + 3)
#else
#define OT_LAYER(w) ((w)->org)
#endif

#ifdef OVL_TM
void Hud_DrawEndMenu(DrawTable *w, s32 sel, s32 *frame) {
    g_NextPrim = EndMenu_Draw(OT_LAYER(w), g_NextPrim, sel, frame);
#else
void Hud_DrawEndMenu(DrawTable *w, s32 *frame, s32 hold) {
    g_NextPrim = EndMenu_Draw(OT_LAYER(w), g_NextPrim, frame, hold);
#endif
}
#undef OT_LAYER

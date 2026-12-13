/* for: comb free hp sbc2 tm vs */
extern u32 *EndMenu_Draw();
#ifdef OVL_TM
#define OT_LAYER(w) ((w)->unk4 + 0xC)
#else
#define OT_LAYER(w) ((w)->unk4)
#endif

#ifdef OVL_TM
void Hud_DrawEndMenu(ShWidget *w, s32 sel, s32 *frame) {
    g_NextPrim = EndMenu_Draw(OT_LAYER(w), g_NextPrim, sel, frame);
#else
void Hud_DrawEndMenu(ShWidget *w, s32 *frame, s32 hold) {
    g_NextPrim = EndMenu_Draw(OT_LAYER(w), g_NextPrim, frame, hold);
#endif
}
#undef OT_LAYER

/* for: comb free hp sbc2 tm vs */
extern u32 *EndMenu_Draw();
#ifdef OVL_TM
#define OT_LAYER(w) ((w)->unk4 + 0xC)
#else
#define OT_LAYER(w) ((w)->unk4)
#endif

void Hud_DrawEndMenu(ShWidget *w, s32 a1, s32 a2) {
    g_NextPrim = EndMenu_Draw(OT_LAYER(w), g_NextPrim, a1, a2);
}
#undef OT_LAYER

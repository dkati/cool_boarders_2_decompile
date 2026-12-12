/* for: comb free hp sbc2 tm vs */
extern u32 *s_comb_8008EBB0();
#ifdef OVL_TM
#define OT_LAYER(w) ((w)->unk4 + 0xC)
#else
#define OT_LAYER(w) ((w)->unk4)
#endif

void s_comb_8006BC04(ShWidget *w, s32 a1, s32 a2) {
    D_80058ACC = s_comb_8008EBB0(OT_LAYER(w), D_80058ACC, a1, a2);
}
#undef OT_LAYER

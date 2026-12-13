/* for: bp comb free hp omt sbc1 sbc2 tm vs */
extern void Hud_DrawPlaceDigit();
extern void Hud_DrawPlaceLabel();

void Hud_DrawPlace(DrawTable *w, s32 a1, s32 a2, s32 x, s32 y) {
    Hud_DrawPlaceDigit(w->org + 3, a1, a2, x - 0x84, y + 0x50);
#ifndef OVL_VS
    Hud_DrawPlaceLabel(w, x, y);
#endif
}

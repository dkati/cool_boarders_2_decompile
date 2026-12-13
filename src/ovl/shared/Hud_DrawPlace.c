extern void Hud_DrawPlaceDigit();
extern void Hud_DrawPlaceLabel();

void Hud_DrawPlace(ShWidget *w, s32 a1, s32 a2, s32 x, s32 y) {
    Hud_DrawPlaceDigit(w->unk4 + 0xC, a1, a2, x - 0x84, y + 0x50);
    Hud_DrawPlaceLabel(w, x, y);
}

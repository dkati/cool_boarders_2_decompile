extern s16 g_ParkPart;      /* part of the course the rider is in */
extern s16 g_ParkPartModel[];    /* which course model each part uses */
extern s32 g_ParkRightInRow;
extern s16 g_ParkScreenKind;
extern s32 g_ParkScreenPictures;
extern s32 sd_comb_800A5D64; /* course pieces to draw */
extern void Park_ShowTrick();
extern void Hud_DrawRightInRow();
extern void ParkScreens_Update();
extern void Park_MoveOn();
extern void Park_DrawPiece();
extern void GsSetLightMatrix();

#ifdef NON_MATCHING
/* TM: draw the course, 8 pieces per part, from two pieces behind piece idx
   on. Pieces before the part are those of the part before it. */
void s_comb_8005DF88(s32 r, s32 ot, s32 cam, s32 a3, s32 idx) {
    struct {
        s16 piece, model;
    } list[26];
    s32 i, k, part, piece, near, other;

    Park_ShowTrick(ot, *(s16 *)(r + RIDER_SWITCH) != 0);
    Hud_DrawRightInRow(ot, g_ParkRightInRow);
    /* the original leaves out the last two (the last is the picture not to
       repeat in kind 3, so it compared with whatever was in the register) */
    ParkScreens_Update(g_ParkScreenKind, g_ParkScreenPictures, 0, -1);
    Park_MoveOn(r);
    k = idx - 2;
    for (i = 0; i < sd_comb_800A5D64; i++, k++) {
        if (k < 0) {
            piece = k + 8;
            part = g_ParkPart != 0 ? g_ParkPart - 1 : 3;
        } else if (k < 8) {
            piece = k;
            part = g_ParkPart;
        } else {
            piece = k % 8;
            part = (g_ParkPart + 1) % 8;
        }
        list[i].piece = piece;
        list[i].model = g_ParkPartModel[(s16)part];
    }
    GsSetLightMatrix(&g_IdentityMatrix);
    for (i = 0; i < sd_comb_800A5D64; i++) {
        near = 0;
        if (i >= 1 && i < 5) {
            near = i == 2 ? -1 : -2;
        }
        other = list[i].model != g_ParkPartModel[g_ParkPart];
        if (i < 2) {
            other = -other;
        }
        Park_DrawPiece(ot, cam, list[i].piece, list[i].model, other, near);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8005DF88);
#endif

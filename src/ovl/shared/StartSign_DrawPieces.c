extern s16 g_StartSignPieceSpeeds[4][16][2];
typedef struct { u_long tag; u8 r0, g0, b0, code; s16 x0, y0; u8 u0, v0; u16 clut; } S8007B0FC_S; /* SPRT_8 */

#ifdef NON_MATCHING
/* The sign of StartSign_Draw broken into 16 x 4 pieces flying apart, t
   frames after it broke (0 picks new random speeds) */
u32 *StartSign_DrawPieces(u32 *ot, u32 *prim, s32 t) {
    S8007B0FC_S *p = (S8007B0FC_S *)prim;
    s32 i, j;

    if (t == 0) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 16; j++) {
                g_StartSignPieceSpeeds[i][j][0] = rand() % 48 - 24;
                g_StartSignPieceSpeeds[i][j][1] = rand() % 48 - 32;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 16; j++) {
            setlen(p, 3);
            p->code = 0x74;
            p->x0 = j * 8 - 0x3F + g_StartSignPieceSpeeds[i][j][0] * t;
            p->y0 = i * 8 - 0x2F + g_StartSignPieceSpeeds[i][j][1] * t + t * t / 2;
            p->u0 = j * 8 + 0x80;
            p->v0 = i * 8;
            p->clut = 0x733F;
            p->r0 = p->g0 = p->b0 = 0x80;
            addPrim(ot, p);
            p++;
        }
    }
    setlen(p, 1);
    ((DR_TPAGE *)p)->code[0] = GetGraphType() == 1 || GetGraphType() == 2 ? 0xE1000815 : 0xE1000215;
    addPrim(ot, p);
    return (u32 *)p + 2;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, StartSign_DrawPieces);
#endif

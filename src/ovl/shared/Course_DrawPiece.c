/* for: bp comb free hp omt sbc1 sbc2 tm vs */
extern s32 g_CoursePieces;
extern s32 g_PiecesDrawnCount;  /* pieces drawn this frame */
extern void *g_PiecesDrawn; /* their list */
extern s32 g_MainPiece;  /* the piece it starts from */
extern s32 g_CourseFog;
extern s32 g_DepthShift;
extern s32 g_ScratchUsed;
extern u8 g_NearScale[], g_FarScale[]; /* screen scales near / far */
extern void GsScaleScreen();
extern void GsGetLs();
extern void GsSetLsMatrix();
extern void func_80032908();
extern void NearModel_Draw();
#ifdef OVL_SBC2
typedef struct {
    s16 piece;
    u8 pad2;
    u8 slot;
    u8 pad4[0x1284];
} RacerShort; /* 0x1288 */
extern u8 g_Racers[];  /* 8 of these: the riders, in a short form */
extern u8 g_RacerDistance[];  /* how far away each slot's rider is, in pieces */
#endif
extern s32 Course_IsInFront();
extern void Scenery_Move(s32 a0, s32 a1, s32 kind, s32 id);
extern void PushMatrix(void);
extern void PopMatrix(void);
extern VECTOR *ApplyMatrixLV(MATRIX *m, VECTOR *v0, VECTOR *v1);

#ifdef NON_MATCHING
/* Draw one piece of the course, its ground and its objects (moved by -off
   while drawn),
   then walk on to its neighbours, `depth` steps from the start, up to
   maxd. Past `near` steps a piece is drawn only when it is in view;
   up to `hi` steps its objects get the lit/highlight attribute. */
void Course_DrawPiece(u8 *ot, u8 *cam, s32 *off, s32 piece, s32 from, s32 depth, s32 maxd, s32 near, s32 hi) {
    u8 *t = (u8 *)(g_CoursePieces + piece * 0x38);
    s32 *list = (s32 *)g_PiecesDrawn;
    s32 shift = 3;
    s32 course = g_Race->course;
    s32 i, vis, a, b, close;
    u8 *co;
    u8 *o;
    u32 *scr;
    MATRIX m;
    VECTOR d;

    for (i = 0; i < g_PiecesDrawnCount; i++) {
        if (list[i] == piece) {
            break;
        }
    }
    if (i == g_PiecesDrawnCount && depth < maxd) {
        co = *(u8 **)(*(u8 **)(t + 0x20) + 4);
        *(s32 *)(co + 0x18) -= off[0];
        *(s32 *)(co + 0x1C) -= off[1];
        *(s32 *)(co + 0x20) -= off[2];
        *(s32 *)co = 0;
        vis = 0;
#ifdef OVL_SBC2
        for (i = 0; i < 8; i++) {
            RacerShort *w = (RacerShort *)g_Racers + i;

            if (w->piece == piece) {
                g_RacerDistance[w->slot] = g_MainPiece >= 0 ? depth : depth + 1;
            }
        }
#endif
        if (near < depth) {
            d.vx = *(s32 *)(cam + 0x18) - *(s32 *)(cam + 0xC);
            d.vy = *(s32 *)(cam + 0x1C) - *(s32 *)(cam + 0x10);
            d.vz = *(s32 *)(cam + 0x20) - *(s32 *)(cam + 0x14);
            if (*(s32 *)(cam + 0x28) != 0) {
                PushMatrix();
                ApplyMatrixLV((MATRIX *)(cam + 0x58), &d, &d);
                PopMatrix();
            }
            vis = Course_IsInFront(0, co + 4, &d);
        }
        if (vis != 0 || near >= depth) {
            list[g_PiecesDrawnCount++] = piece;
            if (depth < 2) {
                GsScaleScreen(g_NearScale);
                shift = g_DepthShift + 3;
            } else {
                GsScaleScreen(g_FarScale);
            }
            GsGetLs(co, &m);
            GsSetLsMatrix(&m);
            a = (g_CourseFog != 0) * 8;
            b = a;
            if (hi >= depth) {
#ifdef OVL_VS
                a |= 0x200;
#else
                a |= piece == g_MainPiece ? 0x400 : 0x200;
#endif
                b |= 0x200;
            }
            close = depth < 2;
            scr = (u32 *)(g_ScratchUsed * 4 + 0x1F800000);
#define DRAW(OFS, ATTR, BIAS, NEARFN)                              \
    o = *(u8 **)(t + (OFS));                                       \
    if (o != NULL) {                                               \
        *(s32 *)o = (ATTR);                                        \
        *(s32 *)(ot + 4) += (BIAS);                                \
        if (NEARFN && close) {                                     \
            NearModel_Draw(o, ot, shift, scr);                    \
        } else {                                                   \
            func_80032908(o, ot, shift, scr);                      \
        }                                                          \
        *(s32 *)(ot + 4) -= (BIAS);                                \
    }
#ifdef OVL_VS
            DRAW(0x24, (g_CourseFog != 0) * 8, 0x20, 0)
            DRAW(0x28, b, 0xC0, 0)
#else
            DRAW(0x24, b, 0x20, 0)
            DRAW(0x28, b, 0xC0, 1)
#endif
            DRAW(0x2C, b, 0x20, 1)
            DRAW(0x30, a, 0x80, 1)
#ifdef OVL_VS
            DRAW(0x34, b, 0x20, 0)
#else
            DRAW(0x34, b, 0x20, 1)
#endif
            DRAW(0x20, a, 0x60, 1)
#undef DRAW
#ifndef OVL_VS
            Scenery_Move((s32)ot, shift, course, piece);
#endif
        }
        co = *(u8 **)(*(u8 **)(t + 0x20) + 4);
        *(s32 *)(co + 0x18) += off[0];
        *(s32 *)(co + 0x1C) += off[1];
        *(s32 *)(co + 0x20) += off[2];
    }
    if (depth < maxd - 1) {
        for (i = 0; i < 3; i++) {
            s16 nb = *(s16 *)(t + 0xC + i * 2);
            if (nb != from && nb != -1 && g_PiecesDrawnCount < 20) {
                Course_DrawPiece(ot, cam, off, nb, piece, depth + 1,
                                *(s16 *)(t + 0x10) == -1 ? maxd : maxd - 1, near, hi);
            }
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Course_DrawPiece);
#endif

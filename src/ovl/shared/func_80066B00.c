/* for: main_sel */
typedef struct { s16 v[7]; } S80066B00_T;
extern S80066B00_T D_8007A164;
extern s16 D_8007C16C;         /* step of the growing */
extern s16 D_8007C170;         /* its frame counter */
extern POLY_FT4 *sd_main_sel_8007C184;

#ifdef NON_MATCHING
/* The course's picture at (x, y). In state 2 it grows and shrinks back every
   31 frames; bright in states 2 and 10, darkest in 11. */
void *func_80066B00(ShGsOT *ot, void *p, s32 x, s32 y, s16 sel) {
    S80066B00_T grow = D_8007A164;
    POLY_FT4 *q = p;
    s32 g;

    if (sel == 2) {
        if (++D_8007C16C > 6) {
            D_8007C16C = 6;
        }
        if (++D_8007C170 > 30) {
            D_8007C170 = 0;
            D_8007C16C = 0;
        }
    } else {
        D_8007C16C = 0;
        D_8007C170 = 0;
    }
    sd_main_sel_8007C184 = q;
    setlen(q, 9);
    setcode(q, 0x2C);
    q->tpage = GetTPage(1, 0, 0x1C0, 0x100);
    q->clut = GetClut(0x300, 0x1C4);
    g = grow.v[D_8007C16C];
    MENU_PIC(q, 0, 0xC0, 0x5F, 0xFF, x - 0xA0 - g, y - 0x78 - g, x - 0x40 + g, y - 0x38 + g);
    if (sel == 2 || sel == 10) {
        q->r0 = q->g0 = q->b0 = 0x7F;
        addPrim(&ot[GsGetActiveBuff()].org[0x1FF9], q);
    } else {
        q->r0 = q->g0 = q->b0 = sel == 11 ? 0x32 : 0x4C;
        addPrim(&ot[GsGetActiveBuff()].org[0x1FFB], q);
    }
    return q + 1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80066B00);
#endif

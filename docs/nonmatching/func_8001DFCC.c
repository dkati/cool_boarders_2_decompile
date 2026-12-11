/* func_8001DFCC - framed panel (bevel lines + gradient fill + blend tpage).
 * NEAR MATCH: same size (274 instructions), same instruction order; only register
 * numbers differ. The original keeps w/h/e in s3/s1/s2 and the rest shifts from
 * there; here h lands in t9. Found while matching:
 *  - the gradient is diagonal: r0/r3 get rgb*alpha>>7, r1/r2 get rgb*alpha>>8, after
 *    a whole-word copy of rgb into r0 and r3, then setPolyG4;
 *  - the fill coordinates use updated w (+4) and h (+e*2+1);
 *  - the blend mode is a temporary, OR-ed after the GetGraphType test;
 *  - `p` stays live across GetGraphType and is the return value.
 * Tried: moving the w/h updates earlier. Needs LINE_F2/LINE_F4/POLY_G4 (psyq.h). */
/* Draw a framed panel of w x h at (x, y) with a border of e: bevel lines (shade
   from `alpha`), a vertical gradient fill from `rgb`, and a texture page that
   sets the blend mode (flags & 3; flags & 0x80 = semi-transparent fill) */
void *func_8001DFCC(u_long *ot, void *p, s32 x, s32 y, s32 w, s32 h, s32 e, u8 *rgb, u32 alpha, s32 flags) {
    LINE_F4 *l1;
    LINE_F4 *l2;
    LINE_F2 *l3;
    LINE_F2 *l4;
    POLY_G4 *g4;
    DR_TPAGE *tp;
    u32 mode;

    l1 = p;
    p = l1 + 1;
    l2 = p;
    p = l2 + 1;
    l3 = p;
    p = l3 + 1;
    l4 = p;
    p = l4 + 1;
    setLineF4(l1);
    setLineF4(l2);
    setLineF2(l3);
    setLineF2(l4);
    l1->x0 = l1->x1 = l3->x0 = x - 4;
    l1->x2 = l2->x0 = l3->x1 = l1->x1 + 2;
    l1->y2 = l1->y3 = l4->y0 = y - e;
    l1->y1 = l2->y3 = l4->y1 = y - e + 2;
    l2->x2 = l2->x3 = l4->x1 = x + w + 4;
    l1->x3 = l2->x1 = l4->x0 = x + w + 2;
    l2->y0 = l2->y1 = l3->y1 = y + h + e;
    l1->y0 = l2->y2 = l3->y0 = l2->y1 - 2;
    l1->r0 = l1->g0 = l1->b0 = alpha * 0xFF >> 7;
    l2->r0 = l2->g0 = l2->b0 = alpha * 5 >> 2;
    l3->r0 = l3->g0 = l3->b0 = alpha * 13 >> 3;
    l4->r0 = l4->g0 = l4->b0 = alpha * 13 >> 3;
    addPrim(ot, l3);
    addPrim(ot, l4);
    addPrim(ot, l1);
    addPrim(ot, l2);

    g4 = p;
    p = g4 + 1;
    w += 4;
    h += e * 2 + 1;
    y -= e;
    g4->x0 = x - 3;
    g4->y0 = y + 1;
    g4->x1 = x + w;
    g4->y1 = y + 1;
    g4->x2 = x - 3;
    g4->y2 = y + h;
    g4->x3 = x + w;
    g4->y3 = y + h;
    *(u32 *)&g4->r0 = *(u32 *)&g4->r3 = *(u32 *)rgb;
    g4->r0 = g4->r3 = rgb[0] * alpha >> 7;
    g4->g0 = g4->g3 = rgb[1] * alpha >> 7;
    g4->b0 = g4->b3 = rgb[2] * alpha >> 7;
    g4->r1 = g4->r2 = rgb[0] * alpha >> 8;
    g4->g1 = g4->g2 = rgb[1] * alpha >> 8;
    g4->b1 = g4->b2 = rgb[2] * alpha >> 8;
    setPolyG4(g4);
    if (flags & 0x80) {
        setSemiTrans(g4, 1);
    }
    addPrim(ot, g4);

    tp = p;
    p = tp + 1;
    setlen(tp, 1);
    mode = (GetGraphType() == 1 || GetGraphType() == 2) ? 0xE1000800 : 0xE1000200;
    tp->code[0] = ((flags & 3) << 5) | mode;
    addPrim(ot, tp);
    return p;
}

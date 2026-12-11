/* Near-match draft (step 64). Needs POLY_FT4/setPolyFT4 (include/psyq.h) and maspsx
   --expand-div (now on). The loop body matches instruction for instruction. Only the
   prologue differs: the original copies x (a3) into s1 for the `poly->x2 = x` store
   and saves an unused s2 (frame 0x10 vs 8). Also tried: K&R definitions, s16/s32/u16
   for x/y/step, and casts on the store. */
/* Texture cell for func_80013654 */
typedef struct {
    u8 u, v;
    u16 w;
    s16 h;
    u16 clut;
    u16 tpage;
} TexCell;

/* Draw a texture cell as 3 stacked quads, each shifted right by `step`
   (a slanted, italic-like strip), top at y */
POLY_FT4 *func_80013654(u_long *ot, POLY_FT4 *p, s32 step, u16 x, s32 y, TexCell *t) {
    POLY_FT4 *poly;
    s32 i;
    u8 v;

    for (i = 0; i < 3; i++) {
        poly = p++;
        setPolyFT4(poly);
        poly->x2 = x;
        poly->x0 = x + (i + 1) * step;
        poly->x2 += i * step;
        poly->x3 = poly->x2 + t->w;
        poly->x1 = poly->x0 + t->w;
        poly->y0 = poly->y1 = (i < 2) ? y + t->h / (i + 2) : y;
        poly->y2 = poly->y3 = y + t->h / (i + 1);
        poly->u0 = poly->u2 = t->u;
        poly->u1 = poly->u3 = t->u + t->w;
        v = t->v;
        poly->v1 = (i < 2) ? v + t->h / (i + 2) : v;
        poly->v0 = poly->v1 = poly->v1;
        poly->v2 = poly->v3 = t->v + t->h / (i + 1);
        poly->clut = t->clut;
        poly->r0 = poly->g0 = poly->b0 = 0x80;
        poly->tpage = t->tpage;
        addPrim(ot, poly);
    }
    return p;
}

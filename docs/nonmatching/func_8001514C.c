/* func_8001514C - animated text (glyphs zoom in one by one). NEAR MATCH
 * (233 vs 239 instructions). Found so far:
 *  - the glyph byte is unsigned (srl for >> 4);
 *  - the outer loop must be a goto loop: with a `for`, GCC hoists the addPrim
 *    masks out of both loops, while the original only hoists them out of the inner loop.
 * Left: register allocation. The original spills `step` to a local stack slot (sp+0x28)
 * and keeps `count` in fp, with frame 0x68; the draft has frame 0x58. The original
 * also walks the quad with a second pointer (a3 = p - 0x28, then += 0x28 at the top)
 * and uses `p` for the OT link. Needs SpriteRect, func_80012950 and func_80012B6C
 * from src/game.c. */
/* Font cell (func_8001514C): first glyph, glyph size, palette and page */
typedef struct {
    u8 u, v;
    s16 w;
    s16 h;
    u16 clut;
    u16 tpage;
} FontCell;

/* Animated text: `text` is `count` (glyph, x offset) byte pairs. Glyph i appears
   at time i * `step`; for `len` ticks it zooms in as 6 translucent quads, then it
   is drawn as a normal sprite */
void *func_8001514C(u_long *ot, void *p, FontCell *font, s32 step, s32 len, s32 x, s32 y, u8 *text, s32 count, s32 time) {
    FontCell cell;
    s32 i;
    s32 t;
    s32 d;
    s32 n;
    s32 j;
    u32 c;
    s32 off;
    s32 xx;
    s32 dw;
    s32 dh;
    s16 x0;
    s16 y0;
    u8 shade;
    POLY_FT4 *poly;

    t = 0;
    cell = *font;
    n = 6;
    i = 0;
    if (count <= 0) {
        return p;
    }
loop:
    d = time - t;
    if (d < 0) {
        return p;
    }
    {
        c = *text++;
        off = *text++;
        cell.u = font->u + (c & 0xF) * font->w;
        cell.v = font->v + (c >> 4) * font->h;
        d = len - d;
        xx = x + off;
        if (d < 0) {
            p = func_80012B6C(ot, (DR_TPAGE *)func_80012950(ot, p, xx, y, (SpriteRect *)&cell, 0x80), font->tpage);
        } else {
            for (j = 0; j < n; j++) {
                poly = p;
                setPolyFT4(poly);
                dw = font->w * j * d / len;
                poly->x0 = poly->x2 = x0 = xx - (dw + 1) / 2;
                poly->x1 = poly->x3 = x0 + font->w + dw;
                poly->u0 = poly->u2 = cell.u;
                poly->u1 = poly->u3 = cell.u + font->w - 1;
                dh = font->h * j * d / len;
                poly->y0 = poly->y1 = y0 = y - (dh + 1) / 2;
                poly->y2 = poly->y3 = y0 + font->h + dh;
                poly->v0 = poly->v1 = cell.v;
                poly->v2 = poly->v3 = cell.v + font->h - 1;
                shade = 0x80 / n + (n >> 1);
                poly->tpage = font->tpage;
                poly->r0 = poly->g0 = poly->b0 = shade;
                poly->clut = font->clut;
                setSemiTrans(poly, 1);
                addPrim(ot + 1, poly);
                p = poly + 1;
            }
        }
    }
    i++;
    t += step;
    if (i < count) {
        goto loop;
    }
    return p;
}

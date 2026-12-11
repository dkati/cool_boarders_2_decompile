/* func_8001DE20 - tiled background. NEAR MATCH (same size, 107 instructions; 44 diff words).
 * The original keeps ox in s6 and oy in fp for the whole function, hoists x - 32
 * into s7, and recomputes &tiles (addiu sp, 0x18) at every call. GCC here instead
 * hoists &tiles into s6 and reloads ox from the stack. Tried: index form, giv
 * counters cx/cy (worse), explicit x0 local (worse), casting the tile address. */
/* Draw the tiled background: a 4x5 grid of 64x48 tiles from x - 32, then a
   texture page, then a 2x5 grid at x = 224 from row y2, then another page */
void func_8001DE20(u_long *ot, SPRT *p, s32 x, s32 y2, s32 ox, s32 oy) {
    SpriteTile2 tiles;
    s32 row, col;
    s32 cx, cy;

    tiles = D_8001125C;
    for (row = 0; row < 5; row++) {
        for (col = 0; col < 4; col++) {
            p = func_80012950(ot, p, (x - 32) + col * 64 + ox, row * 48 + oy, &tiles.t[0].r, 0x80);
        }
    }
    p = (SPRT *)func_80012B6C(ot, (DR_TPAGE *)p, 0x16);
    for (row = 0; row < 5; row++) {
        for (col = 0; col < 2; col++) {
            p = func_80012950(ot, p, col * 64 + ox + 0xE0, (y2 + row * 48) + oy, &tiles.t[1].r, 0x80);
        }
    }
    func_80012B6C(ot, (DR_TPAGE *)p, 0x16);
}

#ifdef NON_MATCHING
/* A new text/sprite colour entry: a 4-bit texture at VRAM (vx, vy), clut
   (cx, cy), cell w x h, step (dx, dy). Returns its index or -1. */
s32 Font_Add(s16 vx, s16 vy, s16 cx, s16 cy, u16 w, u16 h, u16 dx, u16 dy, s32 abr) {
    ShFont *c = &g_Fonts[g_FontCount];
    SPRT *s = (SPRT *)c;
    s32 tx;
    s32 n;

    if (g_FontCount < 8) {
        SetSprt(s);
        s->r0 = 0x80;
        s->g0 = 0x80;
        s->b0 = 0x80;
        tx = vx & 0xFFC0;
        s->clut = GetClut(cx, cy);
        s->u0 = (vx - tx) * 4;
        s->v0 = vy;
        s->w = w;
        s->h = h;
        SetDrawMode((DR_MODE *)&c->prim, 0, 0, GetTPage(0, abr, tx, vy & 0xFF00), 0);
        c->unk2C = cx;
        c->unk30 = cy;
        c->unk24 = vx;
        c->unk28 = vy;
        n = g_FontCount;
        c->unk20 = dx;
        g_FontCount = n + 1;
        c->unk22 = dy;
    } else {
        n = -1;
    }
    return n;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Font_Add);
#endif

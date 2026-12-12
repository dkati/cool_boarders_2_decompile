/* Parts of the panels of BP and HP: add a packet to the ordering table, return
   the next free one */
static u32 *_panel_sprite(u32 *ot, u32 *p, s32 x, s32 y, s32 u, s32 v, s32 w, s32 h, s32 cx, s32 cy, s32 trans) {
    SPRT *s = (SPRT *)p;

    setSprt(s);
    setRGB0(s, 0x80, 0x80, 0x80);
    setSemiTrans(s, trans);
    s->clut = GetClut(cx, cy);
    s->x0 = x;
    s->y0 = y;
    s->u0 = u;
    s->v0 = v;
    s->w = w;
    s->h = h;
    addPrim(ot, s);
    return (u32 *)(s + 1);
}

static u32 *_panel_page(u32 *ot, u32 *p, s32 tpage) {
    setlen(p, 1);
    p[1] = 0xE1000400 | (tpage & 0x9FF);
    addPrim(ot, p);
    return p + 2;
}

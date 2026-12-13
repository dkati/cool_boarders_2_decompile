typedef struct {
    u32 tag;
    u8 r, g, b, code;
    s16 x, y;
    u8 u, v;
    u16 clut;
    s16 w, h;
} PanelTitleSprite; /* SPRT */

/* A 192x24 sprite at (-96,-104) */
void *BoardPanel_DrawTitle(u32 *ot, PanelTitleSprite *q) {
    PanelTitleSprite *p = q++;

    setlen(p, 4);
    p->code = 0x64;
    p->r = 0x80;
    p->g = 0x80;
    p->b = 0x80;
    p->clut = GetClut(0x3A0, 0x1D2);
    p->v = 0x48;
    p->x = -0x60;
    p->y = -0x68;
    p->w = 0xC0;
    p->u = 0;
    p->h = 0x18;
    addPrim(ot, p);
    return q;
}

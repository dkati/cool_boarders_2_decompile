/* Set up sprite i: a 4-bit texture at VRAM (vx, vy), clut (cx, cy),
   size w x h, drawn at (x, y) */
void Hud_SetDigits(s32 i, s32 vx, s32 vy, s32 cx, s32 cy, s32 w, s32 h, s32 x, s32 y, s32 abr) {
    SPRT *s = (SPRT *)g_DigitSprites + i;
    DR_MODE *d = (DR_MODE *)g_DigitModes + i;
    DVECTOR *pos = (DVECTOR *)g_DigitSizes + i;
    s32 tx;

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
    SetDrawMode(d, 0, 0, GetTPage(0, abr, tx, vy & 0xFF00), 0);
    pos->vx = x;
    pos->vy = y;
}

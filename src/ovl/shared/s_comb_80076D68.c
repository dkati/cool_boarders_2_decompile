#ifdef NON_MATCHING
/* A new text/sprite colour entry: a 4-bit texture at VRAM (vx, vy), clut
   (cx, cy), cell w x h, step (dx, dy). Returns its index or -1. */
s32 s_comb_80076D68(s16 vx, s16 vy, s16 cx, s16 cy, u16 w, u16 h, u16 dx, u16 dy, s32 abr) {
    ShColor *c = &sd_comb_800A5B38[sd_comb_800A5B30];
    SPRT *s = (SPRT *)c;
    s32 tx;
    s32 n;

    if (sd_comb_800A5B30 < 8) {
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
        n = sd_comb_800A5B30;
        c->unk20 = dx;
        sd_comb_800A5B30 = n + 1;
        c->unk22 = dy;
    } else {
        n = -1;
    }
    return n;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80076D68);
#endif

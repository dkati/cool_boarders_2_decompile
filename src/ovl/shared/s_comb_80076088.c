extern SPRT *sd_comb_800A4D08;    /* the picture set: sprites */
extern DR_MODE *sd_comb_800A4D0C; /* and their draw modes */

#ifdef NON_MATCHING
/* Set up picture i of the set: a 4-bit texture at VRAM (vx, vy), clut
   (cx, cy), size w x h, drawn at (x, y) */
void s_comb_80076088(s32 i, s32 vx, s32 vy, s32 cx, s32 cy, s32 w, s32 h, s32 x, s32 y, s32 abr) {
    SPRT *s = &sd_comb_800A4D08[i];
    DR_MODE *d = &sd_comb_800A4D0C[i];
    s32 tx = vx & 0xFFC0;

    SetSprt(s);
    s->r0 = 0x80;
    s->g0 = 0x80;
    s->b0 = 0x80;
    s->clut = GetClut(cx, cy);
    s->u0 = (vx - tx) * 4;
    s->v0 = vy;
    s->w = w;
    s->h = h;
    SetDrawMode(d, 0, 0, GetTPage(0, abr, tx, vy & 0xFF00), 0);
    s->x0 = x;
    s->y0 = y;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80076088);
#endif

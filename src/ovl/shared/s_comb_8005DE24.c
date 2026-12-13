/* Add a centred rectangle of size r in colour (cr, cg, cb) to the last OT entry */
void s_comb_8005DE24(ShWidget *w, s32 a1, RECT *r, u8 cr, u8 cg, u8 cb) {
    ShTile *t = (ShTile *)g_NextPrim;

    setlen(t, 3);
    t->code = 0x60;
    t->r = cr;
    t->g = cg;
    t->b = cb;
    t->x = -r->w / 2;
    t->y = -r->h / 2;
    t->w = r->w;
    t->h = r->h;
    addPrim(w->unk4 + 0x1FFC, t);
    g_NextPrim = (u32 *)(t + 1);
}

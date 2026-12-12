extern void SetTransMatrix();
extern s32 GetGraphType();

#ifdef NON_MATCHING
/* Falling snow: move the flakes (s_comb_80079BB8) by what the camera moved
   (x, y, z) and draw each as a line from where it was on the screen to
   where it is. Their 16-bit places wrap round, so they never run out.
   still != 0: only draw; nothing moves. */
void s_comb_80079C84(ShGsOT *ot, s32 x, s32 y, s32 z, s32 a4, void *work, s32 still) {
    S80079BB8 *f = (S80079BB8 *)sd_comb_800A5D08;
    u8 *p = (u8 *)D_80058ACC;
    MATRIX m;
    SVECTOR v;
    LINE_G2 *l;
    DR_TPAGE *d;
    u32 *e;
    s32 i, otz, dx, dy;
    s16 xy[2];
    long depth, flag;

    PushMatrix();
    m = D_80058EE0;
    m.t[0] = m.t[1] = m.t[2] = 0;
    SetTransMatrix(&m);
    for (i = 0; i < sd_comb_800A5AF0; i++, f++) {
        f->x -= x * 8;
        f->y -= y * 8;
        if (still == 0) {
            f->y += 200;
        }
        f->z -= z * 8;
        v.vx = f->x >> 4;
        v.vy = f->y >> 4;
        v.vz = f->z >> 4;
        otz = RotTransPers(&v, (long *)xy, &depth, &flag);
        if (flag >= 0) {
            dx = (s16)f->unk8 - xy[0];
            dy = (f->unk8 >> 16) - xy[1];
            if (f->unk8 != 0x7FFF7FFF && dx > -0x80 && dx < 0x80 && dy > -0x80 && dy < 0x80) {
                l = (LINE_G2 *)p;
                d = (DR_TPAGE *)(l + 1);
                p = (u8 *)(d + 1);
                setlen(l, 4);
                setcode(l, 0x52);
                l->r0 = l->g0 = l->b0 = 0;
                *(s32 *)&l->x0 = f->unk8;
                l->r1 = l->g1 = l->b1 = ~(otz >> 2);
                *(s32 *)&l->x1 = *(s32 *)xy;
                setlen(d, 1);
                d->code[0] = GetGraphType() == 1 || GetGraphType() == 2 ? 0xE1000820 : 0xE1000220;
                e = ot->org + (otz >> (12 - ot->length));
                addPrim(e, l);
                addPrim(e, d);
            }
            if (still == 0) {
                f->unk8 = *(s32 *)xy;
            }
        } else {
            f->unk8 = 0x7FFF7FFF;
        }
        if (still != 0) {
            f->x += x * 8;
            f->y += y * 8;
            f->z += z * 8;
        }
    }
    D_80058ACC = (u32 *)p;
    PopMatrix();
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80079C84);
#endif

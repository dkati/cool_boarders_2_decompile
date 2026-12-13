/* for: bp comb free hp omt sbc1 sbc2 tm vs */
#include "ovl/shared/near_tris.h"
extern void *func_80024A48(); /* GsTMDdivTG3L */

#ifdef NON_MATCHING
/* Draw n near triangles with a picture, a normal per corner (TMD 0x34) */
void *NearModel_DrawTNG3(u8 *prim, SVECTOR *verts, SVECTOR *norms, void *pk, s32 n, s32 shift, ShGsOT *ot, u32 *scr) {
    NearDiv *d = (NearDiv *)scr;
    u8 rgb[4];
    u32 sz[3];
    NearV *e[20]; /* the corners after clipping */
    s32 otz, kind, i, m;
    u32 *entry;
    POLY_GT3 *t;
    POLY_GT4 *q;
    SVECTOR *a, *b, *c;

    for (; n != 0; n--, prim += 0x1C) {
        a = CORNER(verts, prim, 9);
        b = CORNER(verts, prim, 11);
        c = CORNER(verts, prim, 13);
        rgb[0] = rgb[1] = rgb[2] = 0x80;
        rgb[3] = 0x34;
        kind = near_project(a, b, c, scr, &otz, sz);
        if (kind == 0) {
            continue;
        }
        entry = &ot->org[otz >> shift];
        if (kind == 1) {
            if (g_GsHalvings != 0) {
                d->ndiv = g_GsHalvings;
                d->w = g_ScreenWidth;
                d->h = g_ScreenHeight;
                pk = func_80024A48(prim, verts, norms, pk, 1, shift, ot, d);
                continue;
            }
            t = pk;
            gte_ldv3(CORNER(norms, prim, 8), CORNER(norms, prim, 10), CORNER(norms, prim, 12));
            gte_ldrgb(rgb);
            gte_ncct();
            gte_strgb3(&t->r0, &t->r1, &t->r2);
            *(u32 *)&t->x0 = scr[0];
            *(u32 *)&t->x1 = scr[1];
            *(u32 *)&t->x2 = scr[2];
            *(u16 *)&t->u0 = PRIM_W(prim, 1);
            t->clut = ((u16 *)prim)[3];
            *(u16 *)&t->u1 = PRIM_W(prim, 2);
            t->tpage = ((u16 *)prim)[5];
            *(u16 *)&t->u2 = PRIM_W(prim, 3);
            NEAR_LINK(entry, t, 9, 0x34);
            pk = t + 1;
        } else {
            gte_ldv3(CORNER(norms, prim, 8), CORNER(norms, prim, 10), CORNER(norms, prim, 12));
            gte_ldrgb(rgb);
            gte_ncct();
            gte_strgb3(&scr[0], &scr[1], &scr[2]);
            m = Clip3GTP(a, b, c, prim + 4, prim + 8, prim + 12, &scr[0], &scr[1], &scr[2], e);
            if (!near_left(e, m)) {
                continue;
            }
            if (g_GsHalvings != 0) {
                for (i = 1; i < m - 1; i++) {
                    near_div(d, prim, *(u32 *)rgb, entry);
                    near_div_corner(&d->r[0], &e[i]->v, e[i]->uv, e[i]->rgb, e[i]->sxy, e[i]->sxyz.vz);
                    near_div_corner(&d->r[1], &e[i + 1]->v, e[i + 1]->uv, e[i + 1]->rgb, e[i + 1]->sxy, e[i + 1]->sxyz.vz);
                    near_div_corner(&d->r[2], &e[0]->v, e[0]->uv, e[0]->rgb, e[0]->sxy, e[0]->sxyz.vz);
                    pk = RCpolyGT3(pk, d);
                }
            } else {
                for (i = 1; i < m - 1; i++) {
                    if (i < m - 2) { /* two triangles as one */
                        q = pk;
                        q->clut = ((u16 *)prim)[3];
                        q->tpage = ((u16 *)prim)[5];
                        *(u32 *)&q->r0 = e[i]->rgb;
                        *(u32 *)&q->x0 = e[i]->sxy;
                        *(u16 *)&q->u0 = e[i]->uv;
                        *(u32 *)&q->r1 = e[i + 1]->rgb;
                        *(u32 *)&q->x1 = e[i + 1]->sxy;
                        *(u16 *)&q->u1 = e[i + 1]->uv;
                        *(u32 *)&q->r2 = e[0]->rgb;
                        *(u32 *)&q->x2 = e[0]->sxy;
                        *(u16 *)&q->u2 = e[0]->uv;
                        *(u32 *)&q->r3 = e[i + 2]->rgb;
                        *(u32 *)&q->x3 = e[i + 2]->sxy;
                        *(u16 *)&q->u3 = e[i + 2]->uv;
                        NEAR_LINK(entry, q, 12, 0x3C);
                        i++;
                        pk = q + 1;
                    } else {
                        t = pk;
                        t->clut = ((u16 *)prim)[3];
                        t->tpage = ((u16 *)prim)[5];
                        *(u32 *)&t->r0 = e[i]->rgb;
                        *(u32 *)&t->x0 = e[i]->sxy;
                        *(u16 *)&t->u0 = e[i]->uv;
                        *(u32 *)&t->r1 = e[i + 1]->rgb;
                        *(u32 *)&t->x1 = e[i + 1]->sxy;
                        *(u16 *)&t->u1 = e[i + 1]->uv;
                        *(u32 *)&t->r2 = e[0]->rgb;
                        *(u32 *)&t->x2 = e[0]->sxy;
                        *(u16 *)&t->u2 = e[0]->uv;
                        NEAR_LINK(entry, t, 9, 0x34);
                        pk = t + 1;
                    }
                }
            }
        }
    }
    return pk;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, NearModel_DrawTNG3);
#endif

/* for: bp comb free hp omt sbc1 sbc2 tm vs */
#include "ovl/shared/near_tris.h"
extern void *GsTMDdivTF3L();

#ifdef NON_MATCHING
/* Draw n near triangles with a picture, one normal each (TMD 0x24) */
void *NearModel_DrawTNF3(u8 *prim, SVECTOR *verts, SVECTOR *norms, void *pk, s32 n, s32 shift, DrawTable *ot, u32 *scr) {
    NearDiv *d = (NearDiv *)scr;
    u8 rgb[4];
    u32 sz[3];
    NearV *e[20]; /* the corners after clipping */
    s32 otz, kind, i, m;
    u32 *entry;
    POLY_FT3 *t;
    POLY_FT4 *q;
    SVECTOR *a, *b, *c;

    for (; n != 0; n--, prim += 0x18) {
        a = CORNER(verts, prim, 9);
        b = CORNER(verts, prim, 10);
        c = CORNER(verts, prim, 11);
        rgb[0] = rgb[1] = rgb[2] = 0x80;
        rgb[3] = 0x24;
        kind = near_project(a, b, c, scr, &otz, sz);
        if (kind == 0) {
            continue;
        }
        entry = &ot->org[otz >> shift];
        if (kind == 1) {
            if (g_GsHalvings != 0) {
                d->ndiv = g_GsHalvings;
                d->w = VIEW_WIDTH;
                d->h = g_ScreenHeight;
                pk = GsTMDdivTF3L(prim, verts, norms, pk, 1, shift, ot, d);
                continue;
            }
            t = pk;
            gte_ldv(0, CORNER(norms, prim, 8));
            gte_ldrgb(rgb);
            gte_nccs();
            gte_strgb(&t->r0);
            *(u32 *)&t->x0 = scr[0];
            *(u32 *)&t->x1 = scr[1];
            *(u32 *)&t->x2 = scr[2];
            *(u16 *)&t->u0 = PRIM_W(prim, 1);
            t->clut = ((u16 *)prim)[3];
            *(u16 *)&t->u1 = PRIM_W(prim, 2);
            t->tpage = ((u16 *)prim)[5];
            *(u16 *)&t->u2 = PRIM_W(prim, 3);
            NEAR_LINK(entry, t, 7, 0x24);
            pk = t + 1;
        } else {
            m = Clip3FTP(a, b, c, prim + 4, prim + 8, prim + 12, e);
            if (!near_left(e, m)) {
                continue;
            }
            gte_ldv(0, CORNER(norms, prim, 8));
            gte_ldrgb(rgb);
            gte_nccs();
            gte_strgb(rgb);
            if (g_GsHalvings != 0) {
                for (i = 1; i < m - 1; i++) {
                    near_div(d, prim, *(u32 *)rgb, entry);
                    near_div_corner(&d->r[0], &e[i]->v, e[i]->uv, *(u32 *)rgb, e[i]->sxy, e[i]->sxyz.vz);
                    near_div_corner(&d->r[1], &e[i + 1]->v, e[i + 1]->uv, *(u32 *)rgb, e[i + 1]->sxy, e[i + 1]->sxyz.vz);
                    near_div_corner(&d->r[2], &e[0]->v, e[0]->uv, *(u32 *)rgb, e[0]->sxy, e[0]->sxyz.vz);
                    pk = RCpolyFT3(pk, d);
                }
            } else {
                for (i = 1; i < m - 1; i++) {
                    if (i < m - 2) { /* two triangles as one */
                        q = pk;
                        q->clut = ((u16 *)prim)[3];
                        q->tpage = ((u16 *)prim)[5];
                        *(u32 *)&q->r0 = *(u32 *)rgb;
                        *(u32 *)&q->x0 = e[i]->sxy;
                        *(u16 *)&q->u0 = e[i]->uv;
                        *(u32 *)&q->x1 = e[i + 1]->sxy;
                        *(u16 *)&q->u1 = e[i + 1]->uv;
                        *(u32 *)&q->x2 = e[0]->sxy;
                        *(u16 *)&q->u2 = e[0]->uv;
                        *(u32 *)&q->x3 = e[i + 2]->sxy;
                        *(u16 *)&q->u3 = e[i + 2]->uv;
                        NEAR_LINK(entry, q, 9, 0x2C);
                        i++;
                        pk = q + 1;
                    } else {
                        t = pk;
                        t->clut = ((u16 *)prim)[3];
                        t->tpage = ((u16 *)prim)[5];
                        *(u32 *)&t->r0 = *(u32 *)rgb;
                        *(u32 *)&t->x0 = e[i]->sxy;
                        *(u16 *)&t->u0 = e[i]->uv;
                        *(u32 *)&t->x1 = e[i + 1]->sxy;
                        *(u16 *)&t->u1 = e[i + 1]->uv;
                        *(u32 *)&t->x2 = e[0]->sxy;
                        *(u16 *)&t->u2 = e[0]->uv;
                        NEAR_LINK(entry, t, 7, 0x24);
                        pk = t + 1;
                    }
                }
            }
        }
    }
    return pk;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, NearModel_DrawTNF3);
#endif

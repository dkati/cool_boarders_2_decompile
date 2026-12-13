/* for: bp comb free hp omt sbc1 sbc2 tm vs */
#include "ovl/shared/near_tris.h"

#ifdef NON_MATCHING
/* Draw n near triangles with a picture and one fixed colour (TMD 0x25; the
   blue part is read from the green one).
   The original links the packet after the one it made when a clipped
   triangle is not halved, which would hang the drawing; the game always
   halves here, so it never shows. Put right. */
void *NearModel_DrawTF3L(u8 *prim, SVECTOR *verts, void *pk, s32 n, s32 shift, DrawTable *ot, u32 *scr) {
    NearDiv *d = (NearDiv *)scr;
    u8 rgb[4];
    u32 sz[3];
    NearV *e[20]; /* the corners after clipping */
    s32 otz, kind, i, m;
    u32 *entry;
    POLY_FT3 *t;
    POLY_FT4 *q;
    SVECTOR *a, *b, *c;

    for (; n != 0; n--, prim += 0x1C) {
        a = CORNER(verts, prim, 10);
        b = CORNER(verts, prim, 11);
        c = CORNER(verts, prim, 12);
        rgb[0] = prim[16];
        rgb[1] = prim[17];
        rgb[2] = prim[17];
        rgb[3] = 0x24;
        kind = near_project(a, b, c, scr, &otz, sz);
        if (kind == 0) {
            continue;
        }
        entry = &ot->org[otz >> shift];
        if (kind == 1) {
            if (g_GsHalvings != 0) {
                u32 xy0 = scr[0], xy1 = scr[1], xy2 = scr[2];

                near_div(d, prim, *(u32 *)rgb, entry);
                near_div_corner(&d->r[0], a, PRIM_W(prim, 1), *(u32 *)rgb, xy0, sz[0]);
                near_div_corner(&d->r[1], b, PRIM_W(prim, 2), *(u32 *)rgb, xy1, sz[1]);
                near_div_corner(&d->r[2], c, PRIM_W(prim, 3), *(u32 *)rgb, xy2, sz[2]);
                pk = RCpolyFT3(pk, d);
                continue;
            }
            t = pk;
            *(u32 *)&t->r0 = *(u32 *)rgb;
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
INCLUDE_ASM(OVL_ASM_DIR, NearModel_DrawTF3L);
#endif

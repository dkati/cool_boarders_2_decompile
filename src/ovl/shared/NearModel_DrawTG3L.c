/* for: bp comb free hp omt sbc1 sbc2 tm vs */
#include "ovl/shared/near_tris.h"

#ifdef NON_MATCHING
/* Draw n near triangles with a picture and a fixed colour per corner (TMD
   0x35).
   The original links the packet after the one it made when a clipped
   triangle is not halved, which would hang the drawing; the game always
   halves here, so it never shows. Put right. */
void *NearModel_DrawTG3L(u8 *prim, SVECTOR *verts, void *pk, s32 n, s32 shift, DrawTable *ot, u32 *scr) {
    NearDiv *d = (NearDiv *)scr;
    u8 rgb[4];
    u32 sz[3];
    NearV *e[20]; /* the corners after clipping */
    s32 otz, kind, i, m;
    u32 *entry;
    POLY_GT3 *t;
    SVECTOR *a, *b, *c;

    for (; n != 0; n--, prim += 0x24) {
        a = CORNER(verts, prim, 14);
        b = CORNER(verts, prim, 15);
        c = CORNER(verts, prim, 16);
        rgb[0] = rgb[1] = rgb[2] = 0x80;
        rgb[3] = 0x34;
        kind = near_project(a, b, c, scr, &otz, sz);
        if (kind == 0) {
            continue;
        }
        entry = &ot->org[otz >> shift];
        if (kind == 1) {
            if (g_GsHalvings != 0) {
                u32 xy0 = scr[0], xy1 = scr[1], xy2 = scr[2];

                near_div(d, prim, *(u32 *)rgb, entry);
                near_div_corner(&d->r[0], a, PRIM_W(prim, 1), PRIM_W(prim, 4), xy0, sz[0]);
                near_div_corner(&d->r[1], b, PRIM_W(prim, 2), PRIM_W(prim, 5), xy1, sz[1]);
                near_div_corner(&d->r[2], c, PRIM_W(prim, 3), PRIM_W(prim, 6), xy2, sz[2]);
                pk = RCpolyGT3(pk, d);
                continue;
            }
            t = pk;
            *(u32 *)&t->r0 = PRIM_W(prim, 4);
            *(u32 *)&t->r1 = PRIM_W(prim, 5);
            *(u32 *)&t->r2 = PRIM_W(prim, 6);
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
            m = Clip3GTP(a, b, c, prim + 4, prim + 8, prim + 12, prim + 16, prim + 20, prim + 24, e);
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
    return pk;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, NearModel_DrawTG3L);
#endif

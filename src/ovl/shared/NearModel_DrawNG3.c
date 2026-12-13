/* for: bp comb free hp omt sbc1 sbc2 tm vs */
#include "ovl/shared/near_tris.h"

#ifdef NON_MATCHING
/* Draw n near triangles of one colour, a normal per corner (TMD 0x30) */
void *NearModel_DrawNG3(u8 *prim, SVECTOR *verts, SVECTOR *norms, void *pk, s32 n, s32 shift, DrawTable *ot, u32 *scr) {
    u8 rgb[4];
    u32 sz[3];
    NearV *e[20]; /* the corners after clipping */
    s32 otz, kind, i, m;
    u32 *entry;
    POLY_G3 *t;
    SVECTOR *a, *b, *c;

    for (; n != 0; n--, prim += 0x14) {
        rgb[0] = prim[4];
        rgb[1] = prim[5];
        rgb[2] = prim[6];
        rgb[3] = 0x30;
        a = CORNER(verts, prim, 5);
        b = CORNER(verts, prim, 7);
        c = CORNER(verts, prim, 9);
        kind = near_project(a, b, c, scr, &otz, sz);
        if (kind == 0) {
            continue;
        }
        entry = &ot->org[otz >> shift];
        gte_ldv3(CORNER(norms, prim, 4), CORNER(norms, prim, 6), CORNER(norms, prim, 8));
        gte_ldrgb(rgb);
        gte_ncct();
        gte_strgb3(&scr[3], &scr[4], &scr[5]);
        if (kind == 1) {
            t = pk;
            *(u32 *)&t->x0 = scr[0];
            *(u32 *)&t->x1 = scr[1];
            *(u32 *)&t->x2 = scr[2];
            *(u32 *)&t->r0 = scr[3];
            *(u32 *)&t->r1 = scr[4];
            *(u32 *)&t->r2 = scr[5];
            NEAR_LINK(entry, t, 6, 0x30);
            pk = t + 1;
        } else {
            m = Clip3GP(a, b, c, &scr[3], &scr[4], &scr[5], e);
            if (!near_left(e, m)) {
                continue;
            }
            for (i = 1; i < m - 1; i++) {
                t = pk;
                *(u32 *)&t->x0 = e[i]->sxy;
                *(u32 *)&t->x1 = e[i + 1]->sxy;
                *(u32 *)&t->x2 = e[0]->sxy;
                *(u32 *)&t->r0 = e[i]->rgb;
                *(u32 *)&t->r1 = e[i + 1]->rgb;
                *(u32 *)&t->r2 = e[0]->rgb;
                NEAR_LINK(entry, t, 6, 0x30);
                pk = t + 1;
            }
        }
    }
    return pk;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, NearModel_DrawNG3);
#endif

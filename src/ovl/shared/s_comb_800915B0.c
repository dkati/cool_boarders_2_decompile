/* for: bp comb free hp omt sbc1 sbc2 tm vs */
#include "ovl/shared/near_tris.h"
extern s32 D_8005803C, D_80058040, D_80058038, D_80058024, D_8005A7A8; /* the library's drawing options */
extern ShPrim3 sd_comb_800A57E0; /* blending for the see-through ones */
extern int rand();
extern void PushMatrix(void);
extern void PopMatrix(void);
extern u_short GetTPage();
extern void SetDrawMode();
extern void s_comb_80096D78(u32 *ot, ShPrim3 *prim);
extern void *GsTMDfastNF3(), *GsTMDfastF4L(), *GsTMDfastNF4(), *GsTMDfastTF4L(), *GsTMDfastTNF4();
extern void *GsTMDfastNG3(), *GsTMDfastG4L(), *GsTMDfastNG4(), *GsTMDfastTG4L(), *GsTMDfastTNG4();
extern void *s_comb_800922A8(u8 *prim, SVECTOR *verts, void *pk, s32 n, s32 shift, ShGsOT *ot, u32 *scr);
extern void *s_comb_80092DCC(u8 *prim, SVECTOR *verts, void *pk, s32 n, s32 shift, ShGsOT *ot, u32 *scr);
extern void *s_comb_80093894(u8 *prim, SVECTOR *verts, SVECTOR *norms, void *pk, s32 n, s32 shift, ShGsOT *ot, u32 *scr);
extern void *s_comb_80093F20(u8 *prim, SVECTOR *verts, SVECTOR *norms, void *pk, s32 n, s32 shift, ShGsOT *ot, u32 *scr);
extern void *s_comb_80094A30(u8 *prim, SVECTOR *verts, SVECTOR *norms, void *pk, s32 n, s32 shift, ShGsOT *ot, u32 *scr);

#ifdef NON_MATCHING
/* Draw a TMD model close to the camera: the library's GsSortObject4, but the
   triangles are clipped at the edges of the view (see near_tris.h). scr: work
   area in the scratchpad. */
void s_comb_800915B0(u32 *obj, ShGsOT *ot, s32 shift, u32 *scr) {
    u8 rgb[4];
    u32 sz[3];
    NearV *e[20]; /* the corners after clipping */
    s32 otz, kind, i, m, left, n, mode, glass;
    u32 *entry;
    u32 *tmd;
    POLY_F3 *t;
    SVECTOR *verts, *norms, *a, *b, *c;
    u8 *p;

    PushMatrix();
    tmd = (u32 *)obj[2];
    verts = (SVECTOR *)tmd[0];
    norms = (SVECTOR *)tmd[2];
    p = (u8 *)tmd[4];
    left = tmd[5];
    D_8005803C = (obj[0] >> 3) & 3;
    D_80058040 = (obj[0] >> 5) & 1;
    D_8005AB58 = (obj[0] >> 9) & 7;
    D_80058038 = (obj[0] >> 6) & 1;
    D_80058024 = (obj[0] >> 8) & 1;
    D_8005A7A8 = (obj[0] >> 30) & 1;
    while (left != 0) {
        mode = p[3] & 0xFD;
        glass = p[3] & 2; /* see-through */
        n = *(u16 *)p;    /* how many of this kind follow */
        switch (mode) {
        case 0x20: /* one colour, one normal: drawn here, one at a time */
            rgb[0] = p[4];
            rgb[1] = p[5];
            rgb[2] = p[6];
            rgb[3] = mode;
            a = CORNER(verts, p, 5);
            b = CORNER(verts, p, 6);
            c = CORNER(verts, p, 7);
            kind = near_project(a, b, c, scr, &otz, sz);
            if (otz >= sd_comb_800A5AEC && glass) {
                /* a kind of blending, now and then another */
                SetDrawMode(&sd_comb_800A57E0, 0, 0, (u16)GetTPage(0, rand() % 60 == 0, 0, 0), 0);
            }
            entry = &ot->org[otz >> shift];
            if (kind == 1) {
                m = 3;
            } else if (kind == 2) {
                m = Clip3FP(a, b, c, e);
                if (!near_left(e, m)) {
                    m = 0;
                }
            } else {
                m = 0;
            }
            if (m != 0) {
                gte_ldv(0, CORNER(norms, p, 4));
                gte_ldrgb(rgb);
                gte_nccs();
                gte_strgb(rgb);
            }
            for (i = 1; i < m - 1; i++) {
                t = (POLY_F3 *)D_80058ACC;
                *(u32 *)&t->x0 = kind == 1 ? scr[0] : e[i]->sxy;
                *(u32 *)&t->x1 = kind == 1 ? scr[1] : e[i + 1]->sxy;
                *(u32 *)&t->x2 = kind == 1 ? scr[2] : e[0]->sxy;
                *(u32 *)&t->r0 = *(u32 *)rgb;
                D_80058ACC = (u32 *)(t + 1);
                NEAR_LINK(entry, t, 4, glass ? 0x22 : 0x20);
                if (glass) {
                    s_comb_80096D78(entry, &sd_comb_800A57E0);
                }
            }
            p += 0x10;
            left--;
            break;
        case 0x21:
            D_80058ACC = GsTMDfastNF3(p, verts, D_80058ACC, n, shift, ot);
            p += n * 0x10;
            left -= n;
            break;
        case 0x24:
            D_80058ACC = s_comb_80094A30(p, verts, norms, D_80058ACC, n, shift, ot, scr);
            p += n * 0x18;
            left -= n;
            break;
        case 0x25:
            D_80058ACC = s_comb_800922A8(p, verts, D_80058ACC, n, shift, ot, scr);
            p += n * 0x1C;
            left -= n;
            break;
        case 0x28:
            D_80058ACC = GsTMDfastF4L(p, verts, norms, D_80058ACC, n, shift, ot);
            p += n * 0x14;
            left -= n;
            break;
        case 0x29:
            D_80058ACC = GsTMDfastNF4(p, verts, D_80058ACC, n, shift, ot);
            p += n * 0x10;
            left -= n;
            break;
        case 0x2C:
            D_80058ACC = GsTMDfastTF4L(p, verts, norms, D_80058ACC, n, shift, ot);
            p += n * 0x20;
            left -= n;
            break;
        case 0x2D:
            D_80058ACC = GsTMDfastTNF4(p, verts, D_80058ACC, n, shift, ot);
            p += n * 0x20;
            left -= n;
            break;
        case 0x30:
            D_80058ACC = s_comb_80093894(p, verts, norms, D_80058ACC, n, shift, ot, scr);
            p += n * 0x14;
            left -= n;
            break;
        case 0x31:
            D_80058ACC = GsTMDfastNG3(p, verts, D_80058ACC, n, shift, ot);
            p += n * 0x18;
            left -= n;
            break;
        case 0x34:
            D_80058ACC = s_comb_80093F20(p, verts, norms, D_80058ACC, n, shift, ot, scr);
            p += n * 0x1C;
            left -= n;
            break;
        case 0x35:
            D_80058ACC = s_comb_80092DCC(p, verts, D_80058ACC, n, shift, ot, scr);
            p += n * 0x24;
            left -= n;
            break;
        case 0x38:
            D_80058ACC = GsTMDfastG4L(p, verts, norms, D_80058ACC, n, shift, ot);
            p += n * 0x18;
            left -= n;
            break;
        case 0x39:
            D_80058ACC = GsTMDfastNG4(p, verts, D_80058ACC, n, shift, ot);
            p += n * 0x1C;
            left -= n;
            break;
        case 0x3C:
            D_80058ACC = GsTMDfastTG4L(p, verts, norms, D_80058ACC, n, shift, ot);
            p += n * 0x24;
            left -= n;
            break;
        case 0x3D:
            D_80058ACC = GsTMDfastTNG4(p, verts, D_80058ACC, n, shift, ot);
            p += n * 0x2C;
            left -= n;
            break;
        default:
            left--;
            break;
        }
    }
    PopMatrix();
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_800915B0);
#endif

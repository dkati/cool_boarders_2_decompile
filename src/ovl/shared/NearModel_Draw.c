/* for: bp comb free hp omt sbc1 sbc2 tm vs */
#include "ovl/shared/near_tris.h"
extern s32 g_GsObjectLightMode, g_GsOwnLightMode, g_GsLightOff, g_GsBothSides, g_GsSeeThrough; /* the library's drawing options */
extern ShPrim3 g_NearGlassMode; /* blending for the see-through ones */
extern int rand();
extern void PushMatrix(void);
extern void PopMatrix(void);
extern u_short GetTPage();
extern void SetDrawMode();
extern void Draw_AddMode(u32 *ot, ShPrim3 *prim);
extern void *GsTMDfastNF3(), *GsTMDfastF4L(), *GsTMDfastNF4(), *GsTMDfastTF4L(), *GsTMDfastTNF4();
extern void *GsTMDfastNG3(), *GsTMDfastG4L(), *GsTMDfastNG4(), *GsTMDfastTG4L(), *GsTMDfastTNG4();
extern void *NearModel_DrawTF3L(u8 *prim, SVECTOR *verts, void *pk, s32 n, s32 shift, DrawTable *ot, u32 *scr);
extern void *NearModel_DrawTG3L(u8 *prim, SVECTOR *verts, void *pk, s32 n, s32 shift, DrawTable *ot, u32 *scr);
extern void *NearModel_DrawNG3(u8 *prim, SVECTOR *verts, SVECTOR *norms, void *pk, s32 n, s32 shift, DrawTable *ot, u32 *scr);
extern void *NearModel_DrawTNG3(u8 *prim, SVECTOR *verts, SVECTOR *norms, void *pk, s32 n, s32 shift, DrawTable *ot, u32 *scr);
extern void *NearModel_DrawTNF3(u8 *prim, SVECTOR *verts, SVECTOR *norms, void *pk, s32 n, s32 shift, DrawTable *ot, u32 *scr);

#ifdef NON_MATCHING
/* Draw a TMD model close to the camera: the library's GsSortObject4, but the
   triangles are clipped at the edges of the view (see near_tris.h). scr: work
   area in the scratchpad. */
void NearModel_Draw(u32 *obj, DrawTable *ot, s32 shift, u32 *scr) {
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
    tmd = FROM32(u32 *, obj[2]);
    verts = FROM32(SVECTOR *, tmd[0]);
    norms = FROM32(SVECTOR *, tmd[2]);
    p = FROM32(u8 *, tmd[4]);
    left = tmd[5];
    g_GsObjectLightMode = (obj[0] >> 3) & 3;
    g_GsOwnLightMode = (obj[0] >> 5) & 1;
    g_GsHalvings = (obj[0] >> 9) & 7;
    g_GsLightOff = (obj[0] >> 6) & 1;
    g_GsBothSides = (obj[0] >> 8) & 1;
    g_GsSeeThrough = (obj[0] >> 30) & 1;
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
            if (otz >= g_NearestDrawn && glass) {
                /* a kind of blending, now and then another */
                SetDrawMode((DR_MODE *)&g_NearGlassMode, 0, 0, (u16)GetTPage(0, rand() % 60 == 0, 0, 0), 0);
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
                t = (POLY_F3 *)g_NextPrim;
                *(u32 *)&t->x0 = kind == 1 ? scr[0] : e[i]->sxy;
                *(u32 *)&t->x1 = kind == 1 ? scr[1] : e[i + 1]->sxy;
                *(u32 *)&t->x2 = kind == 1 ? scr[2] : e[0]->sxy;
                *(u32 *)&t->r0 = *(u32 *)rgb;
                g_NextPrim = (u32 *)(t + 1);
                NEAR_LINK(entry, t, 4, glass ? 0x22 : 0x20);
                if (glass) {
                    Draw_AddMode(entry, &g_NearGlassMode);
                }
            }
            p += 0x10;
            left--;
            break;
        case 0x21:
            g_NextPrim = GsTMDfastNF3(p, verts, g_NextPrim, n, shift, ot);
            p += n * 0x10;
            left -= n;
            break;
        case 0x24:
            g_NextPrim = NearModel_DrawTNF3(p, verts, norms, g_NextPrim, n, shift, ot, scr);
            p += n * 0x18;
            left -= n;
            break;
        case 0x25:
            g_NextPrim = NearModel_DrawTF3L(p, verts, g_NextPrim, n, shift, ot, scr);
            p += n * 0x1C;
            left -= n;
            break;
        case 0x28:
            g_NextPrim = GsTMDfastF4L(p, verts, norms, g_NextPrim, n, shift, ot);
            p += n * 0x14;
            left -= n;
            break;
        case 0x29:
            g_NextPrim = GsTMDfastNF4(p, verts, g_NextPrim, n, shift, ot);
            p += n * 0x10;
            left -= n;
            break;
        case 0x2C:
            g_NextPrim = GsTMDfastTF4L(p, verts, norms, g_NextPrim, n, shift, ot);
            p += n * 0x20;
            left -= n;
            break;
        case 0x2D:
            g_NextPrim = GsTMDfastTNF4(p, verts, g_NextPrim, n, shift, ot);
            p += n * 0x20;
            left -= n;
            break;
        case 0x30:
            g_NextPrim = NearModel_DrawNG3(p, verts, norms, g_NextPrim, n, shift, ot, scr);
            p += n * 0x14;
            left -= n;
            break;
        case 0x31:
            g_NextPrim = GsTMDfastNG3(p, verts, g_NextPrim, n, shift, ot);
            p += n * 0x18;
            left -= n;
            break;
        case 0x34:
            g_NextPrim = NearModel_DrawTNG3(p, verts, norms, g_NextPrim, n, shift, ot, scr);
            p += n * 0x1C;
            left -= n;
            break;
        case 0x35:
            g_NextPrim = NearModel_DrawTG3L(p, verts, g_NextPrim, n, shift, ot, scr);
            p += n * 0x24;
            left -= n;
            break;
        case 0x38:
            g_NextPrim = GsTMDfastG4L(p, verts, norms, g_NextPrim, n, shift, ot);
            p += n * 0x18;
            left -= n;
            break;
        case 0x39:
            g_NextPrim = GsTMDfastNG4(p, verts, g_NextPrim, n, shift, ot);
            p += n * 0x1C;
            left -= n;
            break;
        case 0x3C:
            g_NextPrim = GsTMDfastTG4L(p, verts, norms, g_NextPrim, n, shift, ot);
            p += n * 0x24;
            left -= n;
            break;
        case 0x3D:
            g_NextPrim = GsTMDfastTNG4(p, verts, g_NextPrim, n, shift, ot);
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
INCLUDE_ASM(OVL_ASM_DIR, NearModel_Draw);
#endif

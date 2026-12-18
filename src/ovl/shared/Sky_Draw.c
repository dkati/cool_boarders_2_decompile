/* for: bp comb ending free hp omt sbc1 sbc2 tm vs */
#include "gte.h"
extern SVECTOR *g_SkyPoints; /* the points of the dome */
extern u8 g_SkyColour[4];    /* colour of its top */
extern long ReadGeomScreen(void);
extern void GsSetProjection();      /* SetGeomScreen */
extern void PushMatrix(void);
extern void PopMatrix(void);
#define NO_POINT 0x7FFF7FFF
#ifdef PORT
int port_no_sky(void);
#define SKY_MARK(p) setcode(p, getcode(p) | 1) /* port/gpu.c: this is the sky; nothing else to the GPU */
#else
#define SKY_MARK(p)
#endif
#define SKY_POINT(xy, p)               \
    gte_ldv(0, p);                     \
    gte_rtps();                        \
    xy = _gte_flag() >= 0 ? (s32)_gte_st(14) : NO_POINT;

#ifdef NON_MATCHING
/* Draw the sky: a dome around the camera made of 9 rings of 16 points. From
   the top down: 16 triangles and two rings of quads in one colour, then six
   rings with the picture. Points behind the camera are marked NO_POINT and
   what needs them is left out. geom: distance to the screen for the sky, if
   > 0. (The original keeps its variables in the scratchpad at scr.) */
void Sky_Draw(DrawTable *ot, u32 *scr, s32 geom) {
    s32 xy[16];   /* the ring above */
    s16 u[16];    /* across the picture */
    SVECTOR top;
    s32 cur, prev, first, peak;
    s32 i, j, ring, v, v2;
    s32 old = 0;
    s32 n = 0;
    u32 *entry;
    u8 *pk;
    POLY_F3 *f3;
    POLY_F4 *f4;
    POLY_FT4 *ft4;

#ifdef PORT
    if (port_no_sky()) /* tests: CB2_CRACKS, port/video.c */
        return;
#endif
    PushMatrix();
    if (geom > 0) {
        old = ReadGeomScreen();
        GsSetProjection(geom);
    }
    gte_ldtr(0, 0, 0); /* it turns with the camera but never comes nearer */
    top.vx = 0;
    top.vy = -0x1000;
    top.vz = 0;
    SKY_POINT(peak, &top)
    entry = &ot->org[(1 << ot->length) - 1];
    pk = (u8 *)g_NextPrim;

    for (i = 0; i < 16; i++) {
        SKY_POINT(xy[i], &g_SkyPoints[n])
        n++;
        u[i] = i * 47;
    }
    for (i = 0; i < 16; i++) {
        j = i < 15 ? i + 1 : 0;
        if (peak != NO_POINT && xy[i] != NO_POINT && xy[j] != NO_POINT) {
            f3 = (POLY_F3 *)pk;
            pk += sizeof(POLY_F3);
            *(u32 *)&f3->r0 = *(u32 *)g_SkyColour;
            setPolyF3(f3);
            SKY_MARK(f3);
            *(s32 *)&f3->x0 = peak;
            *(s32 *)&f3->x1 = xy[j];
            *(s32 *)&f3->x2 = xy[i];
            addPrim(entry, f3);
        }
    }

    v = 0;
    for (ring = 1; ring < 9; ring++) {
        v2 = (ring - 1) * 0xFF / 7;
        first = prev = NO_POINT;
        for (i = 0; i <= 16; i++) {
            /* i = 16: back to the first point, to close the ring */
            s32 left = i > 0 ? xy[i - 1] : 0;
            s32 right = i < 16 ? xy[i] : first;

            if (i < 16) {
                SKY_POINT(cur, &g_SkyPoints[n])
                n++;
            } else {
                cur = xy[0];
            }
            if (i == 0) {
                first = xy[0];
            } else {
                if (left != NO_POINT && right != NO_POINT && prev != NO_POINT && cur != NO_POINT) {
                    if (ring < 3) {
                        f4 = (POLY_F4 *)pk;
                        pk += sizeof(POLY_F4);
                        *(u32 *)&f4->r0 = *(u32 *)g_SkyColour;
                        setPolyF4(f4);
                        SKY_MARK(f4);
                        if (i < 16) {
                            *(s32 *)&f4->x0 = prev;
                            *(s32 *)&f4->x1 = cur;
                            *(s32 *)&f4->x2 = left;
                            *(s32 *)&f4->x3 = right;
                        } else {
                            *(s32 *)&f4->x0 = left;
                            *(s32 *)&f4->x1 = right;
                            *(s32 *)&f4->x2 = prev;
                            *(s32 *)&f4->x3 = cur;
                        }
                        addPrim(entry, f4);
                    } else {
                        ft4 = (POLY_FT4 *)pk;
                        pk += sizeof(POLY_FT4);
                        setPolyFT4(ft4);
                        setRGB0(ft4, 0x80, 0x80, 0x80);
                        /* the picture is wider than a texture page */
                        ft4->tpage = (((u[i - 1] >> 1) + 0x280) & 0x3C0) >> 6 | 0x80;
                        ft4->clut = 0x7FF0;
                        ft4->u0 = ft4->u2 = u[i - 1] & 0x7F;
                        ft4->u1 = ft4->u3 = i < 16 ? (u[i - 1] & 0x7F) + 47 : (u[15] & 0x7F) - 1 - u[15];
                        ft4->v0 = ft4->v1 = v;
                        ft4->v2 = ft4->v3 = v2;
                        *(s32 *)&ft4->x0 = left;
                        *(s32 *)&ft4->x1 = right;
                        *(s32 *)&ft4->x2 = prev;
                        *(s32 *)&ft4->x3 = cur;
                        addPrim(entry, ft4);
                    }
                }
                xy[i - 1] = prev;
            }
            if (i < 16) {
                prev = cur;
            }
        }
        if (ring >= 3) {
            v = v2;
        }
    }
    g_NextPrim = (u32 *)pk;
    if (old > 0) {
        GsSetProjection(old);
    }
    PopMatrix();
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Sky_Draw);
#endif
#undef NO_POINT
#undef SKY_POINT
#undef SKY_MARK

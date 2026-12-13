/* Shared by the routines that draw the triangles of a TMD model close to the
   camera: like the library's GsTMDfast ones, but a triangle that reaches
   outside the view is cut at its edges (the library's Clip3..) instead of
   being dropped or distorted. */
#ifndef NEAR_TRIS_H
#define NEAR_TRIS_H
#include "gte.h"

/* A corner made by the clipping (PsyQ EVECTOR, 0x2C) */
typedef struct {
    SVECTOR v;
    VECTOR sxyz;
    u32 sxy;  /* 0x18 */
    u32 rgb;  /* 0x1C */
    u32 uv;   /* 0x20 */
    s32 chx, chy;
} NearV;
/* The library's work area for cutting a triangle in smaller ones (PsyQ
   DIVPOLYGON3), made in the scratchpad */
typedef struct {
    SVECTOR v;
    u32 uv;
    u32 c;
    u32 sxy;
    u32 sz;
} NearR; /* 0x18 */
typedef struct {
    s32 ndiv; /* how many times to halve */
    s32 w, h; /* of the screen */
    u16 clut, tpage;
    u32 rgb;
    s32 ot;        /* u32 * (FROM32): port/libgte.c reads this structure */
    NearR r[3];    /* 0x18 */
    u8 pad60[0x48];
    s32 pr[3];     /* 0xA8: NearR * */
} NearDiv;

extern s32 g_GsHalvings;             /* how many times to halve near triangles */
extern s32 g_ScreenWidth, g_ScreenHeight;
#include "ovl/shared/view_width.h"
extern s32 g_NearestDrawn;       /* nearer than this is not drawn */
extern s16 NearModel_ClipCode(s16 x, s16 y);
extern s32 NearModel_IsSmall(DVECTOR *a, DVECTOR *b, DVECTOR *c);
extern s32 Clip3FP(), Clip3GP(), Clip3FTP(), Clip3GTP();
extern void *RCpolyFT3(), *RCpolyGT3();

/* Word n of a TMD primitive, and the corner its halfword n names */
#define PRIM_W(p, n) (((u32 *)(p))[n])
#define CORNER(tab, p, n) ((SVECTOR *)(tab) + ((u16 *)(p))[n])
#define NEAR_LINK(ot, p, len, code_) (setlen(p, len), (p)->code = (code_), addPrim(ot, p))

#ifdef NON_MATCHING
/* Project a triangle: its corners go to scr[0..2], its depth to *otz.
   0: not seen, 1: whole, 2: has to be clipped */
static s32 near_project(SVECTOR *a, SVECTOR *b, SVECTOR *c, u32 *scr, s32 *otz, u32 *sz) {
    DVECTOR *p = (DVECTOR *)scr;
    s32 flag, c0, c1, c2;

    gte_ldv3(a, b, c);
    gte_rtpt();
    gte_stsxy3(&scr[0], &scr[1], &scr[2]);
    flag = _gte_flag();
    gte_avsz3();
    *otz = gte_stotz();
    sz[0] = gte_stsz(1);
    sz[1] = gte_stsz(2);
    sz[2] = gte_stsz(3);
    if (*otz < g_NearestDrawn) {
        return 0;
    }
    if (flag >= 0) {
        if (NearModel_IsSmall(&p[0], &p[1], &p[2]) != -1) {
            return 2;
        }
        gte_ldsxy3(scr[0], scr[1], scr[2]);
        gte_nclip();
        return gte_stopz() > 0;
    }
    /* not seen if it is wholly on one side of the view */
    c0 = NearModel_ClipCode(p[0].vx, p[0].vy);
    c1 = NearModel_ClipCode(p[1].vx, p[1].vy);
    c2 = NearModel_ClipCode(p[2].vx, p[2].vy);
    if (c0 != 0 && c1 != 0 && c2 != 0
        && ((c0 & 3) == (c1 & 3) || (c0 & 0xC) == (c1 & 0xC))
        && ((c1 & 3) == (c2 & 3) || (c1 & 0xC) == (c2 & 0xC))
        && ((c2 & 3) == (c0 & 3) || (c2 & 0xC) == (c0 & 0xC))) {
        return 0;
    }
    return 2;
}

/* Is there something left after the clipping, and does it face the camera? */
static s32 near_left(NearV **e, s32 n) {
    if (n < 3) {
        return 0;
    }
    gte_ldsxy3(e[0]->sxy, e[1]->sxy, e[2]->sxy);
    gte_nclip();
    return gte_stopz() > 0;
}

/* Fill in the head of the work area for prim's triangle */
static void near_div(NearDiv *d, u8 *prim, u32 rgb, u32 *ot) {
    d->ndiv = g_GsHalvings;
    d->w = VIEW_WIDTH;
    d->h = g_ScreenHeight;
    d->clut = ((u16 *)prim)[3];
    d->tpage = ((u16 *)prim)[5];
    d->rgb = rgb;
    d->pr[0] = TO32(&d->r[0]);
    d->pr[1] = TO32(&d->r[1]);
    d->ot = TO32(ot);
    d->pr[2] = TO32(&d->r[2]);
}

static void near_div_corner(NearR *r, SVECTOR *v, u32 uv, u32 c, u32 sxy, u32 sz) {
    r->v = *v;
    r->uv = uv;
    r->c = c;
    r->sxy = sxy;
    r->sz = sz;
}
#endif
#endif

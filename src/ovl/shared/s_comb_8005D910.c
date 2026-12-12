/* for: bp comb free hp omt sbc1 sbc2 tm */
#if RIDERS > 1
#define VIEW_NEXT s_comb_800608D4
#else
#define VIEW_NEXT s_bp_8005F8F8
#endif
#if OVL_RIDER == 0
#define VIEW_RIDER s_comb_8005E7A4
#else
#define VIEW_RIDER s_bp_8005E0E0
#endif
extern u16 sd_comb_8009FF60;   /* the "change view" buttons */
extern u8 sd_comb_8009FF78[];
extern s32 sd_omt_8009ACA8;    /* draw the snow particles */
extern s32 sd_comb_80099ED4;
extern void GsScaleScreen();
extern void s_comb_80078FAC();
extern void s_comb_80079C84();
extern void VIEW_NEXT();
extern s32 s_bp_80060E6C(u8 *r, s32 hold);
extern void s_comb_80060940();
extern void s_comb_8007A648(u8 *ot, s32 *tr, void *coord);
extern void s_omt_8005E874(s32 ot, void *p, s32 a2, s32 a3);
extern s32 s_comb_8005DEE4(s32 kind, s32 id);
extern void s_comb_8005DF88(s32 a0, s32 a1, s32 a2, s32 a3, s32 idx);
extern void VIEW_RIDER(ShGsOT *ot, u8 *r, s32 size);
#if RIDERS > 1 && !defined(OVL_FREE)
#define VIEW_MARKS
extern s32 sd_comb_80099ED0;
extern s32 s_comb_8006BD38();
extern void s_comb_8006BE3C();
#endif
extern void s_comb_8005EB18(ShWidget *w, u8 *rider);

#if defined(OVL_BP) || defined(OVL_HP)
#define VIEW_SKY 3
#else
#define VIEW_SKY 1
#endif

#ifdef NON_MATCHING
/* One frame of a rider's view (single-player variant): handle the
   camera-mode button (the change waits until the camera rig allows it),
   run the camera, draw the sky and course, the snow, then the rider with
   its spray, and the HUD. Returns the course-section result (-1: draw the
   finish backdrop). paused != mode means the view is frozen. */
s32 s_comb_8005D910(s32 ot, s32 who, s32 paused, s32 mode, s32 draw) {
    u8 *r = sd_comb_800A5B10[who];
    s16 *cam = *(s16 **)(r + 0x6D8);
    s32 view = cam[0];
    s32 frozen = -(paused != mode);
    u8 *b = r + 0x28;
    s32 air = *(s32 *)(r + 0x738);
    s32 sw = 0;
    s32 res, i;
    u8 *o;
#ifdef VIEW_MARKS
    s32 *mark;
#endif
#ifdef OVL_SBC2
    s16 *run = *(s16 **)(r + RO(0x4920)), *orun;
    s32 next = run[0x64 / 2] >= 0 ? run[0x58 / 2] + 2 : -1;
#endif

    s_omt_8005E874(ot, r, paused, mode);
    if (paused == mode && mode != 3) {
        if (*(s16 *)(r + RO(0x4906)) != 0) {
            if (*(s16 *)(r + RO(0x4908)) == 0) {
                cam[2] = view;
                if (view == 1) {
                    sw = -1;
                }
            }
        } else if (((*(u32 *)(r + 0x80) ^ *(u32 *)(r + 0xD8)) & *(u32 *)(r + 0x80) & sd_comb_8009FF60) != 0) {
            if (mode == 0 && (u32)(view - 3) >= 2) {
                sw = -(air == 0);
            }
        } else if (mode == 5) {
            if (view == 1) {
                sw = -1;
            }
        } else if (*(s16 *)(r + RO(0x4908)) != 0) {
            if (cam[2] != view && air == 0) {
                sw = -1;
            }
        } else if (air != 0) {
            if (*(s32 *)(r + 0x73C) == 0) {
                cam[2] = view;
                if (view == 1) {
                    sw = -1;
                }
            }
        } else if (*(s32 *)(r + 0x73C) != 0 && cam[2] != view) {
            sw = -1;
        }
        if (sw == -1 && *(s16 *)(*(u8 **)(r + RO(0x4920)) + 0x64) < 0) {
            VIEW_NEXT(r);
            view = cam[0];
            s_comb_80060940(r, view);
        }
    }
    s_bp_80060E6C(r, frozen);
#ifdef OVL_TM
    s_comb_8005DF88((s32)r, ot, (s32)(b + 4), VIEW_SKY, *(s32 *)((u8 *)cam + 0x1A4));
#else
    s_comb_8005DF88(ot, (s32)cam, (s32)(b + 4), VIEW_SKY, *(s32 *)((u8 *)cam + 0x1A4));
#endif
    GsScaleScreen(sd_comb_8009FF78);
    res = s_comb_8005DEE4(sd_comb_800A5D5C->unk14, *(s16 *)(b + 0x14));
    if (res == -1) {
        s_comb_80078FAC(ot, sd_comb_80099ED4 * 4 + 0x1F800000, mode != 3 ? -1 : 0x96);
    }
    if (sd_omt_8009ACA8 != 0) {
        if (view != 3 && view != 5) {
            s_comb_80079C84(ot, *(s32 *)(b + 0x5C) - *(s32 *)(b + 0xB4),
                            *(s32 *)(b + 0x60) - *(s32 *)(b + 0xB8),
                            *(s32 *)(b + 0x64) - *(s32 *)(b + 0xBC),
                            1, sd_comb_80099ED4 * 4 + 0x1F800000, paused != mode);
        } else {
            s_comb_80079C84(ot, 0, 0, 0, 1, sd_comb_80099ED4 * 4 + 0x1F800000, 0);
        }
    }
    for (i = 0; i < RIDERS; i++) {
        o = sd_comb_800A5B10[i];
        if (*(s32 *)(o + RO(0xCC4)) == 0) {
            continue;
        }
        if (i == who) {
            if (view == 1 && cam[4] < 0 && air == 0 && *(s16 *)(r + RO(0x4906)) != 3) {
                continue;
            }
            *(s32 *)(o + 0x1A0) = 0;
            *(s32 *)(o + 0x1A4) = 0;
            *(s32 *)(o + 0x1A8) = 0;
        } else {
            if (draw == 0) {
                continue;
            }
#ifdef OVL_SBC2
            /* the rider two places on, and the ones behind */
            orun = *(s16 **)(o + RO(0x4920));
            if (next != -1 && orun[0x64 / 2] >= 0 && orun[0x58 / 2] == next) {
                continue;
            }
            if (run[0x66 / 2] > 0 && run[0x58 / 2] < orun[0x58 / 2]) {
                continue;
            }
#endif
            *(s32 *)(o + 0x1A0) = *(s32 *)(o + 0x2C) - *(s32 *)(b + 4);
            *(s32 *)(o + 0x1A4) = *(s32 *)(o + 0x30) - *(s32 *)(b + 8);
            *(s32 *)(o + 0x1A8) = *(s32 *)(o + 0x34) - *(s32 *)(b + 0xC);
        }
#ifndef OVL_HP
#ifdef OVL_FREE
        if (i == 0)
#endif
        s_comb_8007A648((u8 *)ot, *(s32 **)(o + RO(0x4914)), o + 0x188);
#endif
        VIEW_RIDER((ShGsOT *)ot, o, i);
#ifdef VIEW_MARKS
        /* a rider behind the camera: the arrow at the edge towards him */
        if (mode == 0 && i != who && s_comb_8006BD38(ot, o, sd_comb_80099ED0 + 3, -0x20) == 0) {
            mark = (s32 *)(r + 0x7FC + (who < i ? i - 1 : i) * 8);
            s_comb_8006BE3C(ot, mark, frozen, ((s16 *)mark)[2],
                            ((*(s32 *)((u8 *)cam + 0x118)
                              - ratan2(*(s32 *)(o + 0x84) - *(s32 *)(b + 0x5C),
                                       *(s32 *)(o + 0x8C) - *(s32 *)(b + 0x64))) << 20) >> 20);
        }
#endif
        *(s32 *)(o + 0x1A0) = 0;
        *(s32 *)(o + 0x1A4) = 0;
        *(s32 *)(o + 0x1A8) = 0;
    }
    s_comb_8005EB18((ShWidget *)ot, r);
#ifdef OVL_TM
    if (*(s16 *)(*(u8 **)(r + RO(0x4920)) + 0x64) >= 0) {
        (*(s16 *)(*(u8 **)(r + RO(0x4920)) + 0x64))--;
    }
#endif
    return res;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8005D910);
#endif
#undef VIEW_SKY
#undef VIEW_NEXT
#undef VIEW_RIDER
#undef VIEW_MARKS

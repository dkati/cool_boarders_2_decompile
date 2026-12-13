/* for: bp comb free hp omt sbc1 sbc2 tm */
#if RIDERS > 1
#define VIEW_NEXT Camera_NextView
#else
#define VIEW_NEXT Camera_NextView2
#endif
#if OVL_RIDER == 0
#define VIEW_RIDER Rider_Draw
#else
#define VIEW_RIDER Rider_Draw2
#endif
extern u8 g_NearScale[];
extern s32 g_SnowFalls;    /* draw the snow particles */
extern s32 g_ScratchUsed;
extern void GsScaleScreen();
extern void Sky_Draw();
extern void Snowfall_Draw();
extern void VIEW_NEXT();
extern s32 Camera_Move(u8 *r, s32 hold);
extern void Camera_SetView();
extern void SnowSpray_Draw(u8 *ot, s32 *tr, void *coord);
extern void Hud_Draw(u8 *ot, void *p, s32 a2, s32 a3);
extern s32 Course_HidesSky(s32 kind, s32 id);
#ifdef OVL_TM
extern void Course_Draw(u8 *r, u8 *ot, s32 *cam, s32 a3, s32 idx);
#else
extern void Course_Draw(u8 *ot, u8 *cam, s32 *off, s32 near, s32 idx);
#endif
extern void VIEW_RIDER(ShGsOT *ot, u8 *r, s32 size);
#if RIDERS > 1 && !defined(OVL_FREE)
#define VIEW_MARKS
extern s32 g_DepthShift;
extern s32 Rider_IsOnScreen();
extern void Hud_BlinkRiderMark();
#endif
extern void Flyer_Update(ShWidget *w, u8 *rider);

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
s32 Rider_DrawView(u8 *ot, s32 who, s32 paused, s32 mode, s32 draw) {
    u8 *r = g_Riders[who];
    s16 *cam = *(s16 **)(r + RIDER_CAMERA);
    s32 view = cam[0];
    s32 frozen = -(paused != mode);
    u8 *b = r + RIDER_KEYS;
    s32 air = *(s32 *)(r + RIDER_FALL);
    s32 sw = 0;
    s32 res, i;
    u8 *o;
#ifdef VIEW_MARKS
    s32 *mark;
#endif
#ifdef OVL_SBC2
    s16 *run = *(s16 **)(r + RIDER_START), *orun;
    s32 next = run[0x64 / 2] >= 0 ? run[0x58 / 2] + 2 : -1;
#endif

    Hud_Draw(ot, r, paused, mode);
    if (paused == mode && mode != 3) {
        if (*(s16 *)(r + RIDER_RAIL) != 0) {
            if (*(s16 *)(r + RIDER_LAST_RAIL) == 0) {
                cam[2] = view;
                if (view == 1) {
                    sw = -1;
                }
            }
        } else if (((*(u32 *)(r + RIDER_LAST) ^ *(u32 *)(r + RIDER_LAST2)) & *(u32 *)(r + RIDER_LAST) & g_Buttons[4]) != 0) {
            if (mode == 0 && (u32)(view - 3) >= 2) {
                sw = -(air == 0);
            }
        } else if (mode == 5) {
            if (view == 1) {
                sw = -1;
            }
        } else if (*(s16 *)(r + RIDER_LAST_RAIL) != 0) {
            if (cam[2] != view && air == 0) {
                sw = -1;
            }
        } else if (air != 0) {
            if (*(s32 *)(r + RIDER_LAST_FALL) == 0) {
                cam[2] = view;
                if (view == 1) {
                    sw = -1;
                }
            }
        } else if (*(s32 *)(r + RIDER_LAST_FALL) != 0 && cam[2] != view) {
            sw = -1;
        }
        if (sw == -1 && *(s16 *)(*(u8 **)(r + RIDER_START) + 0x64) < 0) {
            VIEW_NEXT(r);
            view = cam[0];
            Camera_SetView(r, view);
        }
    }
    Camera_Move(r, frozen);
#ifdef OVL_TM
    Course_Draw(r, ot, (s32 *)(b + 4), VIEW_SKY, *(s32 *)((u8 *)cam + 0x1A4));
#else
    Course_Draw(ot, (u8 *)cam, (s32 *)(b + 4), VIEW_SKY, *(s32 *)((u8 *)cam + 0x1A4));
#endif
    GsScaleScreen(g_NearScale);
    res = Course_HidesSky(g_Race->course, *(s16 *)(b + 0x14));
    if (res == -1) {
        Sky_Draw(ot, (u8 *)0x1F800000 + g_ScratchUsed * 4, mode != 3 ? -1 : 0x96);
    }
    if (g_SnowFalls != 0) {
        if (view != 3 && view != 5) {
            Snowfall_Draw(ot, *(s32 *)(b + 0x5C) - *(s32 *)(b + 0xB4),
                            *(s32 *)(b + 0x60) - *(s32 *)(b + 0xB8),
                            *(s32 *)(b + 0x64) - *(s32 *)(b + 0xBC),
                            1, (u8 *)0x1F800000 + g_ScratchUsed * 4, paused != mode);
        } else {
            Snowfall_Draw(ot, 0, 0, 0, 1, (u8 *)0x1F800000 + g_ScratchUsed * 4, 0);
        }
    }
    for (i = 0; i < RIDERS; i++) {
        o = g_Riders[i];
        if (*(s32 *)(o + RIDER_RECORD) == 0) {
            continue;
        }
        if (i == who) {
            if (view == 1 && cam[4] < 0 && air == 0 && *(s16 *)(r + RIDER_RAIL) != 3) {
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
            orun = *(s16 **)(o + RIDER_START);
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
        SnowSpray_Draw(ot, *(s32 **)(o + RIDER_SPRAY), o + 0x188);
#endif
        VIEW_RIDER((ShGsOT *)ot, o, i);
#ifdef VIEW_MARKS
        /* a rider behind the camera: the arrow at the edge towards him */
        if (mode == 0 && i != who && Rider_IsOnScreen(ot, o, g_DepthShift + 3, -0x20) == 0) {
            mark = (s32 *)(r + 0x7FC + (who < i ? i - 1 : i) * 8);
            Hud_BlinkRiderMark(ot, mark, frozen, ((s16 *)mark)[2],
                            ((*(s32 *)((u8 *)cam + 0x118)
                              - ratan2(*(s32 *)(o + 0x84) - *(s32 *)(b + 0x5C),
                                       *(s32 *)(o + 0x8C) - *(s32 *)(b + 0x64))) << 20) >> 20);
        }
#endif
        *(s32 *)(o + 0x1A0) = 0;
        *(s32 *)(o + 0x1A4) = 0;
        *(s32 *)(o + 0x1A8) = 0;
    }
    Flyer_Update((ShWidget *)ot, r);
#ifdef OVL_TM
    if (*(s16 *)(*(u8 **)(r + RIDER_START) + 0x64) >= 0) {
        (*(s16 *)(*(u8 **)(r + RIDER_START) + 0x64))--;
    }
#endif
    return res;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_DrawView);
#endif
#undef VIEW_SKY
#undef VIEW_NEXT
#undef VIEW_RIDER
#undef VIEW_MARKS

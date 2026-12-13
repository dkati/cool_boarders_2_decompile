/* for: bp comb free hp omt sbc1 sbc2 tm */
#if defined(OVL_OMT) || defined(OVL_SBC1)
#define FEW_PANELS /* only the last trick and the score */
#endif
#define H(o) (*(s16 *)(r + (o)))
#define W(o) (*(s32 *)(r + (o)))
#define Q(o) (*(s32 *)(q + (o)))
extern s32 Hud_DrawFakieSign();
#ifndef FEW_PANELS
extern void Hud_DrawTurns();
#endif
#if defined(OVL_COMB) || defined(OVL_FREE) || defined(OVL_HP) || defined(OVL_TM) || defined(OVL_SBC2)
extern void Hud_DrawCheckpoint();
#endif

/* Where the counters of the panel are (as in COMB), and the score panel */
#if defined(OVL_COMB) || defined(OVL_FREE)
#define QO(o) (o)
#define SCORE Hud_DrawScore
#elif defined(OVL_SBC2)
#define QO(o) ((o) + 8)
#define SCORE Hud_DrawScore2
#else
#define QO(o) ((o) - 8)
#ifdef FEW_PANELS
#define SCORE Hud_DrawScore
#elif defined(OVL_BP)
#define SCORE Hud_DrawScore2
#else
#define SCORE Hud_DrawScore3
#endif
#endif
extern void SCORE();

#if defined(OVL_COMB) || defined(OVL_FREE) || defined(OVL_TM)
#define LAP_PANEL Hud_DrawBigWords
extern void LAP_PANEL();
#elif defined(OVL_SBC2)
#define LAP_PANEL Hud_DrawLapSign
extern void LAP_PANEL();
#endif
#if defined(OVL_COMB) || defined(OVL_FREE) || defined(OVL_HP) || defined(OVL_SBC2)
extern void Hud_DrawFalls();
#endif
#if defined(OVL_COMB) || defined(OVL_FREE) || defined(OVL_HP)
extern void Hud_DrawCourseSign();
#endif
#if !defined(OVL_BP) && !defined(OVL_SBC2)
extern s16 g_ShowTrickNames;
extern void Hud_DrawTrickName();
#endif
#if defined(OVL_COMB) || defined(OVL_FREE)
#define ARROW Rider_DrawArrow
extern s32 ARROW();
extern void Hud_DrawJumpPoints();
#elif defined(OVL_SBC2)
#define ARROW Rider_DrawArrow2
extern s32 ARROW();
#endif
#ifdef OVL_COMB
extern s32 g_ScoreKind; /* game mode */
extern void Hud_DrawPlace();
#endif
#ifdef OVL_SBC2
extern s32 g_PlaceNeeded;
extern s32 Racers_PlayersPlace();
extern void Hud_DrawPlace();
#endif

#ifdef NON_MATCHING
/* Per-frame panels for rider r, each overlay with those it needs: speed,
   time, place, the last trick, the turn counter, the arrow to the rider
   behind and the score. `paused` != mode: they stand still; mode 3 is a
   replay. */
void Hud_Draw(u8 *ot, void *p, s32 paused, s32 mode) {
    u8 *r = p;
    u8 *q = r + RIDER_START_SIGN;
    s32 on = -(paused != mode);
    s32 last = H(RIDER_TRICK_COUNT) - 1;
    s32 course = **(s16 **)(r + RIDER_CAMERA);
    s32 k = *(u16 *)(r + RIDER_BONUS);
    s32 n, dir;

    if (last < 0) {
        last = 0;
    }
    if (course == 1 || g_Race->mode == 6) {
        H(0x7BA) = Hud_DrawFakieSign(ot, H(RIDER_FAKIE), H(0x7BA), 0, 0);
    } else {
        H(0x7BA) = 0xC8;
    }
#if !defined(OVL_BP) && !defined(FEW_PANELS)
    Hud_DrawCheckpoint(ot, 2, q + 0x1C, on, Q(0x20));
#endif
#ifdef LAP_PANEL
    LAP_PANEL(ot, Q(8), q + 4, on, H(RIDER_PLACE));
#endif
#if defined(OVL_COMB) || defined(OVL_FREE) || defined(OVL_HP) || defined(OVL_SBC2)
    Hud_DrawFalls(ot, q + QO(0x3C), on, H(RIDER_FALLS));
#endif
#if defined(OVL_COMB) || defined(OVL_FREE) || defined(OVL_HP)
    Hud_DrawCourseSign(ot, q + 0xC, on);
#endif
#if !defined(OVL_BP) && !defined(OVL_SBC2)
    if (g_ShowTrickNames != 0) {
        Hud_DrawTrickName(ot, *(u8 **)(r + RIDER_TRICK_LIST) + last * TRICK_SIZE, q + QO(0x4C), on, 0x78);
    }
#endif
    if (mode == 3) {
        return;
    }
#ifndef FEW_PANELS
    n = W(RIDER_HALF_TURNS) * 180;
    if (n != 0) {
        Hud_DrawTurns(ot, q + QO(0x44), on, n < 0 ? -n : n, Q(QO(0x48)));
    }
#endif
#ifdef ARROW
    if (mode != 4) {
        dir = 0;
        if (course != 3 && course != 5 && paused != 5 && H(0x3C) >= 5) {
            if (W(RIDER_SPEED) < W(RIDER_FAST)) {
                dir = -1;
            } else if (Q(QO(0x54)) != 0) {
                dir = -1;
                if (on == 0) {
                    Q(QO(0x54))--;
                }
            }
        }
        Q(QO(0x58)) = ARROW(ot, q + QO(0x50), on, r, *(u8 **)(q + QO(0x5C)), Q(QO(0x58)), dir, 3);
    }
#endif
#if defined(OVL_COMB)
    if (g_ScoreKind == 4) {
        k = H(RIDER_FALLS);
    }
    SCORE(ot, r + RIDER_SPLITS, H(RIDER_CHECKPOINT), *(u8 **)(r + RIDER_TRICK_LIST), H(RIDER_TRICK_COUNT), 0, 0, g_ScoreKind, k);
    if (g_ScoreKind == 1 && Q(0x10) >= 0) {
        Q(0x10) = -1;
    }
#elif defined(OVL_TM)
    SCORE(ot, r + RIDER_SPLITS, H(RIDER_CHECKPOINT), *(u8 **)(r + RIDER_TRICK_LIST), H(RIDER_TRICK_COUNT), 0, -8, 5, k);
#elif defined(OVL_FREE) || defined(OVL_SBC2)
    SCORE(ot, r + RIDER_SPLITS, H(RIDER_CHECKPOINT), *(u8 **)(r + RIDER_TRICK_LIST), H(RIDER_TRICK_COUNT), 0, 0, 0, k);
#else
    SCORE(ot, r + RIDER_SPLITS, H(RIDER_CHECKPOINT), *(u8 **)(r + RIDER_TRICK_LIST), H(RIDER_TRICK_COUNT), 0, 0, -1, k);
#endif
#if defined(OVL_COMB) || defined(OVL_FREE)
    Hud_DrawJumpPoints(ot, *(u8 **)(r + RIDER_TRICK_LIST) + last * TRICK_SIZE, q + 0x10, Q(0x14), on, 0);
#endif
#ifdef OVL_COMB
    Hud_DrawPlace(ot, H(RIDER_PLACE), 1, 0, 0);
#endif
#ifdef OVL_SBC2
    Hud_DrawPlace(ot, Racers_PlayersPlace(), g_PlaceNeeded + 1, 0, 0);
#endif
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Hud_Draw);
#endif
#undef H
#undef W
#undef Q
#undef QO
#undef SCORE
#undef LAP_PANEL
#undef ARROW
#undef FEW_PANELS

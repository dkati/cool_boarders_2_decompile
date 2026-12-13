/* for: bp comb free hp omt sbc1 sbc2 tm */
#if defined(OVL_OMT) || defined(OVL_SBC1)
#define FEW_PANELS /* only the last trick and the score */
#endif
extern s32 Hud_DrawFakieSign();
#ifndef FEW_PANELS
extern void Hud_DrawTurns();
#endif
#if defined(OVL_COMB) || defined(OVL_FREE) || defined(OVL_HP) || defined(OVL_TM) || defined(OVL_SBC2)
extern void Hud_DrawCheckpoint();
#endif

/* Where the counters of the panel are (as in COMB), and the score panel */
#if defined(OVL_COMB) || defined(OVL_FREE)
#define SCORE Hud_DrawScore
#elif defined(OVL_SBC2)
#define SCORE Hud_DrawScore2
#else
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
void Hud_Draw(DrawTable *ot, void *p, s32 paused, s32 mode) {
    Rider *r = p;
    s32 on = -(paused != mode);
    s32 last = r->trickCount - 1;
    s32 course = r->camera->view;
    s32 k = *(u16 *)&r->bonus;
    s32 n MAYBE_UNUSED, dir MAYBE_UNUSED;

    if (last < 0) {
        last = 0;
    }
    if (course == 1 || g_Race->mode == 6) {
        r->fakieSign = Hud_DrawFakieSign(ot, r->fakie, r->fakieSign, 0, 0);
    } else {
        r->fakieSign = 0xC8;
    }
#if !defined(OVL_BP) && !defined(FEW_PANELS)
    Hud_DrawCheckpoint(ot, 2, &r->gap, on, r->gapTime);
#endif
#ifdef LAP_PANEL
    LAP_PANEL(ot, r->bigWordKind, &r->bigWord, on, r->place);
#endif
#if defined(OVL_COMB) || defined(OVL_FREE) || defined(OVL_HP) || defined(OVL_SBC2)
    Hud_DrawFalls(ot, &r->fallsSign, on, r->record.falls);
#endif
#if defined(OVL_COMB) || defined(OVL_FREE) || defined(OVL_HP)
    Hud_DrawCourseSign(ot, &r->sign, on);
#endif
#if !defined(OVL_BP) && !defined(OVL_SBC2)
    if (g_ShowTrickNames != 0) {
        Hud_DrawTrickName(ot, (u8 *)r->tricks + last * TRICK_SIZE, &r->trickName, on, 0x78);
    }
#endif
    if (mode == 3) {
        return;
    }
#ifndef FEW_PANELS
    n = r->halfTurns * 180;
    if (n != 0) {
        Hud_DrawTurns(ot, &r->turnsSign, on, n < 0 ? -n : n, r->turnsLeave);
    }
#endif
#ifdef ARROW
    if (mode != 4) {
        dir = 0;
        if (course != 3 && course != 5 && paused != 5 && r->now.piece >= 5) {
            if (r->speed < r->speeds.fast) {
                dir = -1;
            } else if (r->arrowLeft != 0) {
                dir = -1;
                if (on == 0) {
                    r->arrowLeft--;
                }
            }
        }
        r->arrowDir = ARROW(ot, &r->arrowGrow, on, r, r->arrow, r->arrowDir, dir, 3);
    }
#endif
#if defined(OVL_COMB)
    if (g_ScoreKind == 4) {
        k = r->record.falls;
    }
    SCORE(ot, r->record.splits, r->checkpoint, (u8 *)r->tricks, r->trickCount, 0, 0, g_ScoreKind, k);
    if (g_ScoreKind == 1 && r->jumpPoints >= 0) {
        r->jumpPoints = -1;
    }
#elif defined(OVL_TM)
    SCORE(ot, r->record.splits, r->checkpoint, (u8 *)r->tricks, r->trickCount, 0, -8, 5, k);
#elif defined(OVL_FREE) || defined(OVL_SBC2)
    SCORE(ot, r->record.splits, r->checkpoint, (u8 *)r->tricks, r->trickCount, 0, 0, 0, k);
#else
    SCORE(ot, r->record.splits, r->checkpoint, (u8 *)r->tricks, r->trickCount, 0, 0, -1, k);
#endif
#if defined(OVL_COMB) || defined(OVL_FREE)
    Hud_DrawJumpPoints(ot, (u8 *)r->tricks + last * TRICK_SIZE, &r->jumpPoints, r->jumpResult, on, 0);
#endif
#ifdef OVL_COMB
    Hud_DrawPlace(ot, r->place, 1, 0, 0);
#endif
#ifdef OVL_SBC2
    Hud_DrawPlace(ot, Racers_PlayersPlace(), g_PlaceNeeded + 1, 0, 0);
#endif
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Hud_Draw);
#endif
#undef Q
#undef QO
#undef SCORE
#undef LAP_PANEL
#undef ARROW
#undef FEW_PANELS

/* for: bp comb free hp omt sbc1 sbc2 tm vs */
extern void Hud_DrawSpeedUnit();
#ifdef OVL_VS
#define DIST_X 0
#else
#define DIST_X 0x58
#endif

#ifdef PORT
s32 port_metres(void); /* port/units.c */
#endif

#ifdef NON_MATCHING
/* The rider's speed: how far he moved in the last two frames, shown as a number
   with its unit at (x, y + 0x50) if show. Returns the distance itself. */
s32 Rider_DrawSpeed(DrawTable *w, Rider *p, s32 show, s32 x, s32 y) {
    u32 *ot = w->org + 4;
    s32 yy = y + 0x50;
    s32 d = Vector_LengthRounded((s16)(p->last.pos[0] - p->last2.pos[0]), (s16)(p->last.pos[2] - p->last2.pos[2]));
    s32 v = d * 108000 / 170500 * 100 / 110 * 100 / 160;

#ifdef PORT
    if (port_metres()) { /* km/h: without the last step */
        v = d * 108000 / 170500 * 100 / 110;
    }
#endif
    if (show) {
        Hud_DrawSpeedNumber(ot, v, x + DIST_X, yy);
        Hud_DrawSpeedUnit(ot, x + DIST_X + 0x18, yy);
    }
    return d;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_DrawSpeed);
#endif
#undef DIST_X

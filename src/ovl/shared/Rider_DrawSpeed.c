/* for: bp comb free hp omt sbc1 sbc2 tm vs */
typedef struct {
    u8 pad0[0x84];
    s32 x, y, z;    /* 0x84 */
    u8 pad90[0x4C];
    s32 sx, sy, sz; /* 0xDC */
} S8006A9EC;
extern void Hud_DrawSpeedUnit();
#ifdef OVL_VS
#define DIST_X 0
#else
#define DIST_X 0x58
#endif

#ifdef NON_MATCHING
/* The rider's speed: how far he moved in the last two frames, shown as a number
   with its unit at (x, y + 0x50) if show. Returns the distance itself. */
s32 Rider_DrawSpeed(ShWidget *w, S8006A9EC *p, s32 show, s32 x, s32 y) {
    u32 *ot = (u32 *)(w->unk4 + 0x10);
    s32 yy = y + 0x50;
    s32 d = Vector_LengthRounded((s16)(p->x - p->sx), (s16)(p->z - p->sz));
    s32 v = d * 108000 / 170500 * 100 / 110 * 100 / 160;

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

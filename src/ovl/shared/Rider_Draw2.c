/* for: bp hp omt sbc1 sbc2 tm */
#if !defined(OVL_SBC1) && !defined(OVL_SBC2)
#define VIEW_SCALED /* SBC1 and SBC2 draw one size only */
#endif
#define W(o) (*(s32 *)(r + (o)))
extern s32 sd_comb_80099ED0;      /* ordering-table shift */
extern s32 g_RiderSizes2[];        /* model scale per size */
extern void Rider_RefreshParts2();
extern void Shadow_Draw();
extern void GsGetLws();
extern void GsGetLs();
extern void GsSetLsMatrix();
extern void GsSortObject3();
extern MATRIX *ScaleMatrix();

#ifdef NON_MATCHING
/* Draw the rider model: scale its root matrix for the size, sort each body
   part (back to front unless RIDER_SWITCH is set), then the board and the
   rest one ordering-table step nearer; the root matrix is put back */
void Rider_Draw2(ShGsOT *ot, u8 *r, s32 size) {
    s32 n = W(RIDER_FIGURE + 4);
    u8 *parts = *(u8 **)(r + RIDER_FIGURE);
    s16 fwd = *(s16 *)(r + RIDER_SWITCH);
    MATRIX ls, lw;
#ifdef VIEW_SCALED
    MATRIX save;
    VECTOR s, s2;
#endif
    s32 shift;
    s32 i;
    u8 *o;

    shift = sd_comb_80099ED0 + 3;
#ifdef VIEW_SCALED
    save = *(MATRIX *)(r + RIDER_MATRIX);
    memset(&s, 0, sizeof(s));
    s.vx = g_RiderSizes2[size];
    s.vy = g_RiderSizes2[size];
    s.vz = g_RiderSizes2[size];
    s2 = s;
    ScaleMatrix((MATRIX *)(r + RIDER_MATRIX), &s2);
#endif
    Rider_RefreshParts2(r);
    for (i = 0; i < n; i++) {
        o = parts + i * 0x18;
        if (fwd == 0) {
            o = parts + (n - 1 - i) * 0x18;
        }
        if (*(s32 *)(o + 0x14) != -1 && *(s32 *)(o + 8) != 0) {
            *(s32 *)o = 0;
            GsGetLws(*(void **)(o + 4), &lw, &ls);
            GsSetLsMatrix(&ls);
            GsSortObject3(o, ot, shift);
        }
    }
    GsGetLs(r + RIDER_COORD, &ls);
    GsSetLsMatrix(&ls);
    ot->org += 4;
    Shadow_Draw(ot, r, shift);
    ot->org -= 4;
#ifdef VIEW_SCALED
    *(MATRIX *)(r + RIDER_MATRIX) = save;
#endif
}
#undef W
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_Draw2);
#endif
#undef VIEW_SCALED

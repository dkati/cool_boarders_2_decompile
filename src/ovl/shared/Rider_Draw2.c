/* for: bp hp omt sbc1 sbc2 tm */
#if !defined(OVL_SBC1) && !defined(OVL_SBC2)
#define VIEW_SCALED /* SBC1 and SBC2 draw one size only */
#endif
extern s32 g_DepthShift;      /* ordering-table shift */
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
void Rider_Draw2(ShGsOT *ot, Rider *r, s32 size) {
    s32 n = r->figure.list.count;
    u8 *parts = r->figure.list.items;
    s16 fwd = r->switched;
    MATRIX ls, lw;
#ifdef VIEW_SCALED
    MATRIX save;
    VECTOR s, s2;
#endif
    s32 shift;
    s32 i;
    u8 *o;

    shift = g_DepthShift + 3;
#ifdef VIEW_SCALED
    save = r->coord.coord;
    memset(&s, 0, sizeof(s));
    s.vx = g_RiderSizes2[size];
    s.vy = g_RiderSizes2[size];
    s.vz = g_RiderSizes2[size];
    s2 = s;
    ScaleMatrix(&r->coord.coord, &s2);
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
    GsGetLs(&r->coord, &ls);
    GsSetLsMatrix(&ls);
    ot->org += 4;
    Shadow_Draw(ot, r, shift);
    ot->org -= 4;
#ifdef VIEW_SCALED
    r->coord.coord = save;
#endif
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_Draw2);
#endif
#undef VIEW_SCALED

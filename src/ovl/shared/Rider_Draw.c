#define W(o) (*(s32 *)(r + (o)))
extern s32 sd_comb_80099ED0;      /* ordering-table shift */
extern s32 g_RiderSizes[];        /* model scale per size */
extern void Rider_RefreshParts();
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
void Rider_Draw(ShGsOT *ot, u8 *r, s32 size) {
    s32 n = W(RIDER_FIGURE + 4);
    u8 *parts = *(u8 **)(r + RIDER_FIGURE);
    s16 fwd = *(s16 *)(r + RIDER_SWITCH);
    MATRIX save;
    MATRIX ls, lw;
    VECTOR s, s2;
    s32 shift;
    s32 i;
    u8 *o;

    save = *(MATRIX *)(r + RIDER_MATRIX);
    shift = sd_comb_80099ED0 + 3;
    memset(&s, 0, sizeof(s));
    s.vx = g_RiderSizes[size];
    s.vy = g_RiderSizes[size];
    s.vz = g_RiderSizes[size];
    s2 = s;
    ScaleMatrix((MATRIX *)(r + RIDER_MATRIX), &s2);
    Rider_RefreshParts(r);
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
    *(MATRIX *)(r + RIDER_MATRIX) = save;
}
#undef W
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_Draw);
#endif

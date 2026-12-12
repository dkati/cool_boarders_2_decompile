/* for: bp hp omt sbc1 sbc2 tm */
#if !defined(OVL_SBC1) && !defined(OVL_SBC2)
#define VIEW_SCALED /* SBC1 and SBC2 draw one size only */
#endif
#define W(o) (*(s32 *)(r + (o)))
extern s32 sd_comb_80099ED0;      /* ordering-table shift */
extern s32 sd_bp_8009D658[];        /* model scale per size */
extern void s_bp_8005E6C0();
extern void s_comb_8006AC7C();
extern void GsGetLws();
extern void GsGetLs();
extern void GsSetLsMatrix();
extern void GsSortObject3();
extern MATRIX *ScaleMatrix();

#ifdef NON_MATCHING
/* Draw the rider model: scale its root matrix for the size, sort each body
   part (back to front unless RO(0xC54) is set), then the board and the
   rest one ordering-table step nearer; the root matrix is put back */
void s_bp_8005E0E0(ShGsOT *ot, u8 *r, s32 size) {
    s32 n = W(0x1E4 + 4);
    u8 *parts = *(u8 **)(r + 0x1E4);
    s16 fwd = *(s16 *)(r + RO(0xC54));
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
    save = *(MATRIX *)(r + 0x18C);
    memset(&s, 0, sizeof(s));
    s.vx = sd_bp_8009D658[size];
    s.vy = sd_bp_8009D658[size];
    s.vz = sd_bp_8009D658[size];
    s2 = s;
    ScaleMatrix((MATRIX *)(r + 0x18C), &s2);
#endif
    s_bp_8005E6C0(r);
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
    GsGetLs(r + 0x188, &ls);
    GsSetLsMatrix(&ls);
    ot->org += 4;
    s_comb_8006AC7C(ot, r, shift);
    ot->org -= 4;
#ifdef VIEW_SCALED
    *(MATRIX *)(r + 0x18C) = save;
#endif
}
#undef W
#else
INCLUDE_ASM(OVL_ASM_DIR, s_bp_8005E0E0);
#endif
#undef VIEW_SCALED

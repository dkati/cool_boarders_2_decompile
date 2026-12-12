/* for: comb free hp omt sbc1 tm vs */
typedef struct {
    u8 pad0[0x14];
    s32 unk14;
} S8006B2D0;
extern s32 sd_comb_800A5D24;
extern u32 *s_comb_8007B5C0();
#ifdef OVL_VS
extern u32 *func_80086A58();
#endif
extern void s_comb_8006B370();

#ifdef NON_MATCHING
void s_comb_8006B2D0(ShWidget *w, S8006B2D0 *s, s32 *a2, s32 dir, s32 a4
#ifdef OVL_VS
                     , s32 who
#endif
) {
    s32 v = s->unk14;

    if (dir < 0) {
        v = -v;
    } else if (dir == 0) {
        v = 0;
    }
    if (*a2 >= 0) {
#ifdef OVL_VS
        D_80058ACC = func_80086A58(w->unk4 + 0xC, D_80058ACC, who != 1, v, a2, a4);
#else
        D_80058ACC = s_comb_8007B5C0(w->unk4 + 0xC, D_80058ACC, v, a2, a4);
#endif
    }
    if (sd_comb_800A5D24 != 0) {
        s_comb_8006B370(w, s);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8006B2D0);
#endif

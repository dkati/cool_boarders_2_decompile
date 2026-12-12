/* for: main_sel */
typedef struct { s16 y[16]; } S8005D8C4_T;
extern S8005D8C4_T D_80079EDC;
extern s16 D_8007AC18;
extern s16 D_80058C0A;         /* GsDISPENV.screen.y */

#ifdef NON_MATCHING
/* Shake the screen: one step of the table per frame. Returns 1 on the last. */
s32 func_8005D8C4(void) {
    S8005D8C4_T t = D_80079EDC;

    if (D_8007AC18 == 15) {
        D_8007AC18 = 0;
    }
    D_80058C0A = t.y[D_8007AC18++];
    return D_8007AC18 == 15;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005D8C4);
#endif

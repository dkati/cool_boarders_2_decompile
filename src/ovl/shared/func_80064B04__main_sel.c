/* for: main_sel */
extern s32 D_8005AB5C;
extern u32 *D_8007C188[];      /* course pictures */
extern s16 D_8007C1B4;
extern s16 D_8007C1B8;         /* number of courses to choose from */
extern s16 D_8007C1BC;         /* the first of them */
extern s16 D_800570DC, D_800570DE;
extern s32 D_800570E0;
extern u32 sd_main_sel_8007AE2C;   /* new presses, port 2 in the upper half */
extern u32 sd_main_sel_8007AE30;   /* the same, repeating while held */
extern u32 sd_main_sel_8007AE34;   /* held buttons */
extern u16 sd_main_sel_8007CDA6, sd_main_sel_8007CDA8;   /* held, ports 1 and 2 */
extern u16 sd_main_sel_8007CDAA, sd_main_sel_8007CDAC;   /* repeating */
extern u16 sd_main_sel_8007CDAE, sd_main_sel_8007CDB0;   /* new presses */
extern void Sound_PlayEffect();
extern void s_main_sel_8005D7D0(u32 *tim);
extern void *func_80066B00(ShGsOT *ot, void *p, s32 x, s32 y, s16 sel);
extern void *func_8006688C(ShGsOT *ot, void *p, s32 x, s32 y, s16 sel);
extern void *func_80066F44(ShGsOT *ot, void *p, s32 x, s32 y, s16 sel);

#ifdef NON_MATCHING
/* The course panel. While R1 is held in state 2, left and right change the
   course. In state 7 the first picture is bright and the rest dark. */
void *func_80064B04(ShGsOT *ot, void *p, s16 sel) {
    u32 held, edge;
    s16 n;

    D_8007C1B4 = -1;
    if (D_8005AB5C == 2) {     /* the other console chooses */
        held = 0;
        edge = 0;
        s_main_sel_8005D7D0(D_8007C188[D_800570DC]);
    } else {
        held = sd_main_sel_8007CDA6 | sd_main_sel_8007CDA8;
        edge = sd_main_sel_8007CDAE | sd_main_sel_8007CDB0;
    }
    if (D_800570E0 != 0 && (held & 8) && sel == 2) {
        s32 step = 0;

        n = D_800570DC - D_8007C1BC;
        if (edge & 0x8000) {
            if (n != 0) {
                step = -1;
            }
        } else if ((edge & 0x2000) && n != D_8007C1B8 - 1) {
            step = 1;
        }
        if (step != 0) {
            n += step;
            Sound_PlayEffect(3, 0x7F);
            s_main_sel_8005D7D0(D_8007C188[n]);
            D_800570DC = n + D_8007C1BC;
            if (D_800570E0 >= 2 && D_800570E0 <= 4 && D_800570DE != 10) {
                D_800570DE = D_800570DC;
            }
        }
    }
    if (sel == 7) {
        p = func_80066B00(ot, p, 0xC, 0x52, 10);
        sel = 11;
    } else {
        p = func_80066B00(ot, p, 0xC, 0x52, sel);
    }
    p = func_8006688C(ot, p, 7, 0x51, sel);
    return func_80066F44(ot, p, 0x57, 0x59, sel);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80064B04);
#endif

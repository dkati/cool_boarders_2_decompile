/* for: main_sel mode_sel */
#ifdef OVL_MODE_SEL
#define MENU_OT 4              /* log2 of the entries of a drawing list */
#define MENU_PACKETS 0x5DC0    /* bytes per packet buffer */
extern s16 D_80082C7E;
#else
#define MENU_OT 13
#define MENU_PACKETS 0x6D60
#endif
extern u32 *sd_main_sel_8007AE14[2];
extern void *sd_main_sel_8007AE1C[2];
extern s16 sd_main_sel_8007AE24;
extern s16 sd_main_sel_8007CDA4;
extern s32 sd_main_sel_8007AE38;
extern u32 sd_main_sel_8007AE2C;   /* new presses, port 2 in the upper half */
extern u32 sd_main_sel_8007AE30;   /* the same, repeating while held */
extern u32 sd_main_sel_8007AE34;   /* held buttons */
extern u16 sd_main_sel_8007CDA6, sd_main_sel_8007CDA8;   /* held, ports 1 and 2 */
extern u16 sd_main_sel_8007CDAA, sd_main_sel_8007CDAC;   /* repeating */
extern u16 sd_main_sel_8007CDAE, sd_main_sel_8007CDB0;   /* new presses */
extern void *func_8001F1A0();
extern void func_80012770();
extern void func_8002EE40();
extern void func_8002F750();
extern void GsClearOt();
extern void GsSetLightMode();

#ifdef NON_MATCHING
/* Set up the display, camera, two drawing lists and buffers, light and the
   pad state of a menu */
void s_main_sel_8005BA2C(ShGsOT *ot) {
    S80063E24_L light[3];   /* only the first is filled in; all three are set */
    s32 view[8];
    s32 i, buf;

    func_80012770(0x140, 0xF0);
    func_8002EE40(0x200);
    for (i = 0; i < 8; i++) {
        view[i] = 0;
    }
    view[2] = -1000;
    GsSetRefView2(view);
    for (i = 0; i < 2; i++) {
        sd_main_sel_8007AE14[i] = func_8001F1A0(4 << MENU_OT);
    }
    for (i = 0; i < 2; i++) {
        ot[i].length = MENU_OT;
        ot[i].point = 0;
        ot[i].offset = 0;
        ot[i].org = sd_main_sel_8007AE14[i];
        ot[i].tag = sd_main_sel_8007AE14[i] + (1 << MENU_OT) - 1;
    }
    buf = GsGetActiveBuff();
    GsClearOt(0, 0, &ot[buf]);
    sd_main_sel_8007AE1C[0] = func_8001F1A0(MENU_PACKETS);
    sd_main_sel_8007AE1C[1] = func_8001F1A0(MENU_PACKETS);
    func_8002F750(sd_main_sel_8007AE1C[buf]);
    sd_main_sel_8007CDA4 = 2;
    sd_main_sel_8007AE24 = 0;
    GsSetLightMode(0);
    light[0].x = 0;
    light[0].y = 0;
    light[0].z = 1;
    light[0].r = light[0].g = light[0].b = 0x7F;
    for (i = 0; i < 3; i++) {
        GsSetFlatLight(i, &light[i]);
    }
    GsSetAmbient(0x800, 0x800, 0x800);
    sd_main_sel_8007AE2C = 0;
    sd_main_sel_8007AE34 = 0;
    sd_main_sel_8007AE38 = 0;
#ifdef OVL_MODE_SEL
    D_80082C7E = 0;
#endif
    sd_main_sel_8007CDAE = 0;
    sd_main_sel_8007CDA6 = 0;
    sd_main_sel_8007CDB0 = 0;
    sd_main_sel_8007CDA8 = 0;
    sd_main_sel_8007CDAA = 0;
    sd_main_sel_8007CDAC = 0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_main_sel_8005BA2C);
#endif
#undef MENU_OT
#undef MENU_PACKETS

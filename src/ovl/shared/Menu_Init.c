/* for: main_sel mode_sel */
#ifdef OVL_MODE_SEL
#define MENU_OT 4              /* log2 of the entries of a drawing list */
#define MENU_PACKETS 0x5DC0    /* bytes per packet buffer */
extern s16 g_OptionsOpen;
#else
#define MENU_OT 13
#define MENU_PACKETS 0x6D60
#endif
extern u32 *g_MenuOrderTables[2];
extern void *g_MenuPackets[2];
extern s16 g_MenuShowDebugText;
extern s16 g_MenuVSyncs;
extern s32 sd_main_sel_8007AE38;
extern u32 g_PadsPressed;   /* new presses, port 2 in the upper half */
extern u32 g_PadsRepeated;   /* the same, repeating while held */
extern u32 g_PadsHeld;   /* held buttons */
extern u16 g_Pad1Held, g_Pad2Held;   /* held, ports 1 and 2 */
extern u16 g_Pad1Repeated, g_Pad2Repeated;   /* repeating */
extern u16 g_Pad1Pressed, g_Pad2Pressed;   /* new presses */
extern void *Heap_Alloc();
#if defined(PORT) && !defined(OVL_MODE_SEL)
void *port_menu_packets(s32 n); /* port/rivals.c */
#endif
extern void Screen_SetSize();
extern void GsSetProjection();
extern void GsSetWorkBase();
extern void GsClearOt();
extern void GsSetLightMode();

#ifdef NON_MATCHING
/* Set up the display, camera, two drawing lists and buffers, light and the
   pad state of a menu */
void Menu_Init(DrawTable *ot) {
    SceneLight light[3];   /* only the first is filled in; all three are set */
    s32 view[8];
    s32 i, buf;

    Screen_SetSize(0x140, 0xF0);
    GsSetProjection(0x200);
    for (i = 0; i < 8; i++) {
        view[i] = 0;
    }
    view[2] = -1000;
    GsSetRefView2(view);
    for (i = 0; i < 2; i++) {
        g_MenuOrderTables[i] = Heap_Alloc(4 << MENU_OT);
    }
    for (i = 0; i < 2; i++) {
        ot[i].length = MENU_OT;
        ot[i].point = 0;
        ot[i].offset = 0;
        ot[i].org = g_MenuOrderTables[i];
        ot[i].tag = g_MenuOrderTables[i] + (1 << MENU_OT) - 1;
    }
    buf = GsGetActiveBuff();
    GsClearOt(0, 0, &ot[buf]);
#if defined(PORT) && !defined(OVL_MODE_SEL)
    g_MenuPackets[0] = port_menu_packets(0);
    g_MenuPackets[1] = port_menu_packets(1);
#else
    g_MenuPackets[0] = Heap_Alloc(MENU_PACKETS);
    g_MenuPackets[1] = Heap_Alloc(MENU_PACKETS);
#endif
    GsSetWorkBase(g_MenuPackets[buf]);
    g_MenuVSyncs = 2;
    g_MenuShowDebugText = 0;
    GsSetLightMode(0);
    light[0].x = 0;
    light[0].y = 0;
    light[0].z = 1;
    light[0].r = light[0].g = light[0].b = 0x7F;
    for (i = 0; i < 3; i++) {
        GsSetFlatLight(i, &light[i]);
    }
    GsSetAmbient(0x800, 0x800, 0x800);
    g_PadsPressed = 0;
    g_PadsHeld = 0;
    sd_main_sel_8007AE38 = 0;
#ifdef OVL_MODE_SEL
    g_OptionsOpen = 0;
#endif
    g_Pad1Pressed = 0;
    g_Pad1Held = 0;
    g_Pad2Pressed = 0;
    g_Pad2Held = 0;
    g_Pad1Repeated = 0;
    g_Pad2Repeated = 0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Menu_Init);
#endif
#undef MENU_OT
#undef MENU_PACKETS

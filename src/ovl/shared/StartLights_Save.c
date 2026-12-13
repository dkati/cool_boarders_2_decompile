/* The start lights: keep the colours of "wait" and "go", two 16-colour
   palettes in video memory (768,455) and (784,455) */
void StartLights_Save(void) {
    RECT r;

    r.x = 0x300;
    r.y = 0x1C7;
    r.w = 16;
    r.h = 1;
    StoreImage(&r, g_StartLightReady);
    r.x = 0x310;
    StoreImage(&r, g_StartLightReady + 16);
    DrawSync(0);
}

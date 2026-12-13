/* for: sbc2 */
extern s32 Course_Progress();
extern s32 VSync();
extern u16 GetTPage();
extern void SetDrawMode();
extern void Draw_AddMode();
extern void Font_SetColor(s32 i, u8 r, u8 g, u8 b);
extern void Text_Draw();

#ifdef NON_MATCHING
/* The bar at the top that shows how far the 8 riders are: S = start, F =
   finish, a mark in his colour for each; the player's mark blinks */
void Hud_DrawRaceBar(ShWidget *w, RiderStart *racers) {
    static const u8 color[8][3] = {
        {0xFF, 0, 0}, {0, 0xFF, 0}, {0, 0, 0xFF}, {0xFF, 0xFF, 0},
        {0xFF, 0, 0xFF}, {0, 0xFF, 0xFF}, {0xFF, 0xFF, 0xFF}, {0, 0, 0},
    };
    s32 x = -0x90, y = -0x68, width = 0x70, height = 13, size = 4;
    u32 *ot = (u32 *)w->unk4 + 3;
    s32 course = g_Race->course;
    s32 shown = VSync(-1) % 30 > 15;
    ShTile *tile = (ShTile *)g_NextPrim;
    ShPrim3 mode;
    s32 i;

    for (i = 0; i < 8; i++) {
        RiderStart *racer = &racers[i];
        s32 who = racer->who;

        if (i != 0 || shown) {
            tile->tag = 0x03000000;
            tile->r = color[who][0];
            tile->g = color[who][1];
            tile->b = color[who][2];
            tile->code = 0x60;
            tile->x = x + (width - size) * Course_Progress(course, racer->piece) / 255;
            tile->y = y + who + 1;
            tile->w = size;
            tile->h = size;
            addPrim(ot, tile);
            ot++;
            tile++;
        }
    }
    tile->tag = 0x03000000;
    tile->r = 0xFF;
    tile->g = 0xFF;
    tile->b = 0xFF;
    tile->code = 0x62; /* half transparent */
    tile->x = x;
    tile->y = y;
    tile->w = width;
    tile->h = height;
    addPrim(ot, tile);
    tile++;
    g_NextPrim = (u32 *)tile;
    SetDrawMode((DR_MODE *)&mode, 0, 0, GetTPage(0, 0, 0, 0), 0);
    Draw_AddMode(ot, &mode);

    ot = (u32 *)w->unk4 + 3;
    y += (height - 8) / 2;
    Font_SetColor(g_TextFont, 0x20, 0xFF, 0x20);
    Text_Draw(ot, g_TextFont, "S", x - 8, y, 0);
    Font_SetColor(g_TextFont, 0x20, 0x20, 0xFF);
    Text_Draw(ot, g_TextFont, "F", x + width, y, 0);
    Font_SetColor(g_TextFont, 0x80, 0x80, 0x80);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Hud_DrawRaceBar);
#endif

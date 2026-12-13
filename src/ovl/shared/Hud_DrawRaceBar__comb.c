/* for: comb */
extern s32 Course_Progress();
extern s32 VSync();
extern u16 GetTPage();
extern void SetDrawMode();
extern void Draw_AddMode();
extern void Font_SetColor(s32 i, u8 r, u8 g, u8 b);
extern void Text_Draw();
extern s32 g_LinkState;

#ifdef NON_MATCHING
/* The bar at the top that shows how far both riders are: S = start, F =
   finish, a mark for each; the player's own mark blinks */
void Hud_DrawRaceBar(DrawTable *w, s32 a, s32 b, s32 end) {
    static const u8 color[2][3] = {{0xFF, 0, 0}, {0, 0, 0xFF}};
    s32 x = -0x90, y = -0x68, width = 0x70, height = 13, size = 4;
    u32 *ot = w->org + 3;
    s32 course = g_Race->course;
    s32 shown = VSync(-1) % 30 > 15;
    ShTile *tile = (ShTile *)g_NextPrim;
    ShPrim3 mode;
    s32 at[2];
    s32 i;

    at[0] = a;
    at[1] = b;
    for (i = 0; i < 2; i++) {
        /* both programs show the same rider in the same row */
        s32 row = g_LinkState == 1 ? i : 1 - i;

        if (i != 0 || shown) {
            tile->tag = 0x03000000;
            tile->r = color[row][0];
            tile->g = color[row][1];
            tile->b = color[row][2];
            tile->code = 0x60;
            tile->x = x + (width - size) * Course_Progress(course, at[i]) / 255;
            tile->y = y + row * (size + 1) + 2;
            tile->w = size;
            tile->h = size;
            addPrim(ot, tile);
            ot++;
            tile++;
        }
    }
    tile->tag = 0x03000000;
    tile->r = 0x80;
    tile->g = 0x80;
    tile->b = 0x80;
    tile->code = 0x62; /* half transparent */
    tile->x = x;
    tile->y = y;
    tile->w = width;
    tile->h = height;
    addPrim(ot, tile);
    tile++;
    g_NextPrim = (u32 *)tile;
    SetDrawMode((DR_MODE *)&mode, 0, 0, GetTPage(0, 1, 0, 0), 0);
    Draw_AddMode(ot, &mode);

    ot = w->org + 3;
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

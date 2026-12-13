/* for: vs */
typedef struct {
    RECT place[2]; /* upright between views side by side, lying between views above each other */
} RaceBarPlaces;
extern RaceBarPlaces g_RaceBarPlaces;
extern void *Draw_TexturePage();

#ifdef NON_MATCHING
/* A see-through bar with a mark for each rider, player 1 blue and player 2 red; a and b are how far
   they are, 0 to 255 */
u32 *RaceBar_Draw(u32 *ot, u32 *prim, s32 lying, s32 a, s32 b) {
    ShTile *t = (ShTile *)prim;
    RECT *bar = &g_RaceBarPlaces.place[lying];
    s32 at[2];
    s32 i;

    at[0] = a;
    at[1] = b;
    for (i = 0; i < 2; i++) {
        setlen(t, 3);
        t->code = 0x60;
        if (lying) {
            t->x = at[i] / 2 - 0x90;
            t->y = i * 6 - 5;
        } else {
            t->x = i * 6 - 5;
            t->y = 0x50 - at[i] / 2;
        }
        t->w = 4;
        t->h = 4;
        t->r = i == 0 ? 0 : 0xFF;
        t->g = 0x20;
        t->b = i == 0 ? 0xFF : 0;
        addPrim(ot, t);
        t++;
    }
    setlen(t, 3);
    t->code = 0x62; /* half transparent */
    t->x = bar->x;
    t->y = bar->y;
    t->w = bar->w;
    t->h = bar->h;
    t->r = t->g = t->b = 0x80;
    addPrim(ot, t);
    return Draw_TexturePage(ot, t + 1, 0x20);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, RaceBar_Draw);
#endif

/* for: vs */
extern s32 Course_Progress();
extern u32 *RaceBar_Draw();

/* The bar between the two views that shows how far both riders are */
#ifdef NON_MATCHING
void Hud_DrawRaceBar(DrawTable *w, s32 a, s32 b, s32 end, s32 split) {
    s32 course = g_Race->course;

    g_NextPrim = RaceBar_Draw(w->org + 3, g_NextPrim, split != 1, Course_Progress(course, a), Course_Progress(course, b));
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Hud_DrawRaceBar);
#endif

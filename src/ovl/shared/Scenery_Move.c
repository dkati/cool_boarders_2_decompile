extern s16 g_MovingCourses[];
extern s16 g_MovingPieces[];
extern u32 *g_CoursePictures;
extern u32 *Waterfall_Draw();
extern void Scenery_ScrollDown();
extern void Scenery_ScrollLeft();
extern void Scenery_NextPicture();

#ifdef NON_MATCHING
/* Piece `id` of course `kind` is drawn: move its picture on (a waterfall, a
   running strip), if the list of four has one there */
void Scenery_Move(DrawTable *ot, s32 a1, s32 kind, s32 id) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (kind == g_MovingCourses[i * 2] && id == g_MovingPieces[i * 2]) {
            switch (kind) {
            case 2:
                g_NextPrim = Waterfall_Draw(ot, *(s16 *)&g_Mirrored, g_NextPrim, a1);
                break;
            case 7:
                Scenery_ScrollDown();
                break;
            case 9:
                Scenery_ScrollLeft();
                break;
            }
        }
    }
    if (kind == 9 && ((u32)(id - 0x8E) < 3 || (u32)(id - 0xB4) < 5)) {
        Scenery_NextPicture(g_CoursePictures);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Scenery_Move);
#endif

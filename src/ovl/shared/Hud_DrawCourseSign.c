extern u32 *CourseSign_Draw(u8 *, u32 *, s32 *, s32);

void Hud_DrawCourseSign(DrawTable *a, s32 *arg1, s32 arg2) {
    g_NextPrim = CourseSign_Draw((u8 *)(a->org + 3), g_NextPrim, arg1, arg2);
}

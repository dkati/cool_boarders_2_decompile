/* for: vs */
extern s32 g_ScreenWidth;
extern s32 g_ScreenHeight;
typedef struct {
    s16 centre[VIEWS][2];
    RECT rect[VIEWS];
} SplitLayout;
extern SplitLayout g_ScreenLayout;
extern s16 g_ScreenCentre[2]; /* the whole screen, for the panels over both views */
extern RECT g_ScreenRect;

#ifdef NON_MATCHING
static void _layout_rect(RECT *r, s32 x, s32 y, s32 w, s32 h) {
    r->x = x;
    r->y = y;
    r->w = w;
    r->h = h;
}

static void _layout_view(s32 view, s32 x, s32 y, s32 w, s32 h) {
    g_ScreenLayout.centre[view][0] = x + w / 2;
    g_ScreenLayout.centre[view][1] = y + h / 2;
    _layout_rect(&g_ScreenLayout.rect[view], x, y, w, h);
}

/* Where the views of the two players are. 1: side by side, 2: one above the other, other: one view */
void Screen_SetLayout(s32 split) {
    s32 w = g_ScreenWidth, h = g_ScreenHeight;

    switch (split) {
    case 1:
        _layout_view(0, 0, 0, w / 2, h);
        _layout_view(1, w / 2, 0, w / 2, h);
        break;
    case 2:
        _layout_view(0, 0, 0, w, h / 2);
        _layout_view(1, 0, h / 2, w, h / 2);
        break;
    default:
        _layout_view(0, 0, 0, w, h);
        break;
    }
    g_ScreenCentre[0] = w / 2;
    g_ScreenCentre[1] = h / 2;
    _layout_rect(&g_ScreenRect, 0, 0, w, h);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Screen_SetLayout);
#endif

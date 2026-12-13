#ifndef VIEW_WIDTH
/* How wide the view is in which near triangles are drawn; the PC program's can be wider than the screen */
#ifdef PORT
extern s32 port_view_width(s32 w); /* port/libgte.c */
#define VIEW_WIDTH port_view_width(g_ScreenWidth)
#else
#define VIEW_WIDTH g_ScreenWidth
#endif
#endif

extern s32 g_DepthShift;      /* ordering-table shift */
extern s32 g_RiderSizes[];        /* model scale per size */
extern void Rider_RefreshParts();
extern void Shadow_Draw();
extern void GsGetLws();
extern void GsGetLs();
extern void GsSetLsMatrix();
extern void GsSortObject3();
#ifdef PORT
void port_moves_draw(const void *who, s32 pose, s32 n, MATRIX **part); /* port/smooth_moves.c */
void port_half_turn(const void *who, s32 turning, s32 pose, s32 step, s32 steps, s32 n, MATRIX **part, MATRIX *root);
void port_rail_turn(const void *who, s32 rail, s32 turning, s32 n, MATRIX **part, MATRIX *root);
void port_moves_done(void);
extern void port_sort_rider(void *part, void *ot, s32 shift, s32 n); /* port/libgs.c */
#endif
extern MATRIX *ScaleMatrix();

#ifdef NON_MATCHING
/* Draw the rider model: scale its root matrix for the size, sort each body
   part (back to front unless switched is set), then the board and the
   rest one ordering-table step nearer; the root matrix is put back */
void Rider_Draw(DrawTable *ot, Rider *r, s32 size) {
    s32 n = r->figure.list.count;
    FigurePart *parts = r->figure.list.items;
    s16 fwd = r->switched;
    MATRIX save;
    MATRIX ls, lw;
    VECTOR s, s2;
    s32 shift;
    s32 i;
    FigurePart *o;
#ifdef PORT
    FigurePart *board = NULL;
    MATRIX board_ls;
#endif

    save = r->coord.coord;
    shift = g_DepthShift + 3;
    memset(&s, 0, sizeof(s));
    s.vx = g_RiderSizes[size];
    s.vy = g_RiderSizes[size];
    s.vz = g_RiderSizes[size];
    s2 = s;
    ScaleMatrix(&r->coord.coord, &s2);
    Rider_RefreshParts(r);
#ifdef PORT
    { /* from one movement into the next, not at once (drawn only) */
        MATRIX *part[48];
        for (i = 0; i < n && i < 48; i++)
            part[i] = parts[i].id != -1 && parts[i].coord != 0 ? &FROM32(Coord2 *, parts[i].coord)->coord : NULL;
        i = r->figure.pose >= 0 && r->figure.pose < 101 ? r->figure.pose : 0; /* the new grabs are not turns */
        port_half_turn(r, r->rail == 0 ? r->turning : -1, r->figure.pose, r->figure.frame - r->figure.start[i], r->figure.count[i],
                       n, part, &r->coord.coord);
        port_rail_turn(r, r->rail, r->turning, n, part, &r->coord.coord);
        port_moves_draw(r, r->figure.pose, n, part);
    }
#endif
#ifdef PORT
    port_sort_rider(NULL, ot, shift, -1);
#endif
    for (i = 0; i < n; i++) {
        o = &parts[i];
        if (fwd == 0) {
            o = &parts[n - 1 - i];
        }
        if (o->id != -1 && o->model != 0) {
            o->attribute = 0;
            GsGetLws(FROM32(Coord2 *, o->coord), &lw, &ls);
            GsSetLsMatrix(&ls);
#ifdef PORT
            port_sort_rider(o, ot, shift, o - parts);
            if (o - parts == 3) {
                board = o;
                board_ls = ls;
            }
#else
            GsSortObject3(o, ot, shift);
#endif
        }
    }
#ifdef PORT
    if (board != NULL) { /* after all others, to have its place among them */
        GsSetLsMatrix(&board_ls);
        port_sort_rider(board, ot, shift, -2);
    }
#endif
    GsGetLs(&r->coord, &ls);
    GsSetLsMatrix(&ls);
    ot->org += 4;
#ifdef PORT
    port_moves_done();
#endif
    Shadow_Draw(ot, r, shift);
    ot->org -= 4;
    r->coord.coord = save;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_Draw);
#endif

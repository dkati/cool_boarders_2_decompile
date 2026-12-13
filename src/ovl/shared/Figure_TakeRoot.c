
#ifdef NON_MATCHING
/* Take the first free object and hang it on coord. Sets status flags when none is free
   (2) or when more than one was (0x10, count in the top half). */
void *Figure_TakeRoot(PartList *l, void *coord, s32 a, s32 b) {
    FigurePart *e = l->items;
    s32 n = l->count;
    Coord2 *o;
    s32 i;
    s32 k;
    s32 f;

    for (i = 0; i < n; i++) {
        if (FROM32(Coord2 *, e[i].coord)->super == 0) {
            break;
        }
    }
    if (i < n) {
        o = FROM32(Coord2 *, e[i].coord);
        o->super = TO32(coord);
        o->flag = 0;
        o->coord.t[1] += a + b;
        k = 1;
        for (i++; i < n; i++) {
            if (FROM32(Coord2 *, e[i].coord)->super == 0) {
                k++;
            }
        }
        if (k < 2) {
            return o;
        }
        o = NULL;
        f = g_RaceFlags | 0x10;
        f |= k << 16;
    } else {
        o = NULL;
        f = g_RaceFlags | 2;
    }
    g_RaceFlags = f;
    return o;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Figure_TakeRoot);
#endif

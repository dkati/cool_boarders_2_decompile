typedef struct {
    u8 pad0[0xC];
    s32 count;
} S80097800_H;

#ifdef NON_MATCHING
/* Find id in ids; take that slot if it is free. NULL if id is not listed. */
FigurePart *Parts_FindListed(FigurePart **list, s32 id, s32 *ids) {
    s32 n = FROM32(S80097800_H *, (*list)->model)->count;
    FigurePart *e;
    s32 i;

    for (i = 0; i < n; i++, ids++) {
        if (id == *ids) {
            break;
        }
    }
    if (i >= n) {
        e = NULL;
    } else {
        e = &(*list)[i];
        if (e->id == -1) {
            e->id = id;
            e->attribute = 0;
            GsInitCoordinate2(NULL, FROM32(Coord2 *, e->coord));
        }
    }
    return e;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Parts_FindListed);
#endif

/* The slot with this id, or the first free one (taken for id). NULL if full. */
FigurePart *Parts_Take(PartList *l, s32 id) {
    FigurePart *p = l->items;
    s32 i;

    for (i = 0; i < l->count; i++, p++) {
        if (p->id == -1 || p->id == id) {
            break;
        }
    }
    if (i >= l->max) {
        p = NULL;
    } else if (p->id == -1) {
        if (i >= l->count) {
            p = &l->items[l->count++];
        }
        p->id = id;
        p->attribute = 0;
        GsInitCoordinate2(NULL, FROM32(Coord2 *, p->coord));
    }
    return p;
}

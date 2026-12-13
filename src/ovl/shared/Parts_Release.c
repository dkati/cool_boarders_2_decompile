/* Free the entry with this id; drop free entries from the end of the list */
FigurePart *Parts_Release(PartList *l, s32 id) {
    FigurePart *p = l->items;
    s32 i;

    for (i = 0; i < l->count; i++, p++) {
        if (p->id == id) {
            break;
        }
    }
    if (i < l->count) {
        p->id = -1;
        if (i == l->count - 1) {
            do {
                p--;
                l->count--;
            } while (p->id == -1);
        }
        return p;
    }
    return NULL;
}

#ifdef NON_MATCHING
/* Find the entry with this id (NULL if none) */
FigurePart *Parts_Find(PartList *l, s32 id) {
    FigurePart *p = l->items;
    s32 i;

    for (i = 0; i < l->count; i++, p++) {
        if (id == p->id) {
            break;
        }
    }
    if (i == l->count) {
        return NULL;
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Parts_Find);
#endif


#ifdef NON_MATCHING
/* Take a free slot for id (a new one at the end if none). NULL if full. */
SceneObject *Parts_Take2(SceneList *l, s32 id) {
    SceneObject *p = l->items;
    s32 i;

    for (i = 0; i < l->count; i++, p++) {
        if (p->id == -1) {
            break;
        }
    }
    if (i < l->count) {
        if (p->id == -1) {
            p->id = id;
            p->attribute = 0;
            p->model = 0;
            GsInitCoordinate2(NULL, FROM32(Coord2 *, p->coord));
        }
        return p;
    }
    p = NULL;
    if (i < l->max) {
        p = &l->items[l->count++];
        p->attribute = 0;
        p->model = 0;
        p->id = id;
        GsInitCoordinate2(NULL, FROM32(Coord2 *, p->coord));
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Parts_Take2);
#endif


/* Free the entry with this id; drop free entries from the end of the list */
SceneObject *Parts_Release2(SceneList *l, s32 id) {
    SceneObject *p = l->items;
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
    } else {
        p = NULL;
    }
    return p;
}

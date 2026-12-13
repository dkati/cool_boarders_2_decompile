
#ifdef NON_MATCHING
SceneObject *Parts_Find2(SceneList *l, s32 id) {
    SceneObject *p = l->items;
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
INCLUDE_ASM(OVL_ASM_DIR, Parts_Find2);
#endif

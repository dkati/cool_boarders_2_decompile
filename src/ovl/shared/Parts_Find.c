#ifdef NON_MATCHING
/* Find the entry with this id (NULL if none) */
S800977A8_E *Parts_Find(S800977A8 *l, s32 id) {
    S800977A8_E *p = l->items;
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

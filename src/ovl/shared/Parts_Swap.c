typedef struct {
    u8 pad0[0xC];
    s32 n;
} S80097A18_H;

#ifdef NON_MATCHING
/* Swap the entry at the place of id (in ids) with the entry named id2 */
void Parts_Swap(PartList *l, s32 *ids, s32 id2, s32 id) {
    s32 n = FROM32(S80097A18_H *, l->items->model)->n;
    FigurePart *a;
    FigurePart *b;
    FigurePart t;
    s32 i;

    for (i = 0; i < n; i++) {
        if (id == ids[i]) {
            break;
        }
    }
    if (i < n) {
        b = l->items;
        a = &b[i];
        for (i = 0; i < l->count; i++, b++) {
            if (id2 == b->id) {
                break;
            }
        }
        if (i == l->count) {
            return; /* the original goes on with NULL: the PS1 has memory there */
        }
        t = *a;
        a->attribute = b->attribute;
        a->coord = b->coord;
        a->id = b->id;
        b->attribute = t.attribute;
        b->coord = t.coord;
        b->id = t.id;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Parts_Swap);
#endif

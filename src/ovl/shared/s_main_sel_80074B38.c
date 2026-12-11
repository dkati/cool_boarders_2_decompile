typedef struct {
    s32 unk0;
    void *coord;
    s32 unk8;
    s32 id; /* -1 = free */
} S80074B38_E; /* 0x10 */
typedef struct {
    S80074B38_E *items;
    s32 count;
    s32 max;
} S80074B38;

#ifdef NON_MATCHING
/* Take a free slot for id (a new one at the end if none). NULL if full. */
S80074B38_E *s_main_sel_80074B38(S80074B38 *l, s32 id) {
    S80074B38_E *p = l->items;
    s32 i;

    for (i = 0; i < l->count; i++, p++) {
        if (p->id == -1) {
            break;
        }
    }
    if (i < l->count) {
        if (p->id == -1) {
            p->id = id;
            p->unk0 = 0;
            p->unk8 = 0;
            GsInitCoordinate2(NULL, p->coord);
        }
        return p;
    }
    p = NULL;
    if (i < l->max) {
        p = &l->items[l->count++];
        p->unk0 = 0;
        p->unk8 = 0;
        p->id = id;
        GsInitCoordinate2(NULL, p->coord);
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_main_sel_80074B38);
#endif

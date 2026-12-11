typedef struct {
    u8 pad0[0xC];
    s32 id; /* -1 = free */
} S80074C28_E; /* 0x10 */
typedef struct {
    S80074C28_E *items;
    s32 count;
} S80074C28;

/* Free the entry with this id; drop free entries from the end of the list */
S80074C28_E *s_main_sel_80074C28(S80074C28 *l, s32 id) {
    S80074C28_E *p = l->items;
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

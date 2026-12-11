typedef struct {
    u8 pad0[0x14];
    s32 id; /* -1 = free */
} S8009797C_E; /* 0x18 */
typedef struct {
    S8009797C_E *items;
    s32 count;
} S8009797C;

/* Free the entry with this id; drop free entries from the end of the list */
S8009797C_E *s_comb_8009797C(S8009797C *l, s32 id) {
    S8009797C_E *p = l->items;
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

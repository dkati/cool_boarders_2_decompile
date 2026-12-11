typedef struct {
    u8 pad0[0x14];
    s32 id;
} S800977A8_E; /* 0x18 */
typedef struct {
    S800977A8_E *items;
    s32 count;
} S800977A8;

#ifdef NON_MATCHING
/* Find the entry with this id (NULL if none) */
S800977A8_E *s_comb_800977A8(S800977A8 *l, s32 id) {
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
INCLUDE_ASM(OVL_ASM_DIR, s_comb_800977A8);
#endif

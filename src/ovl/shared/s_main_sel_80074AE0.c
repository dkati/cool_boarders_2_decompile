typedef struct {
    u8 pad0[0xC];
    s32 id;
} S80074AE0_E; /* 0x10 */
typedef struct {
    S80074AE0_E *items;
    s32 count;
} S80074AE0;

#ifdef NON_MATCHING
S80074AE0_E *s_main_sel_80074AE0(S80074AE0 *l, s32 id) {
    S80074AE0_E *p = l->items;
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
INCLUDE_ASM(OVL_ASM_DIR, s_main_sel_80074AE0);
#endif

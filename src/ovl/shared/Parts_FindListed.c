typedef struct {
    u8 pad0[0xC];
    s32 count;
} S80097800_H;
typedef struct {
    s32 unk0;
    void *coord;        /* GsCOORDINATE2 */
    S80097800_H *unk8;
    u8 padC[8];
    s32 id;             /* -1 = free */
} S80097800; /* 0x18 */

#ifdef NON_MATCHING
/* Find id in ids; take that slot if it is free. NULL if id is not listed. */
S80097800 *Parts_FindListed(S80097800 **list, s32 id, s32 *ids) {
    s32 n = (*list)->unk8->count;
    S80097800 *e;
    s32 i;

    for (i = 0; i < n; i++, ids++) {
        if (id == *ids) {
            break;
        }
    }
    if (i >= n) {
        e = NULL;
    } else {
        e = &(*list)[i];
        if (e->id == -1) {
            e->id = id;
            e->unk0 = 0;
            GsInitCoordinate2(NULL, e->coord);
        }
    }
    return e;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Parts_FindListed);
#endif

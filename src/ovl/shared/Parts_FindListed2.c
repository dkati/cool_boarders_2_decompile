typedef struct {
    s32 unused0;
    s32 count;
    u8 entries[1]; /* count entries of 0x1C bytes */
} PartIdList;

#ifdef NON_MATCHING
/* The entry whose id (from ids) matches, or NULL */
u8 *Parts_FindListed2(PartIdList *t, s32 *ids, s32 id) {
    s32 *q = &t->count;
    s32 n = *q++;
    u8 *p = (u8 *)q;

    while (n > 0) {
        if (id == *ids) {
            break;
        }
        p += 0x1C;
        n--;
        ids++;
    }
    if (n == 0) {
        p = NULL;
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Parts_FindListed2);
#endif

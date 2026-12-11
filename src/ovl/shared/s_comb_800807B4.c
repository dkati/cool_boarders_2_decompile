typedef struct {
    u16 pad0[2];
    s16 count;
    u16 pad6;
    u32 offset; /* of count entries of 0x20 bytes */
} S800807B4;

#ifdef NON_MATCHING
/* Negate the first word of every entry */
void s_comb_800807B4(S800807B4 *t) {
    s16 n = t->count;
    s16 i;
    s32 *p;

    if (n > 0) {
        p = (s32 *)t + (t->offset >> 2);
        for (i = 0; i < n; i++) {
            *p = -*p;
            p += 8;
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_800807B4);
#endif

typedef struct {
    s32 unk0;
    u8 pad4[0x34];
} S80080770_E;
typedef struct {
    u16 pad0[2];
    u16 count;
    u16 pad6;
    S80080770_E e[1]; /* count entries of 0x38 bytes */
} S80080770;

#ifdef NON_MATCHING
/* Negate the first word of every entry */
void s_comb_80080770(S80080770 *t) {
    s32 *p = &t->e[0].unk0;
    s16 i;

    for (i = 0; i < t->count; i++) {
        *p = -*p;
        p += 14;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80080770);
#endif

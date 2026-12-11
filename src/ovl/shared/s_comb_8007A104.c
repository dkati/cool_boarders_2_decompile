typedef struct {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} S8007A104_E; /* 0x14 */
typedef struct {
    S8007A104_E *items;
    s32 count;
    s32 unk8;
    s16 padC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
} S8007A104; /* 0x14 */
extern CVECTOR sd_comb_800A5D54;

#ifdef NON_MATCHING
/* A new list of n entries (header and entries in one block), and the colour */
S8007A104 *s_comb_8007A104(s32 n, CVECTOR *c) {
    S8007A104 *l = func_8001F1A0(n * sizeof(S8007A104_E) + sizeof(S8007A104));
    s32 i;

    l->items = (S8007A104_E *)(l + 1);
    l->count = n;
    l->unk8 = 0;
    l->unk10 = 0;
    l->unkE = 0;
    l->unk12 = 1;
    if (c == NULL) {
        sd_comb_800A5D54.b = 0x7F;
        sd_comb_800A5D54.g = 0x7F;
        sd_comb_800A5D54.r = 0x7F;
    } else {
        sd_comb_800A5D54 = *c;
    }
    for (i = 0; i < l->count; i++) {
        l->items[i].unk4 = 0;
        l->items[i].unk2 = 0;
        l->items[i].unk0 = 0;
        l->items[i].unkC = 0;
        l->items[i].unk8 = 0;
        l->items[i].unk10 = 0;
    }
    return l;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8007A104);
#endif

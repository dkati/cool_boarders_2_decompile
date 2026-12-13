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
extern CVECTOR g_SprayColour;

#ifdef NON_MATCHING
/* A new list of n entries (header and entries in one block), and the colour */
void *SnowSpray_Create(s32 n, CVECTOR *c) {
    S8007A104 *l = Heap_Alloc(n * sizeof(S8007A104_E) + sizeof(S8007A104));
    s32 i;

    l->items = (S8007A104_E *)(l + 1);
    l->count = n;
    l->unk8 = 0;
    l->unk10 = 0;
    l->unkE = 0;
    l->unk12 = 1;
    if (c == NULL) {
        g_SprayColour.b = 0x7F;
        g_SprayColour.g = 0x7F;
        g_SprayColour.r = 0x7F;
    } else {
        g_SprayColour = *c;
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
INCLUDE_ASM(OVL_ASM_DIR, SnowSpray_Create);
#endif

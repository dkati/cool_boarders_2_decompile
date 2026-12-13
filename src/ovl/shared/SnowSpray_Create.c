extern CVECTOR g_SprayColour;

#ifdef NON_MATCHING
/* A new list of n entries (header and entries in one block), and the colour */
void *SnowSpray_Create(s32 n, CVECTOR *c) {
    SnowSpray *l = Heap_Alloc(n * sizeof(SnowPuff) + sizeof(SnowSpray));
    s32 i;

    l->items = (SnowPuff *)(l + 1);
    l->count = n;
    l->newest = 0;
    l->z = 0;
    l->x = 0;
    l->kind = 1;
    if (c == NULL) {
        g_SprayColour.b = 0x7F;
        g_SprayColour.g = 0x7F;
        g_SprayColour.r = 0x7F;
    } else {
        g_SprayColour = *c;
    }
    for (i = 0; i < l->count; i++) {
        *(s32 *)&l->items[i].z = 0;
        l->items[i].y = 0;
        l->items[i].x = 0;
        l->items[i].dz = 0;
        l->items[i].dx = 0;
        l->items[i].size = 0;
    }
    return l;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, SnowSpray_Create);
#endif

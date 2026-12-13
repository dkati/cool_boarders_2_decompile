/* for: bp comb free sbc1 sbc2 tm vs */
extern void *Heap_Alloc(u32 size);
extern SceneObject *g_CourseObjects;
extern Coord2 *g_CourseCoords;
#if OVL_RIDER == 0
#define PARTS_A g_PieceModels
#define PARTS_B g_CourseHead
#else
#define PARTS_A g_PieceModels2
#define PARTS_B g_CourseHead2
#endif
extern u8 *PARTS_A, *PARTS_B;
#if defined(OVL_FREE) || defined(OVL_VS)
extern u8 *g_RiderModel;
extern u8 *g_RiderModel2nd;
extern u8 *g_RiderModelCopy;
extern u8 *g_RiderModelCopy2nd;
#endif

#ifdef OVL_TM
/* TM has its 13 sets of parts in its own data */
s32 Course_AllocParts(void) {
    return -1;
}
#elif defined(NON_MATCHING)
/* Room for the moving course parts: 16 bytes for each of one kind, 80 for
   each of the other. Returns 0 if there is none left. FREE and VS also keep
   a copy of both rider models for the second player. */
s32 Course_AllocParts(void) {
    u32 n = *(u16 *)(PARTS_B + 4);

    g_CourseObjects = Heap_Alloc(*(s32 *)(PARTS_A + 8) * sizeof(SceneObject));
    if (g_CourseObjects == NULL) {
        return 0;
    }
    g_CourseCoords = Heap_Alloc(n * sizeof(Coord2));
#if defined(OVL_FREE) || defined(OVL_VS)
    if (g_CourseCoords == NULL) {
        return 0;
    }
    g_RiderModelCopy = Heap_Alloc(0xABE0);
    g_RiderModelCopy2nd = Heap_Alloc(0xABE0);
    memcpy(g_RiderModelCopy, g_RiderModel, 0xABE0);
    memcpy(g_RiderModelCopy2nd, g_RiderModel2nd, 0xABE0);
    return -1;
#else
    return g_CourseCoords != NULL ? -1 : 0;
#endif
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Course_AllocParts);
#endif
#undef PARTS_A
#undef PARTS_B

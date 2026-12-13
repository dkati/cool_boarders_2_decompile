extern void *Heap_Alloc(u32 size);
extern SceneObject *g_CourseObjects;
extern Coord2 *g_CourseCoords;

#ifdef NON_MATCHING
/* Course_AllocParts for this overlay: room for the moving course parts */
s32 Course_AllocParts2(void) {
    u32 n = *(u16 *)(g_CourseHead2 + 4);

    g_CourseObjects = Heap_Alloc(*(s32 *)(g_PieceModels2 + 8) * sizeof(SceneObject));
    if (g_CourseObjects == NULL) {
        return 0;
    }
    g_CourseCoords = Heap_Alloc(n * sizeof(Coord2));
    return g_CourseCoords != NULL ? -1 : 0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Course_AllocParts2);
#endif

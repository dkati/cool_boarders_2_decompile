/* for: bp comb hp omt sbc1 sbc2 */
extern SceneObject *g_CourseObjects;
extern Coord2 *g_CourseCoords;
extern s32 Heap_Free(void *ptr);

#ifdef NON_MATCHING
/* Free the moving course parts (Course_AllocParts2) */
void Course_FreeParts(void) {
    Heap_Free(g_CourseObjects);
    Heap_Free(g_CourseCoords);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Course_FreeParts);
#endif

/* for: free vs */
extern SceneObject *g_CourseObjects;
extern Coord2 *g_CourseCoords;
extern u8 *g_RiderModelCopy;
extern u8 *g_RiderModelCopy2nd;
extern s32 Heap_Free(void *ptr);

/* Free the moving course parts and the second rider's models
   (Course_AllocParts) */
void Course_FreePartsAndCopies(void) {
    Heap_Free(g_CourseObjects);
    Heap_Free(g_CourseCoords);
    Heap_Free(g_RiderModelCopy);
    Heap_Free(g_RiderModelCopy2nd);
}

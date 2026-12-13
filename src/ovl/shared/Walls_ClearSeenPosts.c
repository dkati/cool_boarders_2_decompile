extern s32 g_SeenPostCount;   /* count */
extern s32 g_LastSeenPost[]; /* the last of 64 entries */

#ifdef NON_MATCHING
void Walls_ClearSeenPosts(void) {
    s32 i;

    g_SeenPostCount = 0;
    for (i = 63; i >= 0; i--) {
        (g_LastSeenPost - 63)[i] = -1;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Walls_ClearSeenPosts);
#endif

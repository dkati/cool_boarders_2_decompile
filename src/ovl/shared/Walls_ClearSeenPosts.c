extern s32 g_SeenPostCount;   /* count */

#if defined(OVL_OMT) || defined(OVL_SBC1) || defined(OVL_TM)
#define WH_SEEN g_SeenPosts2
#else
#define WH_SEEN g_SeenPosts
#endif
extern s32 WH_SEEN[64];

#ifdef NON_MATCHING
void Walls_ClearSeenPosts(void) {
    s32 i;

    g_SeenPostCount = 0;
    for (i = 63; i >= 0; i--) {
        WH_SEEN[i] = -1;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Walls_ClearSeenPosts);
#endif
#undef WH_SEEN

typedef struct {
    s32 key;
    s32 d[4];
} S8006D400; /* 0x14 */
extern s32 g_RailLengths[];
extern s32 Rail_PointBeside();

#ifdef NON_MATCHING
/* Find the segment [e[i].key, e[i+1].key] that holds v and passes the test */
s32 Rail_FindPart(void *unused, S8006D400 *e, s32 *pos, s32 idx, s32 v) {
    s32 r = -1;
    s32 i;

    for (i = 0; i < g_RailLengths[idx] - 1; i++) {
        r = 0;
        if (v >= e[i].key && e[i + 1].key >= v) {
            r = Rail_PointBeside(e[i].d, e[i + 1].d, pos, NULL);
            if (r != 0) {
                return i;
            }
        }
    }
    if (r == 0) {
        return -1;
    }
    return i;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rail_FindPart);
#endif

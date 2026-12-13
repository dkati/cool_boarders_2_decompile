/* for: vs */
extern u32 *Checkpoint_DrawGap();

#ifdef NON_MATCHING
/* The time between the two riders at a checkpoint, in a small view, while *t counts */
u32 *Checkpoint_DrawSmallGap(u32 *ot, u32 *prim, s32 stacked, s32 *t, s32 hold, s32 gap) {
    if (*t >= 0) {
        prim = Checkpoint_DrawGap(ot, prim, 0, stacked != 0 ? -0x10 : -0x30, gap);
        if (*t >= 0x29) {
            *t = -1;
        } else if (hold == 0) {
            ++*t;
        }
    }
    return prim;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Checkpoint_DrawSmallGap);
#endif

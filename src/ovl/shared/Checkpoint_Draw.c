typedef struct {
    s16 v[5];
} CheckpointCell;
extern CheckpointCell g_CheckpointWord;
extern s16 g_WordSlantSteps[11];
extern u32 *Sprite_DrawSlanted();
extern u32 *Checkpoint_DrawGap();

#ifdef NON_MATCHING
/* A sign that slides in, waits and slides out while *t counts (flags bit 0),
   plus a second picture (bit 1) */
u32 *Checkpoint_Draw(u32 *ot, u32 *p, s32 flags, s32 *t, s32 paused, s32 a5) {
    CheckpointCell cell = g_CheckpointWord;
    s32 k;

    if (*t >= 0) {
        if (flags & 1) {
            k = *t;
            if (k < 5) {
                p = Sprite_DrawSlanted(ot, p, 6, (5 - k) * 0xDF / 5 - 0x3F, -0x40, &cell);
            } else if (k < 16) {
                p = Sprite_DrawSlanted(ot, p, g_WordSlantSteps[k - 5], -0x3F, -0x40, &cell);
            } else if (k < 36) {
                p = Sprite_DrawSlanted(ot, p, 0, -0x3F, -0x40, &cell);
            } else if (k < 41) {
                p = Sprite_DrawSlanted(ot, p, 6, -(k - 36) * 0xDF / 5 - 0x3F, -0x40, &cell);
            } else {
                *t = -1;
            }
        } else if (*t >= 41) {
            *t = -1;
        }
        if (flags & 2) {
            if (*t < 0) {
                return p;
            }
            p = Checkpoint_DrawGap(ot, p, 0, -0x4C, a5);
        }
        if (*t >= 0 && paused == 0) {
            (*t)++;
        }
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Checkpoint_Draw);
#endif

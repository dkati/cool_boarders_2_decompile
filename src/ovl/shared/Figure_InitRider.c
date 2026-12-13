/* for: free vs */
extern void Figure_Init();
extern void Model_ScaleColours();

#ifdef NON_MATCHING
/* Set up the figure of rider i (its own model each); in a race against the
   clock make its colours darker */
void Figure_InitRider(Rider *r, s32 i, s32 alt) {
    Figure *o = &r->figure;
#ifndef OVL_VS
    u8 *part;
    s32 n;
#endif

    Figure_Init(o, &r->boardCoord, i == 0 ? 2 : 3, alt);
#ifndef OVL_VS
    for (n = 0; n < 32; n++) {
        part = (u8 *)o->items + n * 0x18;
        if (*(s32 *)(part + 8) != 0) {
            Model_ScaleColours(part, 0x999);
        }
    }
#endif
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Figure_InitRider);
#endif

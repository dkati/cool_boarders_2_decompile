extern void Figure_Init();
extern void Model_ScaleColours();

#ifdef NON_MATCHING
/* Set up the figure of rider i (its own model each) and make its parts
   a little smaller */
void Figure_InitRider(u8 *r, s32 i, s32 alt) {
    S80065428 *o = (S80065428 *)(r + RIDER_FIGURE);
    u8 *part;
    s32 n;

    Figure_Init(o, (s32)(r + RIDER_BOARD_COORD), i == 0 ? 2 : 3, alt);
    for (n = 0; n < 32; n++) {
        part = (u8 *)o->items + n * 0x18;
        if (*(s32 *)(part + 8) != 0) {
            Model_ScaleColours(part, 0x999);
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Figure_InitRider);
#endif

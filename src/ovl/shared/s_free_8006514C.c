extern void s_comb_80065278();
extern void func_800651EC();

#ifdef NON_MATCHING
/* Set up the figure of rider i (its own model each) and make its parts
   a little smaller */
void s_free_8006514C(u8 *r, s32 i, s32 alt) {
    S80065428 *o = (S80065428 *)(r + 0x1E4);
    u8 *part;
    s32 n;

    s_comb_80065278(o, (s32)(r + 0xC60), i == 0 ? 2 : 3, alt);
    for (n = 0; n < 32; n++) {
        part = (u8 *)o->items + n * 0x18;
        if (*(s32 *)(part + 8) != 0) {
            func_800651EC(part, 0x999);
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_free_8006514C);
#endif

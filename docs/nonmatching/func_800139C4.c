/* func_800139C4 - mirror two 4096-byte rows (swap bytes end to end).
 * NEAR MATCH: same 23 instructions and order; only registers differ (the original
 * puts the left pointer in a0 and j in a1; GCC picks v1 / a2). Tried 20+ forms:
 * declaration orders, pointer arithmetic styles, index vs pointer, j++ placement.
 * The sibling func_80013A20 (nibble-swapped mirror) has the same problem. */
void func_800139C4(u8 *buf) {
    s32 i, j;
    u8 *a, *b;
    u8 t;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 0x800; ) {
            a = &buf[(i << 12) + j];
            j++;
            b = &buf[(i + 1) * 0x1000 - j];
            t = *a;
            *a = *b;
            *b = t;
        }
    }
}

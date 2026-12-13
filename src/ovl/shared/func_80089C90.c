/* for: tm */
extern void *Draw_TexturePage();

#ifdef NON_MATCHING
/* Draw a see-through 16x16 cell at (row, col) of the name column: TM's
   version of func_8001DD60, whose rows are further apart */
DR_TPAGE *func_80089C90(u_long *ot, TILE_16 *tile, s32 row, s32 col, u8 *rgb) {
    setlen(tile, 2);
    setcode(tile, 0x78);
    setXY0(tile, col * 16 + 0xED, row * 28 + 0x55);
    setRGB0(tile, rgb[0], rgb[1], rgb[2]);
    setSemiTrans(tile, 1);
    addPrim(ot, tile);
    return Draw_TexturePage(ot, (DR_TPAGE *)(tile + 1), 0x20);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80089C90);
#endif

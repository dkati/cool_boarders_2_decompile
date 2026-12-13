/* Allocate the three blocks freed by Hud_FreeDigits. -1 = ok, 0 = no memory */
s32 Hud_AllocDigits(void) {
    if ((g_DigitSprites = Heap_Alloc(0xB4)) == NULL) {
        return 0;
    }
    if ((g_DigitModes = Heap_Alloc(0x6C)) == NULL) {
        return 0;
    }
    if ((g_DigitSizes = Heap_Alloc(0x24)) == NULL) {
        return 0;
    }
    return -1;
}

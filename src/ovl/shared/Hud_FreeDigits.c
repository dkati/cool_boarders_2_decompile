
void Hud_FreeDigits(void) {
    Heap_Free(g_DigitSprites);
    Heap_Free(g_DigitModes);
    Heap_Free(g_DigitSizes);
}

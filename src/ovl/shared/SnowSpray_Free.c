/* Free a heap block (the pointer arrives in a0) */
void SnowSpray_Free(void *p) {
    Heap_Free(p);
}

extern void *g_Snowflakes;

void Snowfall_Free(void) {
    Heap_Free(g_Snowflakes);
}

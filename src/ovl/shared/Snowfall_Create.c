typedef struct {
    s16 x, y, z;
    s16 pad6;
    s32 last; /* where it was on the screen: x, y */
} Snowflake; /* 0xC */
extern s32 g_SnowflakeCount;
extern void *g_Snowflakes;

/* Falling snow: n flakes at random places */
void Snowfall_Create(s32 n) {
    s32 i;

    g_SnowflakeCount = n;
    g_Snowflakes = Heap_Alloc(n * 0xC);
    for (i = 0; i < n; i++) {
        ((Snowflake *)g_Snowflakes)[i].x = rand() * 2;
        ((Snowflake *)g_Snowflakes)[i].y = rand() * 2;
        ((Snowflake *)g_Snowflakes)[i].z = rand() * 2;
        ((Snowflake *)g_Snowflakes)[i].last = 0x7FFF7FFF;
    }
}

extern u32 g_TimeLimit;

/* mode 0: set the counter, mode 1: add to it (stops at the largest value).
   Returns the counter. */
u32 s_comb_8005B968(u32 n, s32 mode) {
    switch (mode) {
    case 0:
        g_TimeLimit = n;
        break;
    case 1:
        if (g_TimeLimit < ~n) {
            g_TimeLimit += n;
        }
        break;
    }
    return g_TimeLimit;
}

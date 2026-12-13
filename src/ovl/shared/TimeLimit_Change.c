extern u32 g_TimeLimit;

/* The time limit. mode 0: set it, mode 1: add to it (stops at the largest value).
   Returns it. */
u32 TimeLimit_Change(u32 n, s32 mode) {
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

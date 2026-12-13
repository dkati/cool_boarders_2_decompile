extern ShContest *g_Contest;

/* Clear the 8 entries of the table at g_Contest */
void Contest_Clear(void) {
    s32 i;
    s32 j;

    g_Contest->round = 0;
    g_Contest->run = 0;
    for (i = 0; i < 8; i++) {
        g_Contest->e[i].board = 0;
        for (j = 0; j < 2; j++) {
            g_Contest->e[i].score[j] = -1;
            g_Contest->e[i].s[j].line1 = 0;
            g_Contest->e[i].s[j].line2 = 0;
        }
        g_Contest->e[i].points = 0;
        g_Contest->e[i].sum = 0;
        for (j = 9; j >= 0; j--) {
            g_Contest->e[i].places[j] = -1;
        }
    }
}

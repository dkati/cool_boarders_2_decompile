typedef struct {
    u32 value;
    u8 name[4];
    u8 board;
    u8 kind;
    u8 pad[2];
} S8008BAC8_E;                 /* one ranking entry (12 bytes) */
typedef struct {
    s32 vals[3];      /* the run: time, two trick scores */
    s32 rank[3];      /* place made in each table, -1: none */
    s32 isnew[3];     /* new best split time */
    s32 newtotal;     /* new best total */
    u8 *names[2];
    s32 before[3];    /* first places per table before the run */
    s32 after[3];
} S8008BAC8_R;                 /* passed on to the screens that follow */
extern u8 g_CourseRecords[];        /* records: 0xC0 bytes per course */
extern u16 g_SetupOwnTimes[2];      /* courses with a 1st place, per table */
extern u16 g_SetupOwnTotals;
extern u16 g_SetupRidersOpen;         /* unlocked extras */
extern u16 g_SetupSignBoards;         /* bonus boards already given */
extern s32 g_SaveNeeded;         /* save data changed */
extern s16 g_SetupMirrorMode;
extern s16 g_SetupNoRecords;
extern u8 sd_comb_800A5B08[];  /* last entered name */
extern char sd_comb_80099B5C[]; /* name-entry screen file */
extern char sd_comb_80099B70[]; /* bonus screen file */
extern s32 Records_FindTimePlace();
extern s32 Records_FindPointsPlace();
extern s32 File_Load(char *name, void **out, s32 high);
extern void Sound_PlayPhraseOn();
extern void Music_Play();
extern void Music_Stop();
extern s32 Bits_Count();
extern void RunName_Enter();
extern s32 AfterRun_Menu();
extern u32 BoardPanel_Run(s32 kind, s32 a1);

#ifdef NON_MATCHING
/* End of a single-player run on course `who`: put the run into the three
   ranking tables (best time and the two trick-score tables, vals[3]) and
   the best-total record with the two rider names; if any ranking was
   made, run the name entry and copy the name to the other new entries.
   Count first places to give the bonus boards (4 -> 5 first places in a
   table) and the all-tables extra (10 each). Then show the after-run
   menu and return its choice. */
s32 Run_EnterRecords(s32 who, u8 board, u8 kind, s32 v0, s32 v1, s32 v2, u32 *times, u32 total,
                    u8 *name0, u8 *name1) {
    u8 *rec = g_CourseRecords + who * 0xC0;
    S8008BAC8_E *tbl[3];
    S8008BAC8_R r;
    void *file = NULL, *bonus = NULL;
    s32 first, i, j, k, live;
    s32 got = -1, t = 0;
    u8 *d;
    S8008BAC8_E *e;

    sd_comb_800A5B08[3] = ' ';
    sd_comb_800A5B08[2] = ' ';
    sd_comb_800A5B08[1] = ' ';
    sd_comb_800A5B08[0] = ' ';
    r.vals[0] = v0;
    r.vals[1] = v1;
    r.vals[2] = v2;
    if (g_SetupMirrorMode == 0 && g_SetupNoRecords == 0) {
        tbl[0] = (S8008BAC8_E *)(rec + 0xC);
        tbl[1] = (S8008BAC8_E *)(rec + 0x30);
        tbl[2] = (S8008BAC8_E *)(rec + 0x54);
        r.names[0] = name0;
        r.names[1] = name1;
        r.before[0] = Bits_Count(g_SetupOwnTimes[0]);
        r.before[1] = Bits_Count(g_SetupOwnTimes[1]);
        r.before[2] = Bits_Count(g_SetupOwnTotals);
        r.rank[0] = Records_FindTimePlace(tbl[0], v0);
        r.rank[1] = Records_FindPointsPlace(tbl[1], v1);
        r.rank[2] = Records_FindPointsPlace(tbl[2], v2);
        if (r.rank[0] >= 0) {
            first = 0;
        } else if (r.rank[1] >= 0) {
            first = 1;
        } else {
            first = r.rank[2] >= 0 ? 2 : -1;
        }
        if (r.rank[0] == 0) {
            g_SetupOwnTimes[0] |= 1 << who;
        }
        if (r.rank[1] == 0) {
            g_SetupOwnTimes[1] |= 1 << who;
        }
        if (r.rank[2] == 0) {
            g_SetupOwnTotals |= 1 << who;
        }
        for (k = 0; k < 3; k++) {
            if (times[k] < ((u32 *)rec)[k]) {
                ((u32 *)rec)[k] = times[k];
                r.isnew[k] = 1;
                g_SaveNeeded = 1;
            } else {
                r.isnew[k] = 0;
            }
        }
        if (*(u32 *)(rec + 0x78) < total) {
            g_SaveNeeded = 1;
            *(u32 *)(rec + 0x78) = total;
            for (k = 0, d = rec + 0x7C; k < 2; k++, d += 0x22) {
                live = 1;
                for (j = 0; j < 0x22; j++) {
                    if (live) {
                        d[j] = r.names[k][j];
                        if (d[j] == 0) {
                            live = 0;
                        }
                    } else {
                        d[j] = 0;
                    }
                }
            }
            r.newtotal = 1;
        } else {
            r.newtotal = 0;
        }
    } else {
        first = -1;
        r.rank[0] = r.rank[1] = r.rank[2] = -1;
        r.isnew[0] = r.isnew[1] = r.isnew[2] = 0;
        r.newtotal = 0;
    }
    if (first >= 0) {
        g_SaveNeeded = 1;
        for (k = 0; k < 3; k++) {
            if (r.rank[k] < 0) {
                continue;
            }
            for (j = 2; j > r.rank[k]; j--) {
                tbl[k][j] = tbl[k][j - 1];
            }
            e = &tbl[k][r.rank[k]];
            e->value = r.vals[k];
            *(u32 *)e->name = 0x40404040;
            e->board = board;
            e->kind = kind;
        }
        File_Load(sd_comb_80099B5C, &file, 0);
        File_Load(sd_comb_80099B70, &bonus, 0);
        Music_Play(0x12, 2);
        Sound_PlayPhraseOn(0x20000, 0x17);
        e = &tbl[first][r.rank[first]];
        RunName_Enter(file, e->name, first, who, &r);
        *(u32 *)sd_comb_800A5B08 = *(u32 *)e->name;
        Heap_Free(file);
        for (k = first + 1; k < 3; k++) {
            if (r.rank[k] >= 0) {
                *(u32 *)tbl[k][r.rank[k]].name = *(u32 *)e->name;
            }
        }
        CourseRecords_Run(1, who, first, (s32)&r);
        r.after[0] = Bits_Count(g_SetupOwnTimes[0]);
        r.after[1] = Bits_Count(g_SetupOwnTimes[1]);
        r.after[2] = Bits_Count(g_SetupOwnTotals);
        if (!(g_SetupSignBoards & 1) && r.before[1] == 4 && r.after[1] == 5) {
            g_SetupSignBoards |= 1;
            got = 0;
            t = BoardPanel_Run(0, (s32)bonus);
            g_SaveNeeded = 1;
        }
        if (!(g_SetupSignBoards & 2) && r.before[2] == 4 && r.after[2] == 5) {
            got = 1;
            g_SetupSignBoards |= 2;
            t = BoardPanel_Run(1, (s32)bonus);
            g_SaveNeeded = 1;
        }
        if (!(g_SetupSignBoards & 4) && r.before[0] == 4 && r.after[0] == 5) {
            got = 2;
            g_SetupSignBoards |= 4;
            t = BoardPanel_Run(2, (s32)bonus);
            g_SaveNeeded = 1;
        }
        if (!(g_SetupRidersOpen & 0x40) && r.after[0] == 10 && r.after[1] == 10 && r.after[2] == 10) {
            g_SetupRidersOpen |= 0x40;
            g_SaveNeeded = 1;
        }
    } else {
        Music_Play(0x12, 2);
        CourseRecords_Run(0, who, 0, (s32)&r);
    }
    k = AfterRun_Menu(got, bonus, t, who, &r);
    if (bonus != NULL) {
        Heap_Free(bonus);
    }
    Music_Stop();
    return k;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Run_EnterRecords);
#endif

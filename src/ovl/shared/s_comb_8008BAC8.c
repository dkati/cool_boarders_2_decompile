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
extern u8 D_80057664[];        /* records: 0xC0 bytes per course */
extern u16 D_80057108[2];      /* courses with a 1st place, per table */
extern u16 D_8005710C;
extern u16 D_80057100;         /* unlocked extras */
extern u16 D_80057102;         /* bonus boards already given */
extern s32 D_80047D14;         /* save data changed */
extern s16 D_800570EE;
extern s16 D_800570F0;
extern u8 sd_comb_800A5B08[];  /* last entered name */
extern char sd_comb_80099B5C[]; /* name-entry screen file */
extern char sd_comb_80099B70[]; /* bonus screen file */
extern s32 func_8001DA98();
extern s32 func_8001DAD4();
extern s32 func_8001E968(char *name, void **out, s32 high);
extern void func_80015E18();
extern void func_80017074();
extern void func_8001728C();
extern s32 s_comb_8008C264();
extern void s_comb_8008C29C();
extern s32 s_comb_8008CEDC();
extern u32 s_comb_8008FE70(s32 kind, s32 a1);

#ifdef NON_MATCHING
/* End of a single-player run on course `who`: put the run into the three
   ranking tables (best time and the two trick-score tables, vals[3]) and
   the best-total record with the two rider names; if any ranking was
   made, run the name entry and copy the name to the other new entries.
   Count first places to give the bonus boards (4 -> 5 first places in a
   table) and the all-tables extra (10 each). Then show the after-run
   menu and return its choice. */
s32 s_comb_8008BAC8(s32 who, u8 board, u8 kind, s32 v0, s32 v1, s32 v2, u32 *times, u32 total,
                    u8 *name0, u8 *name1) {
    u8 *rec = D_80057664 + who * 0xC0;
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
    if (D_800570EE == 0 && D_800570F0 == 0) {
        tbl[0] = (S8008BAC8_E *)(rec + 0xC);
        tbl[1] = (S8008BAC8_E *)(rec + 0x30);
        tbl[2] = (S8008BAC8_E *)(rec + 0x54);
        r.names[0] = name0;
        r.names[1] = name1;
        r.before[0] = s_comb_8008C264(D_80057108[0]);
        r.before[1] = s_comb_8008C264(D_80057108[1]);
        r.before[2] = s_comb_8008C264(D_8005710C);
        r.rank[0] = func_8001DA98(tbl[0], v0);
        r.rank[1] = func_8001DAD4(tbl[1], v1);
        r.rank[2] = func_8001DAD4(tbl[2], v2);
        if (r.rank[0] >= 0) {
            first = 0;
        } else if (r.rank[1] >= 0) {
            first = 1;
        } else {
            first = r.rank[2] >= 0 ? 2 : -1;
        }
        if (r.rank[0] == 0) {
            D_80057108[0] |= 1 << who;
        }
        if (r.rank[1] == 0) {
            D_80057108[1] |= 1 << who;
        }
        if (r.rank[2] == 0) {
            D_8005710C |= 1 << who;
        }
        for (k = 0; k < 3; k++) {
            if (times[k] < ((u32 *)rec)[k]) {
                ((u32 *)rec)[k] = times[k];
                r.isnew[k] = 1;
                D_80047D14 = 1;
            } else {
                r.isnew[k] = 0;
            }
        }
        if (*(u32 *)(rec + 0x78) < total) {
            D_80047D14 = 1;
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
        D_80047D14 = 1;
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
        func_8001E968(sd_comb_80099B5C, &file, 0);
        func_8001E968(sd_comb_80099B70, &bonus, 0);
        func_80017074(0x12, 2);
        func_80015E18(0x20000, 0x17);
        e = &tbl[first][r.rank[first]];
        s_comb_8008C29C(file, e->name, first, who, &r);
        *(u32 *)sd_comb_800A5B08 = *(u32 *)e->name;
        func_8001F378(file);
        for (k = first + 1; k < 3; k++) {
            if (r.rank[k] >= 0) {
                *(u32 *)tbl[k][r.rank[k]].name = *(u32 *)e->name;
            }
        }
        s_comb_80089504(1, who, first, (s32)&r);
        r.after[0] = s_comb_8008C264(D_80057108[0]);
        r.after[1] = s_comb_8008C264(D_80057108[1]);
        r.after[2] = s_comb_8008C264(D_8005710C);
        if (!(D_80057102 & 1) && r.before[1] == 4 && r.after[1] == 5) {
            D_80057102 |= 1;
            got = 0;
            t = s_comb_8008FE70(0, (s32)bonus);
            D_80047D14 = 1;
        }
        if (!(D_80057102 & 2) && r.before[2] == 4 && r.after[2] == 5) {
            got = 1;
            D_80057102 |= 2;
            t = s_comb_8008FE70(1, (s32)bonus);
            D_80047D14 = 1;
        }
        if (!(D_80057102 & 4) && r.before[0] == 4 && r.after[0] == 5) {
            got = 2;
            D_80057102 |= 4;
            t = s_comb_8008FE70(2, (s32)bonus);
            D_80047D14 = 1;
        }
        if (!(D_80057100 & 0x40) && r.after[0] == 10 && r.after[1] == 10 && r.after[2] == 10) {
            D_80057100 |= 0x40;
            D_80047D14 = 1;
        }
    } else {
        func_80017074(0x12, 2);
        s_comb_80089504(0, who, 0, (s32)&r);
    }
    k = s_comb_8008CEDC(got, bonus, t, who, &r);
    if (bonus != NULL) {
        func_8001F378(bonus);
    }
    func_8001728C();
    return k;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8008BAC8);
#endif

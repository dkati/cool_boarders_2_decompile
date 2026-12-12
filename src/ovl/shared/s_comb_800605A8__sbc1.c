extern S8005FBB0 *sd_sbc1_80090BFC;
extern char D_8008A748[7];  /* the name shown for no trick */
extern char D_8008A750[];   /* between the two parts of a name */
extern char D_8008A754[];   /* "" */
extern s32 D_8008E620[8];   /* riders in order of placing */
extern s32 D_8008E640[];    /* per rider */
extern s32 s_comb_8006B920(u8 *t, char *s, s32 part);
extern char *strcat();
extern char *strcpy();
extern void func_80017074();
extern void func_8005F5C8();
extern void s_comb_80086EF8();
extern void s_comb_80087080();
extern void s_comb_800871EC();

#ifdef NON_MATCHING
/* End of a run of the contest: write the rider's score and trick into the
   table, rank the riders and show the results. Returns 2 after the first
   run (a second follows), 1 after the second, when points are given. */
s32 s_comb_800605A8(u8 *r) {
    S8005FBB0 *t = sd_sbc1_80090BFC;
    s32 who = sd_comb_800A5D5C->unk0;
    s32 run = t->unk4;
    u8 *trick = *(u8 **)(r + RO(0x850));
    s32 score = *(s32 *)(trick + 0x14);
    char name[2][0x40];
    s32 len[2];
    s32 i;

    for (i = 0; i < 2; i++) {
        (&t->e[who].s[run].unk0)[i * 0x22] = 0;
        len[i] = s_comb_8006B920(trick, name[i], i);
    }
    if (len[0] + len[1] == 0 || score == 0) {
        for (i = 0; i < 7; i++) {
            name[0][i] = D_8008A748[i];
        }
    } else if (len[0] + len[1] + 2 < 0x23) { /* fits on one line */
        if (name[0][0] != 0) {
            strcat(name[0], D_8008A750);
        }
        if (name[1][0] != 0) {
            strcat(name[0], name[1]);
            name[1][0] = D_8008A754[0];
        }
    }
    for (i = 0; i < 2; i++) {
        strcpy((char *)&t->e[who].s[run].unk0 + i * 0x22, name[i]);
    }
    func_80017074(0x12, 2);
    t->e[who].unk2[run] = score;
    func_8005F5C8(0);
    s_comb_80086EF8(run == 0 ? 1 : 2, D_8008E620, t);
    s_comb_80087080(t, D_8008E620);
    s_comb_800871EC(run == 0 ? 4 : 6, t, D_8008E620, who);
    if (run == 0) {
        t->unk4++;
        return 2;
    }
    for (i = 0; i < 8; i++) {
        t->e[D_8008E620[i]].unk90 = t->e[D_8008E620[i]].unk8E * 10;
    }
    t->pad8 = D_8008E640[who];
    return 1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_800605A8);
#endif

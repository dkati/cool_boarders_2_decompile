/* for: free hp omt */
#define W(o) (*(s32 *)(r + (o)))
#ifdef OVL_HP
#define TRICKS 0x31
extern s32 func_8006A41C();
#else
#define TRICKS 6
#endif
extern s32 sd_comb_8009A39C[]; /* time to beat per course */
extern s32 s_comb_8006B920(u8 *t, char *s, s32 part);
#ifdef OVL_FREE
extern s32 s_comb_8008BAC8(s32 who, u8 board, u8 kind, s32 v0, s32 v1, s32 v2, u32 *times, u32 total,
                           u8 *name0, u8 *name1);
#else
extern s32 s_comb_8008BAC8();
#endif

#ifdef NON_MATCHING
/* End of a finished run: add up the trick scores and find the best trick
   and its name, put the run into the records and show the menu after it;
   1 = again, 2 = the first choice, 0 = leave. Only FREE passes the total
   and the split times on. */
s32 s_comb_800605A8(u8 *r) {
    u8 *trick = *(u8 **)(r + RO(0x850));
    char name[2][0x40];
    s32 split[3];
    u32 best = 0, sum = 0;
    s32 which = 0;
    s32 time = W(RO(0xE1C));
    s32 total, i, v;

    for (i = 0; i < TRICKS; i++) {
        u32 pts = *(u32 *)(trick + i * 0x34 + 0x14);

        sum += pts;
        if (best < pts) {
            which = i;
            best = pts;
        }
    }
    for (i = 0; i < 2; i++) {
        s_comb_8006B920(trick + which * 0x34, name[i], i);
    }
    total = sum + 2500 + (sd_comb_8009A39C[sd_comb_800A5D5C->unk14] - time) / 20;
    if (*(s16 *)(r + RO(0xCD6)) != 0) {
        total -= *(s16 *)(r + RO(0xCD6)) * 10; /* falls */
    } else {
        total += 500;
    }
    for (i = 0; i < 3; i++) {
        split[i] = W(RO(0xE14) + i * 4) - W(RO(0xE10) + i * 4);
    }
#if defined(OVL_FREE)
    if (total < 0) {
        total = 0;
    }
    v = s_comb_8008BAC8(sd_comb_800A5D5C->unk14, sd_comb_800A5D5C->unk0, sd_comb_800A5D5C->unk2, time, sum, total,
                        (u32 *)split, best, (u8 *)name[0], (u8 *)name[1]);
#elif defined(OVL_HP)
    v = s_comb_8008BAC8(sd_comb_800A5D5C->unk0, sd_comb_800A5D5C->unk2, func_8006A41C(), best, name[0], name[1]);
#else
    v = s_comb_8008BAC8(sd_comb_800A5D5C->unk14, sd_comb_800A5D5C->unk0, sd_comb_800A5D5C->unk2, best, name[0],
                        name[1]);
#endif
    return v >= 3 || v < 0 ? 0 : v == 0 ? 2 : 1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_800605A8);
#endif
#undef W
#undef TRICKS

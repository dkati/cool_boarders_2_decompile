extern s32 sd_comb_8009A39C[]; /* time to beat per course */
extern s32 sd_comb_8009FF90;   /* kind of game */
extern s32 sd_comb_8009FF94;
extern void func_8001E468();

#ifdef NON_MATCHING
/* End of a race of two: who won? `out` 1: the first rider gave up, 2: the
   second; 0: by the kind of game: who reached the goal (0, 1), by the
   trick points if both did (2), or by the total of tricks, time and falls.
   Places go to 0x491C, the winner to sd_comb_8009FF94 (-1: a draw). */
void s_comb_80060328(u8 *a, u8 *b, s32 out) {
    s32 doneA = *(s16 *)(a + 0xCD2), doneB = *(s16 *)(b + 0xCD2);
    s32 tricksA = 0, tricksB = 0;
    s32 totalA, totalB, i;
    s32 placeA = 1, placeB = 1;
    s32 goal = sd_comb_8009A39C[sd_comb_800A5D5C->unk14];

    for (i = 0; i < *(s16 *)(a + 0x888); i++) {
        tricksA += *(s32 *)(*(u8 **)(a + 0x850) + i * 0x34 + 0x14);
        tricksB += *(s32 *)(*(u8 **)(b + 0x850) + i * 0x34 + 0x14);
    }
    totalA = tricksA + 2500 + (goal - (*(s32 *)(a + 0xE1C) - *(s32 *)(a + 0xE10))) / 20;
    totalA += *(s16 *)(a + 0xCD6) != 0 ? -*(s16 *)(a + 0xCD6) * 10 : 500;
    if (totalA < 0) {
        totalA = 0;
    }
    totalB = tricksB + 2500 + (goal - (*(s32 *)(b + 0xE1C) - *(s32 *)(b + 0xE10))) / 20;
    totalB += *(s16 *)(b + 0xCD6) != 0 ? -*(s16 *)(b + 0xCD6) * 10 : 500;
    if (totalB < 0) {
        totalB = 0;
    }
    switch (out) {
    case 0:
        if (sd_comb_8009FF90 == 2) {
            if (doneA == 0) {
                placeA = 2;
            } else if (doneB == 0 || tricksB < tricksA) {
                placeB = 2;
            } else if (tricksB != tricksA) {
                placeA = 2;
            }
        } else if (sd_comb_8009FF90 == 0 || sd_comb_8009FF90 == 1) {
            if (doneA == 0) {
                placeA = 2;
            } else if (doneB == 0) {
                placeB = 2;
            }
        } else if (totalB < totalA) {
            placeB = 2;
        } else if (totalB != totalA) {
            placeA = 2;
        }
        break;
    case 1:
        placeA = 2;
        break;
    case 2:
        placeB = 2;
        break;
    }
    *(s16 *)(a + 0x491C) = placeA;
    *(s16 *)(*(u8 **)(a + 0x4920) + 0x58) = placeA;
    *(s16 *)(b + 0x491C) = placeB;
    *(s16 *)(*(u8 **)(b + 0x4920) + 0x58) = placeB;
    sd_comb_8009FF94 = placeA == placeB ? -1 : placeA == 1 ? 0 : 1;
    func_8001E468(sd_comb_800A5D5C->unk18 != 3, sd_comb_8009FF90, sd_comb_8009FF94);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80060328);
#endif

#define H(o) (*(s16 *)((u8 *)p + (o)))
#define W(o) (*(s32 *)((u8 *)p + (o)))
typedef struct {
    s32 w[0x3BF4 / 4];
} S80074DB4_R;
extern s32 g_Mirrored;
extern void s_comb_80074F6C();
extern void bzero();

#ifdef NON_MATCHING
/* Clear the rider's run record (0x3BF4 bytes at RIDER_RECORD) for pad buttons
   a1, then take the saved record if it is for this course and mode */
void RunRecord_Start(void *p, u16 *a1, u8 *save) {
    u8 *buf = (u8 *)p + RIDER_RECORD;
    s16 course = g_Race->course;
    s32 *part = (s32 *)sd_comb_800A5AE0;
    s32 i;
    s32 j;

    W(RIDER_FRAMES) = 0;
    W(RIDER_TIME) = 0;
    bzero(buf, 0x3BF4);
    W(RIDER_RECORD) = 0;
    *((u8 *)p + RIDER_RECORD + 0x8) = g_Mirrored;
    *((u8 *)p + RIDER_RECORD + 0x9) = course;
    H(RIDER_RECORD + 0xA) = a1[0];
    H(RIDER_FINISH) = 0;
    H(RIDER_RECORD_END) = 0;
    H(RIDER_FALLS) = 0;
    W(RIDER_RECORD + 0x4) = 0;
    H(RIDER_RECORD + 0xC) = a1[1];
    for (i = 0; i < 6; i++) {
        s_comb_80074F6C(buf + 0x14 + i * 0x34);
    }
    s_comb_80074F6C((u8 *)p + RIDER_JUMP);
    *(u8 **)((u8 *)p + RIDER_TRICK_LIST) = buf + 0x14;
#ifdef PORT
    /* Some modes (the demo race) have no part table (NULL). The PS1 then
       reads RAM address 0, the mirror of 0x80000000, where the PC port keeps
       PS1 RAM too. */
    if (part == NULL) {
        part = (s32 *)0x80000000;
    }
#endif
    for (i = 0; i < 4; i++) {
        ((s32 *)(buf + 0x14C))[i] = 0;
        for (j = 0; j < i; j++) {
            ((s32 *)(buf + 0x14C))[i] += part[j];
        }
    }
    if (save != NULL && *(s32 *)save != 0 && save[9] == course) {
        if ((s8)save[8] == g_Mirrored) {
            *(S80074DB4_R *)buf = *(S80074DB4_R *)save;
        }
    }
}
#undef H
#undef W
#else
INCLUDE_ASM(OVL_ASM_DIR, RunRecord_Start);
#endif

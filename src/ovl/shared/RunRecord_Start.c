typedef struct {
    s32 w[0x3BF4 / 4];
} S80074DB4_R;
extern s32 g_Mirrored;
extern void Trick_Clear();
extern void bzero();

#ifdef NON_MATCHING
/* Clear the rider's run record (0x3BF4 bytes at RIDER_RECORD) for pad buttons
   a1, then take the saved record if it is for this course and mode */
void RunRecord_Start(Rider *p, u16 *a1, u8 *save) {
    u8 *buf = &p->record;
    s16 course = g_Race->course;
    s32 *part = (s32 *)g_SectionTimes;
    s32 i;
    s32 j;

    p->frames = 0;
    p->time = 0;
    bzero(buf, 0x3BF4);
    p->record.active = 0;
    p->record.mirror = g_Mirrored;
    p->record.course = course;
    p->record.rider = a1[0];
    p->record.finish = 0;
    p->record.frames = 0;
    p->record.falls = 0;
    p->record.rule = 0;
    p->record.boardType = a1[1];
    for (i = 0; i < 6; i++) {
        Trick_Clear(buf + 0x14 + i * TRICK_SIZE);
    }
    Trick_Clear(&p->jump);
    p->tricks = buf + 0x14;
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
#else
INCLUDE_ASM(OVL_ASM_DIR, RunRecord_Start);
#endif

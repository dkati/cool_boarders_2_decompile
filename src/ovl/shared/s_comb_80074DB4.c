#define H(o) (*(s16 *)((u8 *)p + (o)))
#define W(o) (*(s32 *)((u8 *)p + (o)))
typedef struct {
    s32 w[0x3BF4 / 4];
} S80074DB4_R;
extern s32 sd_comb_8009A4FC;
extern void s_comb_80074F6C();
extern void bzero();

#ifdef NON_MATCHING
/* Clear the rider's run record (0x3BF4 bytes at +0xCC4) for pad buttons
   a1, then take the saved record if it is for this course and mode */
void s_comb_80074DB4(void *p, u16 *a1, u8 *save) {
    u8 *buf = (u8 *)p + 0xCC4;
    s16 course = sd_comb_800A5D5C->unk14;
    s32 *part = (s32 *)sd_comb_800A5AE0;
    s32 i;
    s32 j;

    W(0xCC0) = 0;
    W(0xCBC) = 0;
    bzero(buf, 0x3BF4);
    W(0xCC4) = 0;
    *((u8 *)p + 0xCCC) = sd_comb_8009A4FC;
    *((u8 *)p + 0xCCD) = course;
    H(0xCCE) = a1[0];
    H(0xCD2) = 0;
    H(0xCD4) = 0;
    H(0xCD6) = 0;
    W(0xCC8) = 0;
    H(0xCD0) = a1[1];
    for (i = 0; i < 6; i++) {
        s_comb_80074F6C(buf + 0x14 + i * 0x34);
    }
    s_comb_80074F6C((u8 *)p + 0x854);
    *(u8 **)((u8 *)p + 0x850) = buf + 0x14;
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
        if ((s8)save[8] == sd_comb_8009A4FC) {
            *(S80074DB4_R *)buf = *(S80074DB4_R *)save;
        }
    }
}
#undef H
#undef W
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_80074DB4);
#endif

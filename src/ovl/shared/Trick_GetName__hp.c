typedef struct {
    char c[10];
} FakieWords;
extern FakieWords g_PipeFakieWords;  /* first words of a trick name */
extern char g_PipeAlleyOopWord[];       /* when t[TRICK_ALLEYOOP] is set */
extern char g_PipeDegreesFormat[];       /* "%d" */
extern char g_PipeToWord[];       /* joins two grab names */
extern char g_PipeToFakieWord[];       /* the end of a lip trick, t[TRICK_TO_FAKIE] */
extern char *g_PipeSideWords[2];     /* backside, frontside */
extern char *g_PipeGrabNames[2][13]; /* grab names for both sides */
extern char *g_PipeFlipNames[];
extern int sprintf();
extern char *strcat();
extern char *strcpy();
extern int strlen();

#ifdef NON_MATCHING
/* Write the name of trick t into s (part 0: the spin and flip; part 1: the
   grabs), without trailing spaces; returns its length. HP: the grabs have
   other names on the other side, and the side is only named for a trick
   that is not a spin. */
s32 Trick_GetName(u8 *t, char *s, s32 part) {
    char num[0x10];
    s32 n, side;

    s[0] = 0;
    if (part == 0) {
        if (*(s16 *)(t + TRICK_MADE) != 0) {
            if (t[TRICK_FAKIE] != 0) {
                *(FakieWords *)s = g_PipeFakieWords;
            }
            if (*(s16 *)(t + TRICK_BOTH) == 0) {
                strcat(s, g_PipeSideWords[t[TRICK_BACKSIDE] != 0]);
            }
        }
        if (t[TRICK_ALLEYOOP] != 0) {
            strcat(s, g_PipeAlleyOopWord);
        }
        if (*(s16 *)(t + TRICK_FLIPS) != 0) {
            n = *(s16 *)(t + TRICK_FLIPS) < 0;
            if (*(s16 *)(t + TRICK_HALF_TURNS) != 0) {
                n += *(s16 *)(t + TRICK_HALF_TURNS) < 0 ? 4 : 2;
            }
            strcat(s, g_PipeFlipNames[n]);
        }
        n = *(s16 *)(t + TRICK_HALF_TURNS);
        if (n < 0) {
            n = -n;
        }
        if (n >= 2) {
            sprintf(num, g_PipeDegreesFormat, n * 180);
            strcat(s, num);
        }
    } else {
        side = t[TRICK_BACKSIDE] != 0;
        n = *(s16 *)(t + TRICK_GRAB1);
        if (n >= 0) {
            strcpy(s, g_PipeGrabNames[side][n]);
        }
        n = *(s16 *)(t + TRICK_GRAB2);
        if (n >= 0) {
            strcat(s, g_PipeToWord);
            strcat(s, g_PipeGrabNames[side][n]);
        }
        if (*(s16 *)(t + TRICK_MADE) != 0 && t[TRICK_TO_FAKIE] != 0) {
            strcat(s, g_PipeToFakieWord);
        }
    }
    n = strlen(s);
    while (n != 0 && s[n - 1] == ' ') {
        s[--n] = 0;
    }
    return n;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Trick_GetName);
#endif

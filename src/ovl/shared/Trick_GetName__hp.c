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
extern char *g_PipeFlipNames[6];
extern int sprintf();
extern char *strcat();
extern char *strcpy();
extern int strlen();

#ifdef NON_MATCHING
/* Write the name of trick t into s (part 0: the spin and flip; part 1: the
   grabs), without trailing spaces; returns its length. HP: the grabs have
   other names on the other side, and the side is only named for a trick
   that is not a spin. */
s32 Trick_GetName(ShTrick *t, char *s, s32 part) {
    char num[0x10];
    s32 n, side;

    s[0] = 0;
    if (part == 0) {
        if (t->made != 0) {
            if (t->fakie != 0) {
                *(FakieWords *)s = g_PipeFakieWords;
            }
            if (t->both == 0) {
                strcat(s, g_PipeSideWords[t->backside != 0]);
            }
        }
        if (t->alleyoop != 0) {
            strcat(s, g_PipeAlleyOopWord);
        }
        if (t->flips != 0) {
            n = t->flips < 0;
            if (t->halfTurns != 0) {
                n += t->halfTurns < 0 ? 4 : 2;
            }
            strcat(s, g_PipeFlipNames[n]);
        }
        n = t->halfTurns;
        if (n < 0) {
            n = -n;
        }
        if (n >= 2) {
            sprintf(num, g_PipeDegreesFormat, n * 180);
            strcat(s, num);
        }
#ifdef PORT /* a Rodeo or Cork (port/new_grabs.c) */
        if (t->pad9 != 0) {
            if (s[0] != 0) {
                strcat(s, " ");
            }
            strcat(s, port_air_name(t->pad9, t->pad12));
        }
#endif
    } else {
        side = t->backside != 0;
        n = t->grab1;
        if (n >= 0) {
#ifdef PORT
            strcpy(s, n >= GAME_GRABS ? port_grab_name(n - GAME_GRABS) : g_PipeGrabNames[side][n]);
#else
            strcpy(s, g_PipeGrabNames[side][n]);
#endif
        }
        n = t->grab2;
        if (n >= 0) {
            strcat(s, g_PipeToWord);
#ifdef PORT
            strcat(s, n >= GAME_GRABS ? port_grab_name(n - GAME_GRABS) : g_PipeGrabNames[side][n]);
#else
            strcat(s, g_PipeGrabNames[side][n]);
#endif
        }
        if (t->made != 0 && t->toFakie != 0) {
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

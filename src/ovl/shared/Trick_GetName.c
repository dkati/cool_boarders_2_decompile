/* for: bp comb free omt sbc1 sbc2 tm vs */
typedef struct {
    char c[10];
} FakieWords;
extern FakieWords g_FakieWords; /* first words of a trick name */
extern char g_AlleyOopWord[];
extern char g_DegreesFormat[];      /* "%d" */
extern char g_ToWord[];      /* joins two grab names */
extern char *g_GrabNames[];     /* grab names */
extern char *g_FlipNames[];     /* flip names */
extern int sprintf();
#ifdef OVL_TM
extern char g_BackSideWord[]; /* "BackSide ", and g_AlleyOopWord is "FrontSide " */
#endif
extern char *strcat();
extern char *strcpy();
extern int strlen();

#ifdef NON_MATCHING
/* Write the name of trick t into s (part 0: the spin and flip, e.g.
   "Fakie 540"; part 1: the grabs, e.g. "Shifty to Mute Grab"), without
   trailing spaces; returns its length */
s32 Trick_GetName(u8 *t, char *s, s32 part) {
    char num[0x20];
    s32 n;

    s[0] = 0;
    if (part == 0) {
        if (t[TRICK_FAKIE] != 0 && (*(s32 *)(t + TRICK_HALF_TURNS) != 0 || *(s16 *)(t + TRICK_GRAB1) >= 0)) {
            *(FakieWords *)s = g_FakieWords;
        }
        if (t[TRICK_BACKSIDE] != 0) {
#ifdef OVL_TM
            strcat(s, g_BackSideWord);
        } else if (*(s16 *)(t + TRICK_HALF_TURNS) != 0 && *(s16 *)(t + TRICK_FLIPS) == 0) {
            /* a spin without a flip that is not backside */
            strcat(s, g_AlleyOopWord);
#else
            strcat(s, g_AlleyOopWord);
#endif
        }
        if (*(s16 *)(t + TRICK_FLIPS) != 0) {
            n = (u32)(s32)*(s16 *)(t + TRICK_FLIPS) >> 31;
            if (*(s16 *)(t + TRICK_HALF_TURNS) != 0) {
                n += 2;
                if (*(s16 *)(t + TRICK_WOUND_UP) != 0) {
                    n += 2;
                }
            }
            strcat(s, g_FlipNames[n]);
        }
        n = *(s16 *)(t + TRICK_HALF_TURNS);
        if (n != 0) {
            if (n < 0) {
                n = -n;
            }
            sprintf(num, g_DegreesFormat, n * 180);
            strcat(s, num);
        }
    } else {
        n = *(s16 *)(t + TRICK_GRAB1);
        if (n >= 0) {
            strcpy(s, g_GrabNames[n]);
        }
        n = *(s16 *)(t + TRICK_GRAB2);
        if (n >= 0) {
            strcat(s, g_ToWord);
            strcat(s, g_GrabNames[n]);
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

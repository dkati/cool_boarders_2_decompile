/* for: bp comb free omt sbc1 sbc2 tm vs */
typedef struct {
    char c[10];
} FakieWords;
extern FakieWords g_FakieWords; /* first words of a trick name */
extern char g_AlleyOopWord[];
extern char g_DegreesFormat[];      /* "%d" */
extern char g_ToWord[];      /* joins two grab names */
extern char *g_GrabNames[13];     /* grab names */
extern char *g_FlipNames[6];     /* flip names */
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
s32 Trick_GetName(ShTrick *t, char *s, s32 part) {
    char num[0x20];
    s32 n;

    s[0] = 0;
    if (part == 0) {
        if (t->fakie != 0 && (*(s32 *)&t->halfTurns != 0 || t->grab1 >= 0)) {
            *(FakieWords *)s = g_FakieWords;
        }
        if (t->backside != 0) {
#ifdef OVL_TM
            strcat(s, g_BackSideWord);
        } else if (t->halfTurns != 0 && t->flips == 0) {
            /* a spin without a flip that is not backside */
            strcat(s, g_AlleyOopWord);
#else
            strcat(s, g_AlleyOopWord);
#endif
        }
        if (t->flips != 0) {
            n = (u32)(s32)t->flips >> 31;
            if (t->halfTurns != 0) {
                n += 2;
                if (t->woundUp != 0) {
                    n += 2;
                }
            }
            strcat(s, g_FlipNames[n]);
        }
        n = t->halfTurns;
        if (n != 0) {
            if (n < 0) {
                n = -n;
            }
            sprintf(num, g_DegreesFormat, n * 180);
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
        n = t->grab1;
        if (n >= 0) {
#ifdef PORT
            strcpy(s, n >= GAME_GRABS ? port_grab_name(n - GAME_GRABS) : g_GrabNames[n]);
#else
            strcpy(s, g_GrabNames[n]);
#endif
        }
        n = t->grab2;
        if (n >= 0) {
            strcat(s, g_ToWord);
#ifdef PORT
            strcat(s, n >= GAME_GRABS ? port_grab_name(n - GAME_GRABS) : g_GrabNames[n]);
#else
            strcat(s, g_GrabNames[n]);
#endif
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

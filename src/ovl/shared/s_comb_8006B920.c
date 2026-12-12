/* for: bp comb free omt sbc1 sbc2 tm vs */
typedef struct {
    char c[10];
} S8006B920_S;
extern S8006B920_S sd_comb_80098B50; /* first words of a trick name */
extern char sd_comb_80098B5C[];
extern char sd_comb_80098B68[];      /* "%d" */
extern char sd_comb_80098B6C[];      /* joins two grab names */
extern char *sd_comb_8009A688[];     /* grab names */
extern char *sd_comb_8009A6BC[];     /* flip names */
extern int sprintf();
#ifdef OVL_TM
extern char D_800928DC[]; /* "BackSide ", and sd_comb_80098B5C is "FrontSide " */
#endif
extern char *strcat();
extern char *strcpy();
extern int strlen();

#ifdef NON_MATCHING
/* Write the name of trick t into s (part 0: the spin and flip, e.g.
   "Fakie 540"; part 1: the grabs, e.g. "Shifty to Mute Grab"), without
   trailing spaces; returns its length */
s32 s_comb_8006B920(u8 *t, char *s, s32 part) {
    char num[0x20];
    s32 n;

    s[0] = 0;
    if (part == 0) {
        if (t[1] != 0 && (*(s32 *)(t + 0x20) != 0 || *(s16 *)(t + 0x1C) >= 0)) {
            *(S8006B920_S *)s = sd_comb_80098B50;
        }
        if (t[2] != 0) {
#ifdef OVL_TM
            strcat(s, D_800928DC);
        } else if (*(s16 *)(t + 0x20) != 0 && *(s16 *)(t + 0x22) == 0) {
            /* a spin without a flip that is not backside */
            strcat(s, sd_comb_80098B5C);
#else
            strcat(s, sd_comb_80098B5C);
#endif
        }
        if (*(s16 *)(t + 0x22) != 0) {
            n = (u32)(s32)*(s16 *)(t + 0x22) >> 31;
            if (*(s16 *)(t + 0x20) != 0) {
                n += 2;
                if (*(s16 *)(t + 0x24) != 0) {
                    n += 2;
                }
            }
            strcat(s, sd_comb_8009A6BC[n]);
        }
        n = *(s16 *)(t + 0x20);
        if (n != 0) {
            if (n < 0) {
                n = -n;
            }
            sprintf(num, sd_comb_80098B68, n * 180);
            strcat(s, num);
        }
    } else {
        n = *(s16 *)(t + 0x1C);
        if (n >= 0) {
            strcpy(s, sd_comb_8009A688[n]);
        }
        n = *(s16 *)(t + 0x1E);
        if (n >= 0) {
            strcat(s, sd_comb_80098B6C);
            strcat(s, sd_comb_8009A688[n]);
        }
    }
    n = strlen(s);
    while (n != 0 && s[n - 1] == ' ') {
        s[--n] = 0;
    }
    return n;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8006B920);
#endif

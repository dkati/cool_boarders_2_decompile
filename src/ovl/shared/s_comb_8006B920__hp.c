typedef struct {
    char c[10];
} S8006B920_S;
extern S8006B920_S D_800923A4;  /* first words of a trick name */
extern char D_800923B0[];       /* when t[7] is set */
extern char D_800923BC[];       /* "%d" */
extern char D_800923C0[];       /* joins two grab names */
extern char D_800923C8[];       /* the end of a lip trick, t[8] */
extern char *D_80093B5C[2];     /* backside, frontside */
extern char *D_80093B64[2][13]; /* grab names for both sides */
extern char *D_80093BCC[];      /* flip names */
extern int sprintf();
extern char *strcat();
extern char *strcpy();
extern int strlen();

#ifdef NON_MATCHING
/* Write the name of trick t into s (part 0: the spin and flip; part 1: the
   grabs), without trailing spaces; returns its length. HP: the grabs have
   other names on the other side, and the side is only named for a trick
   that is not a spin. */
s32 s_comb_8006B920(u8 *t, char *s, s32 part) {
    char num[0x10];
    s32 n, side;

    s[0] = 0;
    if (part == 0) {
        if (*(s16 *)(t + 0x26) != 0) {
            if (t[1] != 0) {
                *(S8006B920_S *)s = D_800923A4;
            }
            if (*(s16 *)(t + 0xE) == 0) {
                strcat(s, D_80093B5C[t[2] != 0]);
            }
        }
        if (t[7] != 0) {
            strcat(s, D_800923B0);
        }
        if (*(s16 *)(t + 0x22) != 0) {
            n = *(s16 *)(t + 0x22) < 0;
            if (*(s16 *)(t + 0x20) != 0) {
                n += *(s16 *)(t + 0x20) < 0 ? 4 : 2;
            }
            strcat(s, D_80093BCC[n]);
        }
        n = *(s16 *)(t + 0x20);
        if (n < 0) {
            n = -n;
        }
        if (n >= 2) {
            sprintf(num, D_800923BC, n * 180);
            strcat(s, num);
        }
    } else {
        side = t[2] != 0;
        n = *(s16 *)(t + 0x1C);
        if (n >= 0) {
            strcpy(s, D_80093B64[side][n]);
        }
        n = *(s16 *)(t + 0x1E);
        if (n >= 0) {
            strcat(s, D_800923C0);
            strcat(s, D_80093B64[side][n]);
        }
        if (*(s16 *)(t + 0x26) != 0 && t[8] != 0) {
            strcat(s, D_800923C8);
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

/* Kickers for the trick contest: the file kickers.txt beside the saves. Each line is one kicker:
 *
 *   course 0  piece 42  x 1234 y -560 z 8890  dir 120 -4094  mirror 0  size medium
 *
 * F4 in a trick contest's race adds a line where the player is, facing the way he goes (src/ovl/shared/kickers.h).
 * size is small, medium or big; height, length and width (in the course's units) may follow to change it,
 * and side: how far its snow goes down to each side (twice its height if not said).
 * A kicker marked on the mirrored course is put on the other side when the course is not mirrored, and the other
 * way round. Lines that start with # are left out. */
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

typedef int32_t s32;

#define KICKERS_FILE "kickers.txt"

void plat_message(const char *text); /* platform.c */
int cd_read_file(const char *name, uint8_t *out, uint32_t max); /* cdrom.c: size, or -1 */

enum { PIECE, X, Y, Z, DX, DZ, HEIGHT, LENGTH, WIDTH, SIDE, FIELDS };

static const struct {
    const char *name;
    s32 height, length, width; /* the ramp's: up to the lip, and the flat top between the rounded sides */
} sizes[] = {
    {"small", 260, 1300, 900},
    {"medium", 420, 1900, 1200},
    {"big", 620, 2600, 1500},
};

/* The kickers of course `course` into out (FIELDS numbers each), at most `most`: how many */
s32 port_kickers_read(s32 course, s32 mirrored, s32 (*out)[FIELDS], s32 most)
{
    FILE *f = fopen(KICKERS_FILE, "r");
    char line[256];
    s32 n = 0;

    if (!f)
        return 0;
    while (n < most && fgets(line, sizeof line, f)) {
        s32 k[FIELDS] = {0}, c = -1, m = 0, have = 0;
        char *w = strtok(line, " \t\r\n");
        int size = 1;
        if (!w || *w == '#')
            continue;
        for (; w; w = strtok(NULL, " \t\r\n")) {
            char *v = strtok(NULL, " \t\r\n");
            if (!v)
                break;
            s32 num = (s32)strtol(v, NULL, 10);
            if (!strcmp(w, "course"))
                c = num;
            else if (!strcmp(w, "piece"))
                k[PIECE] = num, have |= 1;
            else if (!strcmp(w, "x"))
                k[X] = num, have |= 2;
            else if (!strcmp(w, "y"))
                k[Y] = num;
            else if (!strcmp(w, "z"))
                k[Z] = num, have |= 4;
            else if (!strcmp(w, "dir")) { /* two numbers */
                char *v2 = strtok(NULL, " \t\r\n");
                k[DX] = num;
                k[DZ] = v2 ? (s32)strtol(v2, NULL, 10) : 0;
                have |= 8;
            } else if (!strcmp(w, "mirror"))
                m = num != 0;
            else if (!strcmp(w, "size")) {
                for (size_t i = 0; i < sizeof sizes / sizeof *sizes; i++)
                    if (!strcmp(v, sizes[i].name))
                        size = (int)i;
            } else if (!strcmp(w, "height"))
                k[HEIGHT] = num;
            else if (!strcmp(w, "length"))
                k[LENGTH] = num;
            else if (!strcmp(w, "width"))
                k[WIDTH] = num;
            else if (!strcmp(w, "side"))
                k[SIDE] = num;
        }
        if (c != course || have != 15 || (k[DX] == 0 && k[DZ] == 0))
            continue;
        if (m != (mirrored != 0)) {
            k[X] = -k[X];
            k[DX] = -k[DX];
        }
        if (k[HEIGHT] <= 0)
            k[HEIGHT] = sizes[size].height;
        if (k[LENGTH] <= 0)
            k[LENGTH] = sizes[size].length;
        if (k[WIDTH] <= 0)
            k[WIDTH] = sizes[size].width;
        if (k[SIDE] <= 0)
            k[SIDE] = k[HEIGHT] * 2;
        memcpy(out[n++], k, sizeof k);
    }
    fclose(f);
    return n;
}

/* F4: a kicker where the player is, going dx, dz */
void port_kicker_mark(s32 course, s32 mirrored, s32 piece, s32 x, s32 y, s32 z, s32 dx, s32 dz)
{
    double len = sqrt((double)dx * dx + (double)dz * dz);
    FILE *f;
    int fresh;

    if (len <= 0)
        return;
    f = fopen(KICKERS_FILE, "r");
    fresh = !f;
    if (f)
        fclose(f);
    if (!(f = fopen(KICKERS_FILE, "a"))) {
        plat_message("kickers.txt cannot be written");
        return;
    }
    if (fresh)
        fprintf(f, "# Kickers of the trick contest. F4 in its race adds one where you are, facing the way you go.\n"
                   "# size: small, medium or big; height, length and width may follow to change it. # leaves a line out.\n");
    fprintf(f, "course %d  piece %d  x %d y %d z %d  dir %d %d  mirror %d  size medium\n", (int)course, (int)piece, (int)x,
            (int)y, (int)z, (int)lround(dx * 4096 / len), (int)lround(dz * 4096 / len), mirrored != 0);
    fclose(f);
    plat_message("Kicker marked: it is there from the next race");
}

/* The paint of the big air's kickers (its plain pink picture in the competition's DATA/CRSFBD/OM/SBC00.FBD, a page of
 * 4 bits at 704, 256 there): a strip of 64 x 16 points, out 16 x 16 words, and its 16 colours, then the same darker for
 * the lip. 0 = not on the disc */
s32 port_kicker_paint(uint16_t *out, uint16_t *colours)
{
    enum { SIZE = 524308, HEAD = 10, WIDE = 512, X = 704 - 512, Y = 256 + 84, CLUT_X = 848 - 512, CLUT_Y = 450 };
    uint16_t *f = malloc(SIZE);
    int ok;

    if (!f)
        return 0;
    ok = cd_read_file("\\DATA\\CRSFBD\\OM\\SBC00.FBD;1", (uint8_t *)f, SIZE) == SIZE && f[6] == 512 && f[8] == 512 && f[9] == 512;
    if (ok) {
        for (int y = 0; y < 16; y++)
            memcpy(out + y * 16, f + HEAD + (Y + y) * WIDE + X, 16 * 2);
        for (int i = 0; i < 16; i++) {
            uint16_t c = f[HEAD + CLUT_Y * WIDE + CLUT_X + i];
            int r = c & 31, g = c >> 5 & 31, b = c >> 10 & 31;
            colours[i] = c;
            colours[16 + i] = (uint16_t)((c & 0x8000) | (r * 11 / 20) | (g * 9 / 20) << 5 | (b * 11 / 20) << 10);
        }
    }
    free(f);
    return ok;
}

/* The free ride's pictures, which have the trick contest's words (trick_contest.h). Read once and kept; NULL = not there */
const uint16_t *port_contest_words(void)
{
    enum { MOST = 0x40000 };
    static uint16_t *file;

    if (!file && (file = calloc(1, MOST)) && cd_read_file("\\DATA\\EFFECT\\EFCT_FR.FBD;1", (uint8_t *)file, MOST) <= 0) {
        free(file);
        file = NULL;
    }
    return file;
}

/* Memory for the snow without what is under the kickers: the game's pointers to it have 4 bytes. Never given back; NULL = none */
void *port_kicker_room(s32 bytes)
{
    void *room = NULL;

    for (uintptr_t at = 0x6C000000u; !room && at > 0x40000000u; at -= 0x400000)
        room = VirtualAlloc((void *)at, (size_t)bytes, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    return room;
}

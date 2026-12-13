/* What the editor takes from the player's own disc image (the outlines of the boards and the 32
 * designs of the PS1's board editor), and boards on a PS1 memory card */
#include "editor.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

enum { RAW = 2352, USER_AT = 24, USER = 2048, LONGEST = 1024 };
Designs *designs;

static unsigned get2(const uint8_t *p) { return p[0] | (unsigned)p[1] << 8; }
static unsigned get4(const uint8_t *p) { return get2(p) | get2(p + 2) << 16; }

/* ---- the disc image ------------------------------------------------------------ */
static int sector(FILE *f, unsigned n, uint8_t *out)
{
    return !_fseeki64(f, (long long)n * RAW + USER_AT, SEEK_SET) && fread(out, 1, USER, f) == USER;
}

/* Find name in the folder at place, size; its own place and size are put there */
static int find(FILE *f, unsigned *place, unsigned *size, const char *name)
{
    uint8_t s[USER];
    for (unsigned n = 0; n * USER < *size; n++) {
        if (!sector(f, *place + n, s))
            return 0;
        for (unsigned at = 0; at + 33 < USER && s[at]; at += s[at])
            if (s[at + 32] == strlen(name) && at + 33u + s[at + 32] <= USER && !memcmp(s + at + 33, name, s[at + 32])) {
                *place = get4(s + at + 2);
                *size = get4(s + at + 10);
                return 1;
            }
    }
    return 0;
}

static uint8_t *disc_file(FILE *f, const char *folder, const char *name, unsigned want)
{
    uint8_t s[USER], *out;
    if (!sector(f, 16, s) || memcmp(s + 1, "CD001", 5))
        return NULL;
    unsigned place = get4(s + 156 + 2), size = get4(s + 156 + 10);
    if (!find(f, &place, &size, folder) || !find(f, &place, &size, name) || size != want || !(out = malloc(want + USER)))
        return NULL;
    for (unsigned n = 0; n * USER < size; n++)
        if (!sector(f, place + n, out + n * USER)) {
            free(out);
            return NULL;
        }
    return out;
}

static void to_wide(const char *s, wchar_t *out)
{
    if (!MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, s, -1, out, LONGEST))
        MultiByteToWideChar(CP_ACP, 0, s, -1, out, LONGEST);
    out[LONGEST - 1] = 0;
}

/* The image that the game uses: the one named in cb2.ini, or the one in original_rom */
static FILE *open_disc(void)
{
    wchar_t path[LONGEST] = L"original_rom\\Cool Boarders 2 (Track 01).bin", name[LONGEST];
    char line[LONGEST * 3];
    FILE *f = _wfopen(L"cb2.ini", L"r");
    while (f && fgets(line, sizeof line, f))
        if (!_strnicmp(line, "disc=", 5) && strcspn(line + 5, "\r\n")) {
            line[5 + strcspn(line + 5, "\r\n")] = 0;
            to_wide(line + 5, path);
        }
    if (f)
        fclose(f);
    wchar_t *dot = wcsrchr(path, L'.');
    if (dot && !_wcsicmp(dot, L".cue")) { /* its first file */
        char *from = NULL;
        f = _wfopen(path, L"r");
        while (f && !from && fgets(line, sizeof line, f))
            from = strstr(line, "FILE");
        if (f)
            fclose(f);
        if (!from)
            return NULL;
        from += 4 + strspn(from + 4, " \t");
        int quoted = *from == '"';
        from += quoted;
        from[strcspn(from, quoted ? "\"" : " \t\r\n")] = 0;
        to_wide(from, name);
        wchar_t *end = wcsrchr(path, L'\\'), *other = wcsrchr(path, L'/');
        end = end > other ? end : other;
        if (name[0] == L'\\' || (name[0] && name[1] == L':')) {
            wcscpy(path, name);
        } else {
            size_t folder = end ? (size_t)(end + 1 - path) : 0;
            _snwprintf(path + folder, LONGEST - folder, L"%ls", name);
            path[LONGEST - 1] = 0;
        }
    }
    return _wfopen(path, L"rb");
}

void game_files(void)
{
    /* both are pictures with a header of 20 bytes, their colours, then 256 x 256 points of 4 bits:
       the outlines are 128 x 64 each, and 512 x 512 points of 8 bits: the designs */
    enum { EDIT = 98836, DESIGN = 278548, HEAD = 20, LINE = 384 };
    static const int at[STYLES][2] = {{0, 32}, {128, 32}, {0, 96}};
    FILE *f = open_disc();
    uint8_t *q;
    if (!f)
        return;
    if ((q = disc_file(f, "EDIT", "EDIT.FBD;1", EDIT))) {
        for (int s = 0; s < STYLES; s++)
            for (int i = 0; i < BOARD_POINTS; i++) {
                int x = at[s][0] + i % BOARD_W, y = at[s][1] + i / BOARD_W;
                outlines[s][i] = !(q[HEAD + 512 + y * LINE + x / 2] >> x % 2 * 4 & 15);
            }
        free(q);
    }
    if ((q = disc_file(f, "EDIT", "DESIGN.FBD;1", DESIGN))) {
        if (!designs)
            designs = malloc(sizeof *designs);
        for (int d = 0; designs && d < DESIGNS; d++)
            for (int i = 0; i < BOARD_POINTS; i++) {
                int x = d % 4 * BOARD_W + i % BOARD_W, y = d / 4 * BOARD_H + i / BOARD_W;
                int c = q[HEAD + DESIGNS * 512 + y * 512 + x];
                designs->p[d][i] = (uint16_t)(get2(q + HEAD + d * 512 + c * 2) & 0x7FFF);
            }
        free(q);
    }
    fclose(f);
}

/* ---- a memory card ------------------------------------------------------------- */
int card_boards(const wchar_t *path, Board *out, int max)
{
    enum { CARD = 0x20000, BLOCK = 0x2000 };
    FILE *f = _wfopen(path, L"rb");
    uint8_t *card = malloc(CARD), file[BOARD_SIZE];
    int n = -1;
    if (f && card && fread(card, 1, CARD, f) == CARD && card[0] == 'M' && card[1] == 'C') {
        n = 0;
        for (int i = 1; i < 16 && n < max; i++) {
            const uint8_t *entry = card + i * 128;
            unsigned next = get2(entry + 8) + 1;
            if (entry[0] != 0x51 || next >= 16) /* the first block of a file with more */
                continue;
            memcpy(file, card + i * BLOCK + 0x200, BLOCK - 0x200); /* behind the card's own header */
            memcpy(file + BLOCK - 0x200, card + next * BLOCK, BOARD_SIZE - (BLOCK - 0x200));
            n += board_unpack(&out[n], file);
        }
    }
    if (f)
        fclose(f);
    free(card);
    return n;
}

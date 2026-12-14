/* disc_check.c: are the player's disc images complete and undamaged?
 * The files are compared with the sizes and checksums (CRC-32) of good copies. Those of the first tracks, which have the
 * games' data, are the same as in Redump's list. At first only the sizes are looked at; disc_check reads everything */
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "editor.h"
#include "../port/settings.h"

enum { TRACKS = 21, SECTOR = 2352, PIECE = SECTOR * 512 };
static const struct { uint32_t sectors, crc; } good[DISC_COUNT][TRACKS] = {
    /* American, Japanese, European */
    {{65799, 0x467C37CD}, {17758, 0x12D9B323}, {9574, 0x12AE76CE}, {14990, 0xA89D4FB0}, {16884, 0xEE7E94D7},
     {13263, 0x40F5DA0E}, {17608, 0x445EA0CA}, {15339, 0x180C6C05}, {15409, 0xB9F8F02D}, {15963, 0xA37D76ED},
     {12099, 0x9A61D28F}, {18100, 0xE173A125}, {8917, 0xC6E9B1BE}, {5187, 0xC0D4371E}, {14133, 0x89116B8E},
     {12676, 0x38B7FFA0}, {675, 0x6C4902C7}, {8444, 0x4EC25A9E}, {4673, 0x7F4BBA0F}, {19498, 0x64F09391},
     {1280, 0x13A8D050}},
    {{60649, 0xC2ADEEBF}, {17724, 0xB7A7A64F}, {15226, 0x3FA5EABC}, {14990, 0xA89D4FB0}, {16884, 0xEE7E94D7},
     {13263, 0x40F5DA0E}, {17608, 0x445EA0CA}, {15339, 0x180C6C05}, {15409, 0xB9F8F02D}, {15963, 0xA37D76ED},
     {12099, 0x9A61D28F}, {18100, 0xE173A125}, {8917, 0xC6E9B1BE}, {5187, 0xC0D4371E}, {9960, 0x36EC23BD},
     {21220, 0x7A4200CC}, {675, 0x6C4902C7}, {8444, 0x4EC25A9E}, {4673, 0x7F4BBA0F}, {19498, 0x64F09391},
     {1280, 0x13A8D050}},
    {{65795, 0x50FC0BAC}, {17874, 0x457B7A09}, {15376, 0x665A0A7D}, {15233, 0x87D5A5C2}, {16532, 0x0F7A030C},
     {17721, 0x12617C9C}, {18212, 0xB02FCCC1}, {16182, 0xCDA46C4E}, {15260, 0xB2DDFD8C}, {16819, 0x97C57E1C},
     {16877, 0x8A095AF6}, {16649, 0xE0612488}, {5187, 0xC0D4371E}, {10577, 0x8AF29A83}, {21543, 0x18FE1856},
     {812, 0xCAC6568D}, {5908, 0xD4B51752}, {4845, 0xA57FD5BB}, {18586, 0xCD6B751B}, {1280, 0x13A8D050}},
};
static const int track_count[DISC_COUNT] = {21, 21, 20};

typedef struct {
    wchar_t path[TRACKS][PATH_LONG];
    int files;        /* that the .cue names; 0 = there is no disc */
    uint32_t stamp;   /* changes when a file does */
    int checked;      /* every byte was read */
    DiscState state;
    wchar_t text[160];
} Disc;
static Disc discs[DISC_COUNT];
static HWND tell;
static volatile LONG running;

static uint32_t table[8][256];

static void make_table(void)
{
    for (uint32_t i = 0; i < 256; i++) {
        uint32_t c = i;
        for (int k = 0; k < 8; k++)
            c = c >> 1 ^ (c & 1 ? 0xEDB88320 : 0);
        table[0][i] = c;
    }
    for (int t = 1; t < 8; t++)
        for (int i = 0; i < 256; i++)
            table[t][i] = table[t - 1][i] >> 8 ^ table[0][table[t - 1][i] & 255];
}

static uint32_t crc32(uint32_t c, const uint8_t *p, size_t n) /* 8 bytes at a time */
{
    for (; n >= 8; n -= 8, p += 8) {
        uint32_t a, b;
        memcpy(&a, p, 4);
        memcpy(&b, p + 4, 4);
        a ^= c;
        c = table[7][a & 255] ^ table[6][a >> 8 & 255] ^ table[5][a >> 16 & 255] ^ table[4][a >> 24] ^
            table[3][b & 255] ^ table[2][b >> 8 & 255] ^ table[1][b >> 16 & 255] ^ table[0][b >> 24];
    }
    while (n--)
        c = c >> 8 ^ table[0][(c ^ *p++) & 255];
    return c;
}

static int file_info(const wchar_t *path, uint64_t *size, uint32_t *stamp) /* 0 = it is not there */
{
    WIN32_FILE_ATTRIBUTE_DATA a;
    if (!GetFileAttributesExW(path, GetFileExInfoStandard, &a) || a.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
        return 0;
    *size = (uint64_t)a.nFileSizeHigh << 32 | a.nFileSizeLow;
    *stamp = crc32(*stamp, (const uint8_t *)&a.ftLastWriteTime, sizeof a.ftLastWriteTime);
    *stamp = crc32(*stamp, (const uint8_t *)size, sizeof *size);
    return 1;
}

static int file_good(const wchar_t *path, uint32_t crc)
{
    static uint8_t piece[PIECE];
    uint32_t c = ~0u;
    DWORD n = 0;
    HANDLE f = CreateFileW(path, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, NULL);
    if (f == INVALID_HANDLE_VALUE)
        return 0;
    int ok;
    while ((ok = ReadFile(f, piece, PIECE, &n, NULL)) && n)
        c = crc32(c, piece, n);
    CloseHandle(f);
    return ok && ~c == crc;
}

static void set_text(Disc *d, DiscState state, const wchar_t *text)
{
    d->state = state;
    _snwprintf(d->text, 159, L"%ls", text);
}

/* "Missing: tracks 3, 7, 8 and 5 more" */
static int list_tracks(wchar_t *s, int room, const wchar_t *what, const uint8_t *bad, int kind)
{
    int n = 0, all = 0, at;
    for (int i = 0; i < TRACKS; i++)
        all += bad[i] == kind;
    if (!all)
        return 0;
    at = _snwprintf(s, room, all > 1 ? L"%ls: tracks" : L"%ls: track", what);
    for (int i = 0; i < TRACKS && n < 6; i++)
        if (bad[i] == kind)
            at += _snwprintf(s + at, room - at, n++ ? L", %d" : L" %d", i + 1);
    if (all > n)
        at += _snwprintf(s + at, room - at, L" and %d more", all - n);
    at += _snwprintf(s + at, room - at, L". ");
    return at;
}

static void say(int which, int track) /* to the page: something has changed */
{
    if (track)
        _snwprintf(discs[which].text, 159, L"Checking: track %d of %d", track, track_count[which]);
    PostMessageW(tell, DISC_NEWS, 0, 0);
}

static void look(int which, int whole) /* whole = read the files too */
{
    enum { FINE, MISSING, SIZE, DAMAGED };
    Disc *d = &discs[which];
    uint8_t bad[TRACKS] = {0};
    uint64_t size = 0;
    uint32_t stamp = (uint32_t)d->files;
    int wrong = 0, missing = 0, count = track_count[which];
    if (!d->files) {
        d->checked = 0;
        set_text(d, DISC_NONE, L"Not found");
        return;
    }
    if (d->files != count) {
        d->checked = 0;
        if (d->files == 1 && !file_info(d->path[0], &size, &stamp))
            set_text(d, DISC_BAD, L"The .bin file is missing");
        else if (d->files == 1 && size == (uint64_t)good[which][0].sectors * SECTOR)
            set_text(d, DISC_BAD, L"Only track 1: there is no music without the .cue and the other .bin files");
        else
            set_text(d, DISC_BAD, L"Another version, or not one .bin file for each track: some or all music will not play");
        return;
    }
    for (int i = 0; i < count; i++) {
        stamp = crc32(stamp, (const uint8_t *)d->path[i], wcslen(d->path[i]) * sizeof(wchar_t));
        if (!file_info(d->path[i], &size, &stamp))
            bad[i] = MISSING;
        else if (size != (uint64_t)good[which][i].sectors * SECTOR)
            bad[i] = SIZE;
    }
    if (!whole && d->checked && d->stamp == stamp)
        return; /* nothing has changed since the check */
    d->stamp = stamp;
    d->checked = whole;
    for (int i = 0; i < count; i++) {
        if (whole && !bad[i]) {
            say(which, i + 1);
            if (!file_good(d->path[i], good[which][i].crc))
                bad[i] = DAMAGED;
        }
        missing += bad[i] == MISSING;
        wrong += bad[i] > MISSING;
    }
    if (!wrong && !missing) {
        set_text(d, whole ? DISC_GOOD : DISC_FOUND, whole ? L"Complete and correct" : L"Found, not checked yet");
    } else if (wrong > count / 2) {
        set_text(d, DISC_BAD, L"An unknown copy, or another version. It may work, but it is not like the known good one");
    } else {
        wchar_t s[300] = L"";
        int at = list_tracks(s, 300, L"Missing", bad, MISSING);
        at += list_tracks(s + at, 300 - at, L"Wrong size", bad, SIZE);
        list_tracks(s + at, 300 - at, L"Damaged", bad, DAMAGED);
        set_text(d, DISC_BAD, s);
    }
}

static int has_cue(const wchar_t *folder)
{
    WIN32_FIND_DATAW f;
    wchar_t path[MAX_PATH];
    _snwprintf(path, MAX_PATH, L"%ls\\*.cue", folder);
    HANDLE h = FindFirstFileW(path, &f);
    if (h == INVALID_HANDLE_VALUE)
        return 0;
    FindClose(h);
    return 1;
}

static void take(int which, wchar_t *const *files, int count)
{
    discs[which].files = count;
    for (int i = 0; i < count && i < TRACKS; i++)
        _snwprintf(discs[which].path[i], PATH_LONG - 1, L"%ls", files[i]);
}

void disc_look(void)
{
    wchar_t path[PATH_LONG];
    if (running)
        return;
    if (!table[0][1])
        make_table();
    int named = settings_read(path);
    if (!named)
        wcscpy(path, DEFAULT_IMAGE);
    int count = named || GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES ? disc_find_files(path) : 0;
    take(DISC_US, disc_files, count);
    take(DISC_JAPAN, second_files, disc_find_second());
    take(DISC_EUROPE, europe_files, disc_find_europe());
    for (int i = 0; i < DISC_COUNT; i++)
        look(i, 0);
    if (!discs[DISC_EUROPE].files && has_cue(EUROPE_FOLDER)) /* settings.c takes only one with 20 tracks */
        set_text(&discs[DISC_EUROPE], DISC_BAD, L"Not used: the .cue there is not that of the European version with its 20 tracks");
}

static DWORD WINAPI check(void *unused)
{
    (void)unused;
    for (int i = 0; i < DISC_COUNT; i++)
        if (discs[i].files)
            look(i, 1);
    InterlockedExchange(&running, 0);
    say(0, 0);
    return 0;
}

void disc_check(HWND page)
{
    disc_look();
    if (InterlockedExchange(&running, 1))
        return;
    tell = page;
    HANDLE t = CreateThread(NULL, 0, check, NULL, 0, NULL);
    if (t)
        CloseHandle(t);
    else
        InterlockedExchange(&running, 0);
}

int disc_checking(void) { return running; }

const wchar_t *disc_state(int which, DiscState *state)
{
    *state = discs[which].state;
    return discs[which].text;
}

/* disc_check.c: are the player's disc images complete and undamaged?
 * The tracks are compared with the sizes and checksums of good copies (port/discs.c). At first only the sizes are looked at; disc_check reads everything */
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "editor.h"
#include "../port/discs.h"

enum { TRACKS = DISC_TRACKS, PIECE = 512 };

typedef struct {
    Disc disc;        /* a copy of its own, for the thread */
    uint32_t stamp;   /* changes when a file does */
    int checked;      /* every byte was read */
    DiscState state;
    wchar_t text[160];
} Seen;
static Seen seen[DISC_COUNT];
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

static int track_good(const DiscTrack *t, uint32_t crc)
{
    static uint8_t piece[PIECE * DISC_SECTOR];
    uint32_t c = ~0u, at = 0;
    FILE *f = _wfopen(t->path, L"rb");
    if (!f)
        return 0;
    for (; at < t->silent; at++) { /* in a good copy it is there */
        disc_read(f, t, at, piece);
        c = crc32(c, piece, DISC_SECTOR);
    }
    setvbuf(f, NULL, _IONBF, 0);
    int ok = !_fseeki64(f, (long long)t->from * DISC_SECTOR, SEEK_SET);
    while (ok && at < t->count) {
        uint32_t n = t->count - at < PIECE ? t->count - at : PIECE;
        ok = fread(piece, DISC_SECTOR, n, f) == n;
        c = crc32(c, piece, (size_t)n * DISC_SECTOR);
        at += n;
    }
    fclose(f);
    return ok && ~c == crc;
}

static void set_text(Seen *d, DiscState state, const wchar_t *text)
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
        _snwprintf(seen[which].text, 159, L"Checking: track %d of %d", track, disc_known_tracks[which]);
    PostMessageW(tell, DISC_NEWS, 0, 0);
}

static void look(int which, int whole) /* whole = read the files too */
{
    enum { FINE, MISSING, SIZE, DAMAGED };
    Seen *d = &seen[which];
    const DiscTrack *t = d->disc.track;
    uint8_t bad[TRACKS] = {0};
    uint64_t size = 0;
    uint32_t stamp = (uint32_t)d->disc.tracks;
    int wrong = 0, missing = 0, count = disc_known_tracks[which];
    if (!d->disc.tracks) {
        d->checked = 0;
        set_text(d, DISC_NONE, L"Not found");
        return;
    }
    if (d->disc.tracks != count) {
        d->checked = 0;
        set_text(d, DISC_BAD, d->disc.tracks == 1 ? L"Only the game's data: there is no music without the .cue and all .bin files"
                                                  : L"An unknown copy: it has another number of tracks, so some music may be wrong");
        return;
    }
    for (int i = 0; i < count; i++) {
        stamp = crc32(stamp, (const uint8_t *)t[i].path, wcslen(t[i].path) * sizeof(wchar_t));
        if (!file_info(t[i].path, &size, &stamp))
            bad[i] = MISSING;
        else if (t[i].count != disc_known[which][i].sectors)
            bad[i] = SIZE;
    }
    if (!whole && d->checked && d->stamp == stamp)
        return; /* nothing has changed since the check */
    d->stamp = stamp;
    d->checked = whole;
    for (int i = 0; i < count; i++) {
        if (whole && !bad[i]) {
            say(which, i + 1);
            if (!track_good(&t[i], disc_known[which][i].crc))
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

void disc_look(void)
{
    if (running)
        return;
    if (!table[0][1])
        make_table();
    find_discs();
    for (int i = 0; i < DISC_COUNT; i++) {
        disc_forget(&seen[i].disc);
        seen[i].disc = discs[i];
        for (int k = 0; k < discs[i].tracks; k++)
            seen[i].disc.track[k].path = _wcsdup(discs[i].track[k].path);
        look(i, 0);
    }
}

static DWORD WINAPI check(void *unused)
{
    (void)unused;
    for (int i = 0; i < DISC_COUNT; i++)
        if (seen[i].disc.tracks)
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
    *state = seen[which].state;
    return seen[which].text;
}

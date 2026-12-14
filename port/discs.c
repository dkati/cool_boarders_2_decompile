/* The player's disc images. A disc is known by the game's program on it, so its files can have any name and be in
 * any folder in IMAGES_FOLDER or beside the game. Its tracks can have a .bin each, or all be in one */
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include "discs.h"
#include "settings.h"

Disc discs[DISC_COUNT];
int discs_packed, discs_iso;
enum { GAP = 150 }; /* two silent seconds before a song */

/* Those of the first tracks, which have the games' data, are the same as in Redump's list */
const DiscKnown disc_known[DISC_COUNT][DISC_TRACKS] = {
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
const int disc_known_tracks[DISC_COUNT] = {21, 21, 20};

static const wchar_t *file_part(const wchar_t *path)
{
    const wchar_t *a = wcsrchr(path, L'\\'), *b = wcsrchr(path, L'/');
    return a || b ? (a > b ? a : b) + 1 : path;
}

static wchar_t *keep(const wchar_t *path)
{
    wchar_t *s = _wcsdup(path);
    for (wchar_t *p = s; p && *p; p++)
        *p = *p == L'/' ? L'\\' : *p;
    return s;
}

static int ends(const wchar_t *path, const wchar_t *with) /* with: like L".cue.bin" */
{
    const wchar_t *dot = wcsrchr(file_part(path), L'.');
    size_t n = dot ? wcslen(dot) : 0;
    for (const wchar_t *p = with; n > 1 && *p; p++)
        if (!_wcsnicmp(p, dot, n) && (p[n] == L'.' || !p[n]))
            return 1;
    return 0;
}

static int file_sectors(const wchar_t *path, uint32_t *sectors) /* 0 = it is not there */
{
    WIN32_FILE_ATTRIBUTE_DATA a;
    *sectors = 0;
    if (!GetFileAttributesExW(path, GetFileExInfoStandard, &a) || a.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
        return 0;
    *sectors = (uint32_t)(((uint64_t)a.nFileSizeHigh << 32 | a.nFileSizeLow) / DISC_SECTOR);
    return 1;
}

void disc_forget(Disc *d)
{
    for (int i = 0; i < d->tracks; i++)
        free(d->track[i].path);
    memset(d, 0, sizeof *d);
}

int disc_read(FILE *f, const DiscTrack *t, uint32_t sector, void *out)
{
    if (sector >= t->count)
        return 0;
    if (sector < t->silent) {
        memset(out, 0, DISC_SECTOR);
        return 1;
    }
    return !_fseeki64(f, (long long)(t->from + sector - t->silent) * DISC_SECTOR, SEEK_SET) &&
           fread(out, 1, DISC_SECTOR, f) == DISC_SECTOR;
}

/* ---- the .cue ------------------------------------------------------------------ */
static int cue_time(const char *p, uint32_t *sectors) /* minutes:seconds:sectors */
{
    unsigned m, s, f;
    if (sscanf(p, "%u:%u:%u", &m, &s, &f) != 3 || m > 99 || s > 59 || f > 74)
        return 0;
    *sectors = (m * 60 + s) * 75 + f;
    return 1;
}

static int read_cue(Disc *d, const wchar_t *cue)
{
    char line[1024];
    wchar_t name[PATH_LONG], path[PATH_LONG] = L"";
    uint32_t size[DISC_MOST], silence[DISC_MOST], now = 0, at; /* size: of the track's file; silence: where INDEX 00 is */
    int file[DISC_MOST], files = 0, there = 0, index;
    FILE *f = _wfopen(cue, L"r");
    while (f && fgets(line, sizeof line, f)) {
        char *p = line + (strncmp(line, "\xEF\xBB\xBF", 3) ? 0 : 3), *end;
        DiscTrack *t = d->tracks ? &d->track[d->tracks - 1] : NULL;
        int k = d->tracks - 1;
        p += strspn(p, " \t");
        if (!_strnicmp(p, "FILE", 4)) {
            p += 4 + strspn(p + 4, " \t");
            end = *p == '"' ? strchr(++p, '"') : p + strcspn(p, " \t\r\n");
            if (!end)
                break;
            *end = 0;
            if (!MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, p, -1, name, PATH_LONG))
                MultiByteToWideChar(CP_ACP, 0, p, -1, name, PATH_LONG);
            int whole = name[0] == L'\\' || (name[0] && name[1] == L':');
            _snwprintf(path, PATH_LONG, L"%.*ls%ls", whole ? 0 : (int)(file_part(cue) - cue), cue, name);
            path[PATH_LONG - 1] = 0;
            there = file_sectors(path, &now);
            files++;
        } else if (!_strnicmp(p, "TRACK", 5) && files && d->tracks < DISC_MOST) {
            size[d->tracks] = now;
            silence[d->tracks] = ~0u;
            file[d->tracks] = files;
            d->track[d->tracks++] = (DiscTrack){.path = keep(path), .there = there};
        } else if (t && !_strnicmp(p, "PREGAP", 6) && cue_time(p + 6, &at)) {
            t->silent = at;
        } else if (t && !_strnicmp(p, "INDEX", 5) && sscanf(p + 5, "%d", &index) == 1 && index < 2) {
            p += 5 + strspn(p + 5, " \t");
            if (cue_time(p + strcspn(p, " \t"), &at))
                *(index ? &t->from : &silence[k]) = at;
        }
    }
    if (f)
        fclose(f);
    for (int i = 0; i < d->tracks; i++) {
        DiscTrack *t = &d->track[i];
        if (silence[i] < t->from)
            t->from = silence[i];
        else if (i && !t->silent && t->from >= GAP)
            t->from -= GAP; /* the .cue does not say it, but the silence is in the file */
    }
    for (int i = 0; i < d->tracks; i++) {
        DiscTrack *t = &d->track[i];
        uint32_t end = i + 1 < d->tracks && file[i + 1] == file[i] ? t[1].from : size[i];
        if (end > size[i])
            end = size[i];
        t->count = end > t->from ? t->silent + end - t->from : 0;
    }
    return d->tracks;
}

/* ---- which disc is it? ----------------------------------------------------------- */
static int kind_of(const wchar_t *path) /* by the game's program, in the main folder of the disc */
{
    static const char *const programs[DISC_COUNT] = {"SCUS_943.58;1", "SLPS_009.67;1", "SCES_009.92;1"};
    static const uint8_t sync[12] = {0, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 0};
    uint8_t s[DISC_SECTOR], *user = s + 24;
    DiscTrack all = {.count = ~0u};
    uint32_t place, size;
    int kind = -1;
    FILE *f = _wfopen(path, L"rb");
    if (f && disc_read(f, &all, 16, s) && !memcmp(s, sync, 12) && !memcmp(user + 1, "CD001", 5)) {
        memcpy(&place, user + 156 + 2, 4);
        memcpy(&size, user + 156 + 10, 4);
        for (uint32_t n = 0; kind < 0 && n < size / 2048 && n < 16 && disc_read(f, &all, place + n, s); n++)
            for (int at = 0; kind < 0 && at + 33 < 2048 && user[at]; at += user[at])
                for (int k = 0; k < DISC_COUNT; k++)
                    if (user[at + 32] == strlen(programs[k]) && at + 33 + user[at + 32] <= 2048 &&
                        !memcmp(user + at + 33, programs[k], user[at + 32]))
                        kind = k;
    }
    if (f)
        fclose(f);
    return kind;
}

static int good_tracks(const Disc *d, int kind)
{
    int n = 0;
    for (int i = 0; i < d->tracks && i < disc_known_tracks[kind]; i++)
        n += d->track[i].there && d->track[i].count == disc_known[kind][i].sectors;
    return n;
}

static int which(Disc *d)
{
    int kind = d->tracks && d->track[0].there ? kind_of(d->track[0].path) : -1;
    if (d->tracks && !d->track[0].there) /* so that the workshop can say what is missing */
        for (int k = 0, most = 5; k < DISC_COUNT; k++)
            if (d->tracks == disc_known_tracks[k] && good_tracks(d, k) > most)
                most = good_tracks(d, kind = k);
    for (int i = 0; kind >= 0 && i < d->tracks && i < disc_known_tracks[kind]; i++) {
        DiscTrack *t = &d->track[i];
        uint32_t right = disc_known[kind][i].sectors;
        if (!t->there) {
            t->count = right; /* the others keep their places */
        } else if (i && !t->silent && t->count + GAP == right) {
            t->silent = GAP; /* a copy without the silence */
            t->count = right;
        }
    }
    return kind;
}

static int read_bin(Disc *d, const wchar_t *path) /* without a .cue */
{
    uint32_t size, all = 0;
    int there = file_sectors(path, &size), kind;
    d->tracks = 1;
    d->track[0] = (DiscTrack){.path = keep(path), .there = there, .count = size};
    if ((kind = which(d)) < 0)
        return kind;
    for (int i = 0; i < disc_known_tracks[kind]; i++)
        all += disc_known[kind][i].sectors;
    if (size != all)
        return kind;
    for (int i = 0, at = 0; i < disc_known_tracks[kind]; at += (int)disc_known[kind][i++].sectors) /* it is the whole disc */
        d->track[i] = (DiscTrack){i ? keep(path) : d->track[0].path, 1, (uint32_t)at, disc_known[kind][i].sectors, 0};
    d->tracks = disc_known_tracks[kind];
    return kind;
}

int disc_open(Disc *d, const wchar_t *path)
{
    WIN32_FIND_DATAW f;
    wchar_t cue[PATH_LONG];
    int folder = (int)(file_part(path) - path), found = 0;
    disc_forget(d);
    if (ends(path, L".cue"))
        return read_cue(d, path) ? which(d) : -1;
    _snwprintf(cue, PATH_LONG, L"%.*ls*.cue", folder, path); /* one beside it that begins with it? */
    cue[PATH_LONG - 1] = 0;
    HANDLE h = FindFirstFileW(cue, &f);
    if (h != INVALID_HANDLE_VALUE) {
        do {
            disc_forget(d);
            _snwprintf(cue, PATH_LONG, L"%.*ls%ls", folder, path, f.cFileName);
            cue[PATH_LONG - 1] = 0;
            found = read_cue(d, cue) && !_wcsicmp(file_part(d->track[0].path), file_part(path));
        } while (!found && FindNextFileW(h, &f));
        FindClose(h);
    }
    if (found)
        return which(d);
    disc_forget(d);
    return read_bin(d, path);
}

/* ---- the search ------------------------------------------------------------------ */
static int is_iso(const wchar_t *path)
{
    char s[5] = "";
    FILE *f = _wfopen(path, L"rb");
    int is = f && !fseek(f, 16 * 2048 + 1, SEEK_SET) && fread(s, 1, 5, f) == 5 && !memcmp(s, "CD001", 5);
    if (f)
        fclose(f);
    return is;
}

static int chosen; /* the American disc is the one that the player has chosen */

static void take(const wchar_t *path) /* if it is one, and more complete than what there is */
{
    Disc d = {0};
    int kind = disc_open(&d, path);
    if (kind < 0 || (kind == DISC_US && chosen) ||
        (discs[kind].tracks && discs[kind].track[0].there * 100 + good_tracks(&discs[kind], kind) >=
                                   d.track[0].there * 100 + good_tracks(&d, kind))) {
        disc_forget(&d);
        return;
    }
    disc_forget(&discs[kind]);
    discs[kind] = d;
}

static void search(const wchar_t *folder, int deep)
{
    enum { DATA_LEAST = 100000000 }; /* bytes: no .bin with music alone is so long */
    WIN32_FIND_DATAW f;
    wchar_t path[PATH_LONG];
    if (_snwprintf(path, PATH_LONG, L"%ls\\*", folder) < 0)
        return;
    HANDLE h = FindFirstFileW(path, &f);
    if (h == INVALID_HANDLE_VALUE)
        return;
    do {
        if (f.cFileName[0] == L'.' || _snwprintf(path, PATH_LONG, L"%ls\\%ls", folder, f.cFileName) < 0)
            continue;
        path[PATH_LONG - 1] = 0;
        if (f.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            if (deep > 0 && !(f.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) && _wcsicmp(path, L".\\" IMAGES_FOLDER))
                search(path, deep - 1);
        } else if (ends(path, L".cue") || (ends(path, L".bin.img.iso") && (f.nFileSizeHigh || f.nFileSizeLow > DATA_LEAST))) {
            take(path);
            discs_iso |= !ends(path, L".cue") && is_iso(path);
        } else if (folder[0] != L'.' && ends(path, L".zip.7z.rar.chd.ecm.pbp")) {
            discs_packed = 1;
        }
    } while (FindNextFileW(h, &f));
    FindClose(h);
}

void discs_find(const wchar_t *us)
{
    Disc d = {0};
    for (int i = 0; i < DISC_COUNT; i++)
        disc_forget(&discs[i]);
    discs_packed = discs_iso = 0;
    chosen = us && disc_open(&d, us) == DISC_US && d.track[0].there;
    if (chosen)
        discs[DISC_US] = d;
    else
        disc_forget(&d);
    search(IMAGES_FOLDER, 3);
    search(L".", 1);
}

FILE *disc_data(int which) { return discs[which].tracks ? _wfopen(discs[which].track[0].path, L"rb") : NULL; }

int disc_complete(int which)
{
    const Disc *d = &discs[which];
    if (d->tracks != disc_known_tracks[which])
        return 0;
    for (int i = 0; i < d->tracks; i++) {
        if (!d->track[i].there || d->track[i].count <= d->track[i].silent) /* another length is good: drives differ a little */
            return 0;
        HANDLE h = CreateFileW(d->track[i].path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
        if (h == INVALID_HANDLE_VALUE)
            return 0; /* still being copied */
        CloseHandle(h);
    }
    return 1;
}

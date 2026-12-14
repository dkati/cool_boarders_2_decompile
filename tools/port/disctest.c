/* Test of port/discs.c with the player's discs under other names, in other places and in one file:
 * sh tools/port/disctest.sh. It works with links and copies in build/disctest. */
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../../port/discs.h"
#include "../../port/first_start.h"

static int wrong;
#define CHECK(x) ((x) ? 0 : (wrong++, printf("line %d: %s\n", __LINE__, #x)))

static Disc real[DISC_COUNT]; /* as they are in the player's folder */
static uint8_t piece[256 * DISC_SECTOR];

static void empty(const char *dir) /* only what this test has made */
{
    char s[600];
    snprintf(s, sizeof s, "rm -rf %s && mkdir %s", dir, dir);
    system(s);
}

static int same(int which) /* every sound of every track, and the data, at its place */
{
    const Disc *d = &discs[which];
    int bad = d->tracks != real[which].tracks;
    for (int i = 0; !bad && i < d->tracks; i++) {
        static uint8_t a[DISC_SECTOR], b[DISC_SECTOR];
        const DiscTrack *t = &d->track[i], *u = &real[which].track[i];
        FILE *f = _wfopen(t->path, L"rb"), *g = _wfopen(u->path, L"rb");
        bad |= !f || !g || t->count != u->count;
        for (uint32_t n = i ? 150 : 0; !bad && n < u->count; n += n > 400 && n + 300 < u->count ? 97 : 1)
            bad |= !disc_read(f, t, n, a) || !disc_read(g, u, n, b) || memcmp(a, b, sizeof a);
        bad |= f && disc_read(f, t, t->count, a);
        if (bad)
            printf("disc %d, track %d: %u sectors, not %u\n", which, i + 1, t->count, u->count);
        if (f) fclose(f);
        if (g) fclose(g);
    }
    return !bad;
}

static void cue_time(FILE *c, const char *what, uint32_t at)
{
    fprintf(c, "    %s %02u:%02u:%02u\n", what, at / 75 / 60, at / 75 % 60, at % 75);
}

enum { NO_CUE, FULL, NO_INDEX0, NO_SILENCE };
static void one_file(const char *bin, const char *cue, const char *name, int which, int how)
{
    const Disc *d = &real[which];
    FILE *o = fopen(bin, "wb"), *c = how ? fopen(cue, "w") : NULL;
    uint32_t at = 0;
    if (c)
        fprintf(c, "FILE \"%s\" BINARY\n", name);
    for (int i = 0; o && i < d->tracks; i++) {
        uint32_t skip = i && how == NO_SILENCE ? 150 : 0, n;
        FILE *f = _wfopen(d->track[i].path, L"rb");
        _fseeki64(f, (long long)skip * DISC_SECTOR, SEEK_SET);
        if (c) {
            fprintf(c, "  TRACK %02d %s\n", i + 1, i ? "AUDIO" : "MODE2/2352");
            if (skip)
                cue_time(c, "PREGAP", 150);
            if (i && how == FULL)
                cue_time(c, "INDEX 00", at);
            cue_time(c, "INDEX 01", at + (i && !skip ? 150 : 0));
        }
        while ((n = (uint32_t)fread(piece, DISC_SECTOR, 256, f)))
            fwrite(piece, DISC_SECTOR, n, o);
        fclose(f);
        at += d->track[i].count - skip;
    }
    if (o) fclose(o);
    if (c) fclose(c);
}

/* Links to the tracks under other names, with a .cue */
static void many_files(const char *dir, const char *name, int which, int missing)
{
    wchar_t s[600], wide[300];
    MultiByteToWideChar(CP_UTF8, 0, name, -1, wide, 300);
    _snwprintf(s, 600, L"%hs/%ls.CUE", dir, wide);
    FILE *c = _wfopen(s, L"w");
    for (int i = 0; c && i < real[which].tracks; i++) {
        wchar_t to[600];
        _snwprintf(to, 600, L"%hs/%ls (Track %02d).bin", dir, wide, i + 1);
        if (i + 1 != missing)
            CHECK(CreateHardLinkW(to, real[which].track[i].path, NULL));
        fprintf(c, "FILE \"%s (Track %02d).bin\" BINARY\n  TRACK %02d %s\n", name, i + 1, i + 1, i ? "AUDIO" : "MODE2/2352");
        if (i)
            fputs("    INDEX 00 00:00:00\n", c);
        fputs(i ? "    INDEX 01 00:02:00\n" : "    INDEX 01 00:00:00\n", c);
    }
    if (c) fclose(c);
}

/* ---- the window of the first start ------------------------------------------------- */
static void picture(HWND w, const char *name)
{
    RECT r;
    GetWindowRect(w, &r);
    BITMAPINFOHEADER b = {sizeof b, r.right - r.left, r.top - r.bottom, 1, 32, 0, 0, 0, 0, 0, 0};
    BITMAPFILEHEADER h = {0x4D42, (DWORD)(sizeof h + sizeof b + b.biWidth * -b.biHeight * 4), 0, 0, sizeof h + sizeof b};
    void *p;
    HDC dc = CreateCompatibleDC(NULL);
    HBITMAP m = CreateDIBSection(dc, (BITMAPINFO *)&b, DIB_RGB_COLORS, &p, NULL, 0);
    SelectObject(dc, m);
    PrintWindow(w, dc, 2);
    GdiFlush();
    FILE *f = fopen(name, "wb");
    fwrite(&h, sizeof h, 1, f);
    fwrite(&b, sizeof b, 1, f);
    fwrite(p, 4, (size_t)(b.biWidth * -b.biHeight), f);
    fclose(f);
    DeleteDC(dc);
    DeleteObject(m);
}

static int says(HWND w, const wchar_t *what)
{
    wchar_t s[300] = L"";
    Sleep(1800);
    GetWindowTextW(GetDlgItem(w, 103), s, 300);
    if (!wcsstr(s, what))
        printf("the window says: %ls\n", s);
    return wcsstr(s, what) != NULL;
}

static DWORD WINAPI player(void *unused) /* puts one file after the other there */
{
    HWND w = NULL;
    (void)unused;
    for (int i = 0; i < 50 && !w; i++, Sleep(100))
        w = FindWindowW(L"cb2_first_start", NULL);
    CHECK(says(w, L"Waiting") && !IsWindowVisible(GetDlgItem(w, 102)));
    picture(w, "first.bmp");
    fclose(fopen("original_rom/game.zip", "w"));
    CHECK(says(w, L"packed"));
    many_files("original_rom", "jp", DISC_JAPAN, 0);
    CHECK(says(w, L"Another version"));
    many_files("original_rom", "us", DISC_US, 21);
    CHECK(says(w, L"music is not complete") && IsWindowVisible(GetDlgItem(w, 102)));
    picture(w, "part.bmp");
    CHECK(CreateHardLinkW(L"original_rom/us (Track 21).bin", real[DISC_US].track[20].path, NULL));
    Sleep(5000);
    if (IsWindow(w)) {
        CHECK(!"it goes on by itself");
        PostMessageW(w, WM_CLOSE, 0, 0);
    }
    return 0;
}

int main(void)
{
    CHECK(SetCurrentDirectoryW(L"../.."));
    discs_find(NULL);
    for (int i = 0; i < DISC_COUNT; i++) { /* with whole paths */
        real[i] = discs[i];
        for (int k = 0; k < discs[i].tracks; k++)
            real[i].track[k].path = _wfullpath(NULL, discs[i].track[k].path, 0);
        memset(&discs[i], 0, sizeof discs[i]);
    }
    if (!real[DISC_US].tracks || !real[DISC_JAPAN].tracks || !real[DISC_EUROPE].tracks) {
        puts("this test needs all three discs");
        return 1;
    }
    CHECK(SetCurrentDirectoryW(L"build/disctest"));

    /* nothing there */
    empty("original_rom");
    discs_find(NULL);
    CHECK(!discs[0].tracks && !discs[1].tracks && !discs[2].tracks && !discs_packed && !disc_data(DISC_US) && !disc_complete(DISC_US));
    fclose(fopen("original_rom/game.7z", "w"));
    discs_find(L"gone/away.cue");
    CHECK(!discs[0].tracks && discs_packed);

    /* all in one folder, with any names */
    many_files("original_rom", "abc", DISC_US, 0);
    many_files("original_rom", "Cool Boarders 2 (USA)", DISC_JAPAN, 0);
    many_files("original_rom", "zz [\xC3\xA9]", DISC_EUROPE, 0);
    discs_find(L"gone/away.cue");
    CHECK(same(DISC_US) && same(DISC_JAPAN) && same(DISC_EUROPE));
    CHECK(disc_complete(DISC_US) && disc_complete(DISC_JAPAN) && disc_complete(DISC_EUROPE));
    HANDLE h = CreateFileW(L"original_rom/copying.bin", GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, 0, NULL);
    CloseHandle(h);
    Disc d = {0};
    CHECK(disc_open(&d, L"original_rom/abc (Track 01).bin") == DISC_US && d.tracks == 21); /* its .cue is found */
    CHECK(disc_open(&d, L"original_rom/copying.bin") == -1 && disc_open(&d, L"original_rom/game.7z") == -1);
    disc_forget(&d);

    /* one is missing, one is still being written; a whole copy elsewhere is better */
    empty("original_rom");
    many_files("original_rom", "part", DISC_US, 7);
    discs_find(NULL);
    CHECK(discs[DISC_US].tracks == 21 && !discs[DISC_US].track[6].there && discs[DISC_US].track[6].count == real[0].track[6].count);
    CHECK(!disc_complete(DISC_US));
    empty("beside");
    many_files("beside", "whole", DISC_US, 0);
    discs_find(NULL);
    CHECK(same(DISC_US) && wcsstr(discs[DISC_US].track[0].path, L"beside"));
    discs_find(L"original_rom/part.CUE"); /* but not than what the player has chosen */
    CHECK(wcsstr(discs[DISC_US].track[0].path, L"part") != NULL);
    empty("beside");

    /* all in one .bin */
    static const struct { int which, how; } ways[] = {{DISC_US, FULL}, {DISC_US, NO_INDEX0}, {DISC_US, NO_SILENCE}, {DISC_US, NO_CUE},
                                                       {DISC_JAPAN, FULL}, {DISC_EUROPE, NO_CUE}};
    for (unsigned i = 0; i < sizeof ways / sizeof ways[0]; i++) {
        empty("original_rom");
        one_file("original_rom/one.bin", "original_rom/one.cue", "one.bin", ways[i].which, ways[i].how);
        discs_find(NULL);
        if (!same(ways[i].which) || !disc_complete(ways[i].which))
            wrong++, printf("one file, way %d: wrong\n", i);
        if (i == 0) { /* somebody writes it */
            h = CreateFileW(L"original_rom/one.bin", GENERIC_WRITE, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
            CHECK(h != INVALID_HANDLE_VALUE && !disc_complete(DISC_US));
            SetFilePointer(h, -3 * DISC_SECTOR, NULL, FILE_END); /* a copy from a drive that ends a little earlier */
            SetEndOfFile(h);
            CloseHandle(h);
            discs_find(NULL);
            CHECK(disc_complete(DISC_US) && discs[DISC_US].track[20].count == real[DISC_US].track[20].count - 3);
            h = CreateFileW(L"original_rom/one.bin", GENERIC_WRITE, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
            SetFilePointer(h, 400000000, NULL, FILE_BEGIN); /* only half of it */
            SetEndOfFile(h);
            CloseHandle(h);
            discs_find(NULL);
            CHECK(discs[DISC_US].tracks == 21 && !disc_complete(DISC_US));
        }
    }
    /* .iso: a whole copy with that name, and a real one */
    empty("original_rom");
    one_file("original_rom/whole.iso", "", "", DISC_US, NO_CUE);
    discs_find(NULL);
    CHECK(same(DISC_US) && !discs_iso);
    empty("original_rom");
    FILE *f = _wfopen(real[DISC_US].track[0].path, L"rb"), *o = fopen("original_rom/real.iso", "wb");
    while (f && fread(piece, 1, DISC_SECTOR, f) == DISC_SECTOR)
        fwrite(piece + 24, 1, 2048, o);
    if (f) fclose(f);
    fclose(o);
    discs_find(NULL);
    CHECK(f && !discs[DISC_US].tracks && discs_iso);
    empty("original_rom");
    static wchar_t path[1024];
    HANDLE t = CreateThread(NULL, 0, player, NULL, 0, NULL);
    CHECK(first_start(path, 0) == FIRST_FOUND && same(DISC_US) && same(DISC_JAPAN));
    WaitForSingleObject(t, INFINITE);
    empty("original_rom");
    empty("beside");
    printf("%d wrong\n", wrong);
    return wrong != 0;
}

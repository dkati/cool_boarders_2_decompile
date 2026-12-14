/* The playlist: the player's own music files and tracks of the disc, played in races (and menus) in
 * place of the music the game asks for. sound.c asks here when the game starts a piece of music.
 *
 * The files are read with Windows' own decoders (Media Foundation: MP3, M4A, WMA, FLAC, WAV), by a
 * thread that keeps two seconds ready. The game reads the list once, at its start; the workshop (editor/)
 * changes it. It is in playlist.m3u8, one line for each song; `disc:4`
 * is a track of the disc, and a song that is not ticked has `#off ` before it. */
#define COBJMACROS
#define INITGUID
#include "runtime.h"
#include <windows.h>
#include <mfapi.h>
#include <mfidl.h>
#include <mfreadwrite.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "music.h"

#define LIST L"playlist.m3u8"
enum { RATE = 44100, READY = RATE * 2, RAW = 2352, PREGAP = 150, MAX_PATH_ = 1024 };

const OverlayInfo *rt_current_overlay(void);

/* the disc's music and where the game plays it, by the names it has in the menu */
static const struct { int track, on; const char *name; } disc_songs[] = {
    {4, 1, "Big Born"}, {5, 1, "The Red Hot Mamma"}, {6, 1, "Lynch Law"}, {7, 1, "Fast'n Loose"},
    {8, 1, "Say a Cut Rank"}, {10, 1, "Mr. Rain"}, {9, 1, "Diatomic Power"}, {11, 1, "That U Scream"},
    {12, 1, "Tranzy"}, {13, 1, "Rambling Low"}, {14, 1, "Make a Cool Trick"}, {20, 1, "Go Teke Go"},
    {15, 1, "Trickee"}, {16, 0, "(replay)"}, {2, 0, "(main menu)"}, {3, 0, "(race menu)"},
    /* those of the other discs, killing_session.c */
    {202, 1, "(main menu, Europe)"}, {203, 1, "(race menu, Europe)"},
    {204, 1, "The Siren"}, {205, 1, "Two Point Five"}, {206, 1, "Infinity Suckers"}, {207, 1, "PowerDrive"},
    {208, 1, "Windfall"}, {210, 1, "Poor Relations"}, {209, 1, "Soho 555"}, {211, 1, "AntBChrisC"},
    {212, 1, "Red Tape"}, {214, 1, "Emmaism"}, {219, 1, "Go Teke Go (Europe)"}, {215, 1, "(replay, Europe)"},
    {115, 1, "Killing Session 3"}, {116, 1, "Killing Session 4 (replay)"},
    {102, 1, "Killing Session 1 (main menu)"}, {103, 1, "Killing Session 2 (race menu)"},
};
enum { DISC_SONGS = sizeof disc_songs / sizeof disc_songs[0] };

const char *music_track_name(int track)
{
    for (int i = 0; i < DISC_SONGS; i++)
        if (disc_songs[i].track == track)
            return disc_songs[i].name;
    return "";
}

/* ---- the list ---------------------------------------------------------------- */
static CRITICAL_SECTION lock; /* for all below */
static Song songs[MAX_SONGS];
static int count;
static int order[MAX_SONGS], in_order, place = -1; /* the ticked ones, and which of them is played */

static void free_list(Song *list, int n)
{
    for (int i = 0; i < n; i++)
        free(list[i].path);
}

static void make_order(int last) /* last: the song that should not come first again */
{
    in_order = 0;
    for (int i = 0; i < count; i++)
        if (songs[i].on && (songs[i].path || sound_has_track(songs[i].track)))
            order[in_order++] = i;
    if (opt_playlist_mix) {
        static u32 random;
        random ^= GetTickCount();
        for (int i = in_order - 1; i > 0; i--) {
            random = random * 1103515245u + 12345;
            int k = (int)((random >> 16) % (u32)(i + 1)), t = order[i];
            order[i] = order[k];
            order[k] = t;
        }
        if (in_order > 1 && order[0] == last) {
            order[0] = order[in_order - 1];
            order[in_order - 1] = last;
        }
    }
}

static void add(const wchar_t *path, int track, int on)
{
    if (count < MAX_SONGS)
        songs[count++] = (Song){path ? _wcsdup(path) : NULL, track, on};
}

static void read_list(void)
{
    char line[MAX_PATH_ * 3];
    wchar_t path[MAX_PATH_];
    FILE *f = _wfopen(LIST, L"r");
    while (f && fgets(line, sizeof line, f)) {
        char *p = strncmp(line, "\xEF\xBB\xBF", 3) ? line : line + 3;
        int on = 1, track;
        p[strcspn(p, "\r\n")] = 0;
        if (!strncmp(p, "#off ", 5))
            on = 0, p += 5;
        if (!*p || *p == '#')
            continue;
        if (sscanf(p, "disc:%d", &track) == 1) {
            if (music_track_name(track)[0])
                add(NULL, track, on);
        } else if (MultiByteToWideChar(CP_UTF8, 0, p, -1, path, MAX_PATH_)) {
            add(path, 0, on);
        }
    }
    if (f)
        fclose(f);
    for (int i = 0; i < DISC_SONGS; i++) { /* the disc's are always in the list; with the European disc only its songs are ticked at first */
        int there = disc_songs[i].track > 100 && !sound_has_track(disc_songs[i].track);
        for (int k = 0; k < count; k++)
            there |= !songs[k].path && songs[k].track == disc_songs[i].track;
        if (!there)
            add(NULL, disc_songs[i].track, sound_has_track(204) ? disc_songs[i].track > 200 : disc_songs[i].on);
    }
}

static void write_list(void)
{
    char s[MAX_PATH_ * 3];
    FILE *f = _wfopen(LIST, L"w");
    if (!f)
        return;
    fputs("#EXTM3U\n", f);
    for (int i = 0; i < count; i++) {
        if (!songs[i].path)
            snprintf(s, sizeof s, "disc:%d", songs[i].track);
        else if (!WideCharToMultiByte(CP_UTF8, 0, songs[i].path, -1, s, sizeof s, NULL, NULL))
            continue;
        fprintf(f, "%s%s\n", songs[i].on ? "" : "#off ", s);
    }
    fclose(f);
}

int music_get_list(Song *out)
{
    EnterCriticalSection(&lock);
    int n = count;
    for (int i = 0; i < n; i++) {
        out[i] = songs[i];
        out[i].path = songs[i].path ? _wcsdup(songs[i].path) : NULL;
    }
    LeaveCriticalSection(&lock);
    return n;
}

void music_set_list(const Song *list, int n)
{
    EnterCriticalSection(&lock);
    free_list(songs, count);
    count = 0;
    for (int i = 0; i < n; i++)
        add(list[i].path, list[i].track, list[i].on);
    place = -1;
    make_order(-1);
    write_list();
    LeaveCriticalSection(&lock);
}

/* The short tunes (a finish, names for the records, the ending) are always the game's own, and so is
   what the player listens to in the menu where a race's music is chosen. */
int music_takes(int track)
{
    const OverlayInfo *o = rt_current_overlay();
    int menu = o && (!strcmp(o->name, "main_sel") || !strcmp(o->name, "mode_sel"));
    if (!in_order || !(menu ? opt_playlist_menus : opt_playlist))
        return 0;
    return menu ? track % 100 == 2 || track % 100 == 3 : (track >= 4 && track <= 16) || track == 20 || track > 100;
}

/* ---- the samples that are ready -------------------------------------------------- */
static s16 ready[READY][2];
static u32 ready_from, ready_count;
static int playing;      /* which song was asked for last: goes up with each */
static int single;       /* it is a preview */
static int preview_on;
static Song single_song;
static int broken;       /* not one song of the list can be played */
static HANDLE wake;

static void ask(int one) /* lock is held */
{
    playing++;
    single = one;
    broken = 0;
    ready_from = ready_count = 0;
    SetEvent(wake);
}

void music_start(int go_on)
{
    EnterCriticalSection(&lock);
    if (!go_on || !playing || single)
        ask(0);
    LeaveCriticalSection(&lock);
}

void music_preview(const Song *s)
{
    EnterCriticalSection(&lock);
    free(single_song.path);
    single_song = (Song){0};
    preview_on = s != NULL;
    if (s) {
        single_song = *s;
        single_song.path = s->path ? _wcsdup(s->path) : NULL;
    }
    ask(1);
    LeaveCriticalSection(&lock);
}

int music_previewing(void) { return preview_on; }

int music_next(s32 *left, s32 *right)
{
    EnterCriticalSection(&lock);
    int good = !broken;
    if (ready_count) {
        *left += ready[ready_from][0];
        *right += ready[ready_from][1];
        ready_from = (ready_from + 1) % READY;
        ready_count--;
    }
    LeaveCriticalSection(&lock);
    return good;
}

/* ---- the thread that reads the songs ----------------------------------------------- */
typedef struct {
    s16 last[3][2]; /* samples before the next one */
    double at;      /* between last[1] and last[2] */
    double step;
    int job;
} Out;

/* Waits until there is room. 0 = another song has been asked for */
static int put(Out *o, const s16 *data, int n)
{
    int done = 0;
    while (done < n) {
        EnterCriticalSection(&lock);
        int same = playing == o->job;
        for (; same && done < n && ready_count < READY; done++, ready_count++)
            memcpy(ready[(ready_from + ready_count) % READY], data + done * 2, 4);
        LeaveCriticalSection(&lock);
        if (!same)
            return 0;
        if (done < n)
            WaitForSingleObject(wake, 100);
    }
    return 1;
}

static s16 clamp(double v)
{
    return (s16)(v < -32768 ? -32768 : v > 32767 ? 32767 : v < 0 ? v - 0.5 : v + 0.5);
}

/* n samples with the song's own number of samples a second */
static int put_at_rate(Out *o, const s16 (*in)[2], int n)
{
    s16 out[1024][2];
    int k = 0;
    for (int i = 0; i < n; i++) {
        const s16 *a = o->last[0], *b = o->last[1], *c = o->last[2], *d = in[i];
        for (; o->at < 1; o->at += o->step) { /* a smooth curve through 4 samples */
            double t = o->at;
            for (int s = 0; s < 2; s++)
                out[k][s] = clamp(b[s] + t * (c[s] - a[s] + t * (2 * a[s] - 5 * b[s] + 4 * c[s] - d[s] +
                                                                t * (3 * (b[s] - c[s]) + d[s] - a[s]))) / 2);
            if (++k == 1024) {
                if (!put(o, out[0], k))
                    return 0;
                k = 0;
            }
        }
        o->at -= 1;
        memmove(o->last[0], o->last[1], sizeof o->last[0] * 2);
        memcpy(o->last[2], d, sizeof o->last[2]);
    }
    return !k || put(o, out[0], k);
}

/* 1 = played to its end, 0 = another song has been asked for, -1 = it cannot be played */
static int play_track(int track, int job)
{
    s16 data[RAW / 4 * 2];
    Out o = {.step = 1, .job = job};
    u32 sector = PREGAP;
    for (; sound_read_track(track, sector, data); sector++)
        if (!put(&o, data, RAW / 4))
            return 0;
    return sector > PREGAP ? 1 : -1;
}

static HRESULT(WINAPI *create_type)(IMFMediaType **);
static HRESULT(WINAPI *open_file)(LPCWSTR, IMFAttributes *, IMFSourceReader **);

static void start_media(void) /* not linked: at program start the DLLs would take the addresses the game needs */
{
    HRESULT(WINAPI *start)(ULONG, DWORD);
    HMODULE plat = LoadLibraryA("mfplat.dll"), reader = LoadLibraryA("mfreadwrite.dll");
    HMODULE ole = LoadLibraryA("ole32.dll");
    HRESULT(WINAPI *co_init)(LPVOID, DWORD) = ole ? (void *)GetProcAddress(ole, "CoInitializeEx") : NULL;
    if (co_init)
        co_init(NULL, COINIT_MULTITHREADED);
    if (!plat || !reader) { /* Windows N without the media pack */
        fprintf(stderr, "music: Windows has no Media Foundation\n");
        return;
    }
    start = (void *)GetProcAddress(plat, "MFStartup");
    create_type = (void *)GetProcAddress(plat, "MFCreateMediaType");
    open_file = (void *)GetProcAddress(reader, "MFCreateSourceReaderFromURL");
    if (!start || !create_type || FAILED(start(MF_VERSION, MFSTARTUP_LITE)))
        open_file = NULL;
}

enum { SOUND = MF_SOURCE_READER_FIRST_AUDIO_STREAM };

/* What the decoder should give: 16 bits, or else what it has */
static int set_format(IMFSourceReader *r, UINT32 *rate, UINT32 *channels, UINT32 *bits, int *is_float)
{
    for (int k = 0; k < 3; k++) {
        IMFMediaType *t = NULL;
        GUID kind;
        HRESULT h;
        if (FAILED(create_type(&t)))
            return 0;
        IMFMediaType_SetGUID(t, &MF_MT_MAJOR_TYPE, &MFMediaType_Audio);
        IMFMediaType_SetGUID(t, &MF_MT_SUBTYPE, k == 2 ? &MFAudioFormat_Float : &MFAudioFormat_PCM);
        if (k == 0)
            IMFMediaType_SetUINT32(t, &MF_MT_AUDIO_BITS_PER_SAMPLE, 16);
        h = IMFSourceReader_SetCurrentMediaType(r, (DWORD)SOUND, NULL, t);
        IMFMediaType_Release(t);
        if (FAILED(h) || FAILED(IMFSourceReader_GetCurrentMediaType(r, (DWORD)SOUND, &t)))
            continue;
        int good = SUCCEEDED(IMFMediaType_GetGUID(t, &MF_MT_SUBTYPE, &kind)) &&
                   SUCCEEDED(IMFMediaType_GetUINT32(t, &MF_MT_AUDIO_SAMPLES_PER_SECOND, rate)) &&
                   SUCCEEDED(IMFMediaType_GetUINT32(t, &MF_MT_AUDIO_NUM_CHANNELS, channels)) &&
                   SUCCEEDED(IMFMediaType_GetUINT32(t, &MF_MT_AUDIO_BITS_PER_SAMPLE, bits));
        IMFMediaType_Release(t);
        *is_float = good && IsEqualGUID(&kind, &MFAudioFormat_Float);
        if (good && *rate >= 1000 && *channels && *bits >= 8 && *bits <= 32 && *bits % 8 == 0 &&
            (!*is_float || *bits == 32))
            return 1;
    }
    return 0;
}

static s16 sample16(const u8 *p, UINT32 bits, int is_float)
{
    float f;
    if (is_float) {
        memcpy(&f, p, 4);
        return clamp((double)f * 32767);
    }
    if (bits == 8)
        return (s16)((p[0] - 128) * 256);
    return (s16)(p[bits / 8 - 2] | p[bits / 8 - 1] << 8); /* the upper 16 */
}

static int play_file(const wchar_t *path, int job)
{
    IMFSourceReader *r = NULL;
    UINT32 rate, channels, bits;
    int is_float, state = -1;
    if (!open_file || FAILED(open_file(path, NULL, &r)))
        return -1;
    IMFSourceReader_SetStreamSelection(r, (DWORD)MF_SOURCE_READER_ALL_STREAMS, FALSE); /* no cover pictures */
    if (FAILED(IMFSourceReader_SetStreamSelection(r, (DWORD)SOUND, TRUE)) ||
        !set_format(r, &rate, &channels, &bits, &is_float)) {
        IMFSourceReader_Release(r);
        return -1;
    }
    Out o = {.step = (double)rate / RATE, .job = job};
    for (int heard = 0;;) {
        IMFSample *s = NULL;
        IMFMediaBuffer *b = NULL;
        DWORD flags = 0, size = 0;
        BYTE *p;
        int same = 1;
        HRESULT h = IMFSourceReader_ReadSample(r, (DWORD)SOUND, 0, NULL, &flags, NULL, &s);
        if (s && SUCCEEDED(IMFSample_ConvertToContiguousBuffer(s, &b)) &&
            SUCCEEDED(IMFMediaBuffer_Lock(b, &p, NULL, &size))) {
            u32 one = channels * bits / 8, n = size / one;
            for (u32 i = 0; same && i < n;) {
                s16 part[1024][2];
                int k = 0;
                for (; k < 1024 && i < n; k++, i++) {
                    part[k][0] = sample16(p + i * one, bits, is_float);
                    part[k][1] = channels > 1 ? sample16(p + i * one + bits / 8, bits, is_float) : part[k][0];
                }
                same = put_at_rate(&o, (const s16(*)[2])part, k);
            }
            heard |= n > 0;
            IMFMediaBuffer_Unlock(b);
        }
        if (b)
            IMFMediaBuffer_Release(b);
        if (s)
            IMFSample_Release(s);
        if (!same) {
            state = 0;
            break;
        }
        if (FAILED(h) || flags & (MF_SOURCE_READERF_ERROR | MF_SOURCE_READERF_ENDOFSTREAM |
                                  MF_SOURCE_READERF_CURRENTMEDIATYPECHANGED)) {
            state = heard ? 1 : -1;
            break;
        }
    }
    IMFSourceReader_Release(r);
    return state;
}

static DWORD WINAPI reader(LPVOID arg)
{
    int job = 0, failed = 0;
    (void)arg;
    start_media();
    for (;;) {
        Song s = {0};
        EnterCriticalSection(&lock);
        int is_new = job != playing, one = single, have = 0;
        if (is_new)
            failed = 0;
        job = playing;
        if (one) {
            if (is_new && preview_on)
                s = single_song, have = 1;
            else if (!ready_count)
                preview_on = 0; /* heard to its end */
        } else if (job && in_order && !broken) {
            if (++place >= in_order) {
                int last = place > 0 && place - 1 < in_order ? order[place - 1] : -1;
                make_order(last);
                place = 0;
            }
            s = songs[order[place]];
            have = 1;
        }
        if (s.path)
            s.path = _wcsdup(s.path);
        LeaveCriticalSection(&lock);
        if (!have) {
            WaitForSingleObject(wake, one ? 100 : INFINITE);
            continue;
        }
        int state = s.path ? play_file(s.path, job) : play_track(s.track, job);
        if (state < 0) {
            fprintf(stderr, "music: %ls cannot be played\n", s.path ? s.path : L"a track of the disc");
            EnterCriticalSection(&lock);
            if (job == playing && (one || ++failed >= in_order))
                broken = !one;
            LeaveCriticalSection(&lock);
        } else if (state > 0) {
            failed = 0;
        }
        free(s.path);
    }
    return 0;
}

void music_init(void)
{
    InitializeCriticalSection(&lock);
    wake = CreateEventA(NULL, FALSE, FALSE, NULL);
    read_list();
    make_order(-1);
    CreateThread(NULL, 0, reader, NULL, 0, NULL);
}

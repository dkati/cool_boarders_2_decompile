/* Sound: the game's 24 voices (effects, speech), the disc's music and the movies' sound, mixed and
 * sent to Windows. The voices work like the PS1's sound chip: samples are packed (ADPCM) in a
 * 512 KB memory of their own. The game uses no echo, and its envelopes only switch on and off.
 *
 * A thread mixes what the sound card needs. Without one (CB2_HEADLESS or no sound device) each
 * vertical blank mixes 1/60 s, so that the game still sees sounds end.
 * CB2_WAV=file writes that to a .wav file (only without a sound card). */
#include "runtime.h"
#include <windows.h>
#include <mmsystem.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "music.h"
#include "killing_session.h"

enum { RATE = 44100, VOICES = 24, MEMORY = 0x80000, RAW = 2352, PER_SECTOR = RAW / 4 };

PC_OWN static CRITICAL_SECTION lock;

static s32 clamp16(s32 v)
{
    return v < -32768 ? -32768 : v > 32767 ? 32767 : v;
}

/* One packed sample (4 bits, at the top of a s16) with the two before it */
static s32 unpack(s32 nibble, int shift, int filter, s32 *old, s32 *older)
{
    static const s32 plus[5] = {0, 60, 115, 98, 122}, minus[5] = {0, 0, -52, -55, -60};
    s32 v = clamp16(((s16)(nibble & 0xF000) >> shift) + ((*old * plus[filter] + *older * minus[filter] + 32) >> 6));
    *older = *old;
    *old = v;
    return v;
}

/* ---- voices --------------------------------------------------------------- */
typedef struct {
    s32 left, right;           /* volume, 0x4000 = full */
    u32 pitch;                 /* 0x1000 = 44100 a second */
    u32 start, next, loop;     /* places in the memory */
    int on;                    /* key held */
    s32 level;                 /* envelope, 0 = silent */
    s16 samples[3 + 28];       /* the block being played, after the last 3 of the one before */
    u32 pos;                   /* in it, 1/0x1000 samples */
    s32 old, older;
    int last;                  /* 1 = stop after this block */
} Voice;

static u8 memory[MEMORY];
static u32 write_at;
static Voice voices[VOICES];
static s16 curve[512]; /* weights of 4 neighbouring samples */
static s32 main_left = 0x3FFF, main_right = 0x3FFF, cd_left = 0x7FFF, cd_right = 0x7FFF;

static void init_curve(void)
{
    double t[512], sum = 0;
    for (int n = 0; n < 512; n++) {
        double k = n + 0.5;
        t[511 - n] = sin(M_PI * k * 2.048 / 1024) / k *
                     (1 + (cos(M_PI * k * 2 / 1023) - 1) * 0.5 + (cos(M_PI * k * 4 / 1023) - 1) * 0.08);
    }
    for (int n = 0; n < 512; n++)
        sum += t[n];
    for (int n = 0; n < 512; n++)
        t[n] *= 0x7F80 * 128 / sum;
    for (int n = 0; n < 128; n++) { /* the 4 weights together are always 0x7F80 */
        int at[4] = {n, n + 256, 511 - n, 255 - n};
        double off = (t[at[0]] + t[at[1]] + t[at[2]] + t[at[3]] - 0x7F80) / 4;
        for (int i = 0; i < 4; i++)
            curve[at[i]] = (s16)lround(t[at[i]] - off);
    }
}

static void next_block(Voice *v) /* 16 bytes: shift and filter, flags, 28 samples */
{
    const u8 *b = memory + (v->next & (MEMORY - 16));
    int shift = b[0] & 15, filter = b[0] >> 4 & 7;
    if (shift > 12)
        shift = 9;
    if (filter > 4)
        filter = 4;
    memmove(v->samples, v->samples + 28, 3 * sizeof(s16));
    for (int i = 0; i < 28; i++)
        v->samples[3 + i] = (s16)unpack((s16)(b[2 + i / 2] << (i & 1 ? 8 : 12)), shift, filter, &v->old, &v->older);
    if (b[1] & 4)
        v->loop = v->next;
    v->last = (b[1] & 3) == 1;
    v->next = b[1] & 1 ? v->loop : v->next + 16;
}

static void key_on(Voice *v)
{
    v->next = v->loop = v->start;
    v->on = 1;
    v->level = v->old = v->older = v->pos = 0;
    memset(v->samples, 0, sizeof v->samples);
    next_block(v);
}

/* Noise instead of samples, for the board on snow */
static u32 noise_voices; /* bits */
static int noise_clock;  /* 0-63, higher = brighter */
static s32 noise_wait;
static u16 noise = 1;

static void next_noise(void)
{
    noise_wait -= 4 + (noise_clock & 3);
    if (noise_wait < 0) {
        noise = (u16)(noise << 1 | ((noise >> 15 ^ noise >> 12 ^ noise >> 11 ^ noise >> 10 ^ 1) & 1));
        while (noise_wait < 0)
            noise_wait += 0x20000 >> (noise_clock >> 2);
    }
}

static s32 voice_sample(Voice *v)
{
    if (v->on) { /* 3 samples to full volume, 2 to silence */
        v->level = v->level + 14336 > 32767 ? 32767 : v->level + 14336;
    } else if ((v->level -= 16384) <= 0) {
        v->level = 0;
        return 0;
    }
    const s16 *s = v->samples + (v->pos >> 12);
    int i = v->pos >> 4 & 255;
    s32 out = (curve[255 - i] * s[0] + curve[511 - i] * s[1] + curve[256 + i] * s[2] + curve[i] * s[3]) >> 15;
    if (noise_voices >> (v - voices) & 1)
        out = (s16)noise;
    v->pos += v->pitch;
    while (v->pos >> 12 >= 28) {
        if (v->last) { /* the sound is over */
            v->level = v->on = 0;
            v->last = 2;
            break;
        }
        v->pos -= 28 << 12;
        next_block(v);
    }
    return out * (v->level ? v->level : 32767) >> 15;
}

/* ---- music: the disc's audio tracks ---------------------------------------- */
typedef struct {
    wchar_t *path;
    FILE *file;
    u32 start, count; /* sectors */
} Track;

enum { TRACKS = 100 + EU_TRACK };
PC_OWN static Track tracks[TRACKS]; /* track n is n - 1; from KS_TRACK on: the other discs, killing_session.c */
static int music_on;
static u32 music_lba, music_delay; /* next sector to read; samples until it starts */
static s16 music_data[PER_SECTOR * 2];
static u32 music_pos = PER_SECTOR; /* in it */
static s32 mix_left = 0x80, mix_right = 0x80; /* CdMix, 0x80 = full */

u32 sound_add_track(const wchar_t *path, int number, u32 start)
{
    FILE *f = _wfopen(path, L"rb");
    if (!f) {
        fprintf(stderr, "music: %ls cannot be opened\n", path);
        return start;
    }
    _fseeki64(f, 0, SEEK_END);
    u32 count = (u32)(_ftelli64(f) / RAW);
    tracks[number - 1] = (Track){_wcsdup(path), f, start, count};
    return start + count;
}

/* where the music of a track begins and ends, for the game; 0 = there is none */
void sound_track_place(int number, u32 *start, u32 *end)
{
    const Track *t = &tracks[number - 1];
    *start = t->start + 150; /* after the two silent seconds */
    *end = t->count > 150 ? t->start + t->count : 0;
}

/* the files of the disc image in their order on the disc (disc.c) */
void sound_set_tracks(wchar_t *const *paths, int count)
{
    u32 at = 150;
    for (int i = 0; i < count && i < 100; i++) {
        u32 after = sound_add_track(paths[i], i + 1, at);
        if (after == at)
            break;
        at = after;
    }
}

static int read_sector(u32 lba, void *out)
{
    for (int i = 0; i < TRACKS; i++)
        if (lba >= tracks[i].start && lba - tracks[i].start < tracks[i].count)
            return !_fseeki64(tracks[i].file, (s64)(lba - tracks[i].start) * RAW, SEEK_SET) &&
                   fread(out, 1, RAW, tracks[i].file) == RAW;
    return 0;
}

/* for the playlist (music.c): track 1 is the game's data */
int sound_has_track(int track)
{
    return track > 1 && track <= TRACKS && tracks[track - 1].file;
}

int sound_read_track(int track, u32 sector, void *out)
{
    int good = 0;
    EnterCriticalSection(&lock);
    if (sound_has_track(track) && sector < tracks[track - 1].count)
        good = read_sector(tracks[track - 1].start + sector, out);
    LeaveCriticalSection(&lock);
    return good;
}

static int track_at(u32 lba)
{
    for (int i = 0; i < TRACKS; i++)
        if (lba >= tracks[i].start && lba - tracks[i].start < tracks[i].count)
            return i + 1;
    return 0;
}

/* The playlist plays in place of a track. The game is told that the drive stays at one place in it
   (own_lba), so for the game the track never ends; a pause goes on from that place. */
static int own_music;
static u32 own_lba;
PC_OWN static u32 own_heard; /* samples */

/* Another window is in use, or this one is minimized: the game goes on, but silent. The music waits at its
   place, and the game is told that it plays; effects, voices and movies go on unheard, to stay with the game */
PC_OWN volatile int sound_silent;

static void music_sample(s32 *left, s32 *right)
{
    static const u8 sync[4] = {0, 255, 255, 255};
    if (!music_on)
        return;
    if (music_delay) {
        music_delay--;
        return;
    }
    if (sound_silent)
        return;
    if (own_music) {
        own_heard++;
        own_music = music_next(left, right); /* 0 = none can be played: then the disc's */
        return;
    }
    if (music_pos == PER_SECTOR) {
        music_on = read_sector(music_lba, music_data) && memcmp(music_data, sync, 4); /* not a data sector */
        if (!music_on)
            return;
        music_lba++;
        music_pos = 0;
    }
    *left += music_data[music_pos * 2];
    *right += music_data[music_pos * 2 + 1];
    music_pos++;
}

/* For state.c: no sound is mixed while a state is copied */
void sound_hold(int on)
{
    if (on)
        EnterCriticalSection(&lock);
    else
        LeaveCriticalSection(&lock);
}

/* The playlist is not in a state: where the saved game heard it, it goes on as it is now */
void sound_state_loaded(void)
{
    if (!own_music)
        return;
    int own = music_takes(track_at(own_lba));
    EnterCriticalSection(&lock);
    own_music = own;
    if (own)
        music_start(1);
    LeaveCriticalSection(&lock);
}

/* for cdrom.c */
void sound_music_play(u32 lba, double delay)
{
    int track = track_at(lba), own = music_takes(track);
    EnterCriticalSection(&lock);
    if (own) { /* a song that was only just begun goes on, at a race's second try for example */
        int go_on = own_heard && (lba == own_lba || own_heard < 20 * RATE);
        music_start(go_on);
        if (!go_on)
            own_heard = 0;
        own_lba = tracks[track - 1].start + 200;
    }
    own_music = own;
    music_on = 1;
    music_lba = lba;
    music_pos = PER_SECTOR;
    music_delay = (u32)(delay * RATE);
    LeaveCriticalSection(&lock);
}

void sound_music_stop(void)
{
    EnterCriticalSection(&lock);
    music_on = 0;
    LeaveCriticalSection(&lock);
}

int sound_music_playing(u32 *lba) /* 0 = no, 1 = yes, 2 = the drive is still looking for the place */
{
    EnterCriticalSection(&lock);
    int state = !music_on ? 0 : music_delay ? 2 : 1;
    *lba = own_music ? own_lba : music_lba;
    LeaveCriticalSection(&lock);
    return state;
}

void sound_cd_volume(s32 left, s32 right)
{
    EnterCriticalSection(&lock);
    mix_left = left;
    mix_right = right;
    LeaveCriticalSection(&lock);
}

/* ---- the movies' sound: every 8th sector, 2 x 2016 samples, 37800 a second -- */
static u32 movie_lba, movie_end;
static s16 movie_data[2][2016 + 3]; /* after the last 3 samples of the sector before */
static double movie_pos;
static s32 movie_old[2], movie_older[2];

static int next_movie_sector(void)
{
    u8 s[RAW];
    do {
        if (movie_lba >= movie_end || !read_sector(movie_lba, s))
            return 0;
        movie_lba++;
    } while (!(s[18] & 4));
    for (int side = 0; side < 2; side++) {
        s16 *out = movie_data[side];
        memmove(out, out + 2016, 3 * sizeof(s16));
        out += 3;
        for (int group = 0; group < 18; group++) /* 16 bytes of settings, 28 rows of 4 bytes */
            for (int unit = side; unit < 8; unit += 2) {
                const u8 *g = s + 24 + group * 128;
                int how = g[4 + unit], shift = (how & 15) > 12 ? 9 : how & 15;
                for (int i = 0; i < 28; i++)
                    *out++ = (s16)unpack((s16)(g[16 + i * 4 + unit / 2] << (unit & 1 ? 8 : 12)), shift,
                                         how >> 4 & 3, &movie_old[side], &movie_older[side]);
            }
    }
    return 1;
}

/* speed: so many times faster run the pictures. The sound keeps its speed and its height, so it falls
   behind; after half a second it goes to the right place, quietly for an instant */
static double movie_behind; /* samples */
static int movie_since;     /* that went to another place */

static void movie_sample(s32 *left, s32 *right, int speed)
{
    enum { JUMP = 10 * 2016, FADE = 200 };
    if (!movie_end)
        return;
    movie_behind += (speed - 1) * 37800.0 / RATE;
    if (movie_behind >= (speed > 1 ? JUMP : 2016)) {
        for (; movie_behind >= 2016; movie_behind -= 2016)
            if (!next_movie_sector()) {
                movie_end = 0;
                return;
            }
        movie_since = 0;
    }
    double loud = movie_since < FADE ? (double)movie_since++ / FADE : 1;
    if (speed > 1) {
        double rest = (JUMP - movie_behind) / (speed - 1) / FADE;
        loud = rest < loud ? rest : loud;
    }
    while (movie_pos >= 2016) {
        if (!next_movie_sector()) {
            movie_end = 0;
            return;
        }
        movie_pos -= 2016;
    }
    int i = (int)movie_pos;
    double t = movie_pos - i, out[2];
    for (int side = 0; side < 2; side++) { /* a smooth curve through 4 samples */
        const s16 *s = movie_data[side] + i;
        out[side] = s[1] + t * (s[2] - s[0] + t * (2 * s[0] - 5 * s[1] + 4 * s[2] - s[3] +
                                                  t * (3 * (s[1] - s[2]) + s[3] - s[0]))) / 2;
    }
    *left += (s32)(out[0] * loud);
    *right += (s32)(out[1] * loud);
    movie_pos += 37800.0 / RATE;
}

void sound_movie(u32 lba, u32 end) /* for movie.c; end 0 = stop */
{
    EnterCriticalSection(&lock);
    music_on = 0;
    movie_lba = lba;
    movie_end = end;
    movie_pos = 2016;
    movie_behind = 0;
    movie_since = 1 << 20;
    memset(movie_data, 0, sizeof movie_data);
    movie_old[0] = movie_old[1] = movie_older[0] = movie_older[1] = 0;
    LeaveCriticalSection(&lock);
}

/* ---- mixing and Windows ---------------------------------------------------- */
extern volatile int game_speed; /* platform.c: fast forward */

/* speed: of the game. Music, effects and voices keep theirs; only the movies have to know it */
static void mix(s16 *out, int count, int speed)
{
    EnterCriticalSection(&lock);
    while (count--) {
        s32 left = 0, right = 0;
        music_sample(&left, &right);
        movie_sample(&left, &right, speed);
        left = clamp16(left * mix_left / 0x80);
        right = clamp16(right * mix_right / 0x80);
        left = left * cd_left / 0x8000;
        right = right * cd_right / 0x8000;
        next_noise();
        for (Voice *v = voices; v < voices + VOICES; v++)
            if (v->on || v->level) {
                s32 s = voice_sample(v);
                left += s * v->left >> 14;
                right += s * v->right >> 14;
            }
        if (sound_silent)
            left = right = 0;
        *out++ = (s16)(clamp16(left) * main_left >> 14);
        *out++ = (s16)(clamp16(right) * main_right >> 14);
    }
    LeaveCriticalSection(&lock);
}

enum { BUFFERS = 8, PART = 441 }; /* 8 x 10 ms: Windows takes 50 ms at a time, so 5 ran dry 16 times a second */

PC_OWN static volatile int device; /* 1 = the thread below does the mixing */
PC_OWN static volatile LONG sound_dry; /* how often the sound card had nothing left to play */

static DWORD WINAPI player(LPVOID arg)
{
    PC_OWN static s16 data[BUFFERS][PART * 2];
    PC_OWN static WAVEHDR head[BUFFERS];
    WAVEFORMATEX f = {WAVE_FORMAT_PCM, 2, RATE, RATE * 4, 4, 16, 0};
    HANDLE done = CreateEventA(NULL, FALSE, FALSE, NULL);
    HWAVEOUT out;
    (void)arg;
    if (waveOutOpen(&out, WAVE_MAPPER, &f, (DWORD_PTR)done, 0, CALLBACK_EVENT) != MMSYSERR_NOERROR) {
        fprintf(stderr, "sound: no device\n");
        device = 0;
        return 0;
    }
    SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_HIGHEST);
    for (int i = 0; i < BUFFERS; i++) {
        head[i].lpData = (char *)data[i];
        head[i].dwBufferLength = sizeof data[i];
        waveOutPrepareHeader(out, &head[i], sizeof head[i]);
        head[i].dwFlags |= WHDR_DONE;
    }
    for (int i = 0;; i = (i + 1) % BUFFERS) {
        while (!(head[i].dwFlags & WHDR_DONE))
            WaitForSingleObject(done, 100);
        int waiting = 0;
        for (int k = 0; k < BUFFERS; k++)
            waiting += !(head[k].dwFlags & WHDR_DONE);
        sound_dry += !waiting;
        mix(data[i], PART, game_speed);
        if (waveOutWrite(out, &head[i], sizeof head[i]) != MMSYSERR_NOERROR)
            break; /* unplugged */
    }
    fprintf(stderr, "sound: the device has gone\n");
    device = 0;
    return 0;
}

void sound_init(int silent)
{
    InitializeCriticalSection(&lock);
    init_curve();
    music_init();
    device = !silent;
    if (!silent)
        CreateThread(NULL, 0, player, NULL, 0, NULL);
}

static void write_wav(const s16 *data, u32 bytes)
{
    PC_OWN static FILE *f;
    PC_OWN static u32 size;
    const char *name = getenv("CB2_WAV");
    if (!name || (!f && !(f = fopen(name, "wb"))))
        return;
    u32 head[11] = {0x46464952, size + bytes + 36, 0x45564157, 0x20746D66, 16, 0x20001, RATE, RATE * 4,
                    0x100004, 0x61746164, size + bytes};
    fseek(f, 0, SEEK_SET);
    fwrite(head, 4, 11, f);
    fseek(f, 0, SEEK_END);
    fwrite(data, 1, bytes, f);
    fflush(f);
    size += bytes;
}

void sound_frame(void) /* every vertical blank */
{
    s16 data[RATE / 60 * 2];
    if (device)
        return;
    mix(data, RATE / 60, 1);
    write_wav(data, sizeof data);
}

/* ---- the sound library (libspu) -------------------------------------------- */
static void set_keys(int on, u32 bits)
{
    for (int i = 0; i < VOICES; i++)
        if (bits >> i & 1) {
            if (on)
                key_on(&voices[i]);
            else
                voices[i].on = 0;
        }
}

/* SpuVoiceAttr: voices, mask, volume (2), volume modes (2), now (2), pitch, notes (2), envelope, place.
   The game sets nothing else but the envelope, always the same one. */
static void set_voices(u32 attr)
{
    u32 bits = MEM_LW(attr), mask = MEM_LW(attr + 4);
    for (int i = 0; i < VOICES; i++) {
        Voice *v = &voices[i];
        if (!(bits >> i & 1))
            continue;
        if (!mask || mask & 1)
            v->left = (s16)MEM_LH(attr + 8);
        if (!mask || mask & 2)
            v->right = (s16)MEM_LH(attr + 10);
        if (!mask || mask & 0x10)
            v->pitch = MEM_LH(attr + 20) < 0x4000 ? MEM_LH(attr + 20) : 0x4000;
        if (!mask || mask & 0x80)
            v->start = (MEM_LW(attr + 28) + 7) & (MEMORY - 8);
    }
}

void pc_SpuSetKey(u32 on, u32 bits)
{
    EnterCriticalSection(&lock);
    if (on <= 1)
        set_keys((int)on, bits);
    LeaveCriticalSection(&lock);
}

void pc_SpuSetVoiceAttr(u32 attr)
{
    EnterCriticalSection(&lock);
    set_voices(attr);
    LeaveCriticalSection(&lock);
}

void pc_SpuSetKeyOnWithAttr(u32 attr)
{
    EnterCriticalSection(&lock);
    set_voices(attr);
    set_keys(1, MEM_LW(attr));
    LeaveCriticalSection(&lock);
}

/* 0 = off, 1 = on, 2 = going off, 3 = on, but the sound is over */
s32 pc_SpuGetKeyStatus(u32 bits)
{
    s32 status = -1;
    EnterCriticalSection(&lock);
    for (int i = 0; i < VOICES; i++)
        if (bits >> i & 1) {
            Voice *v = &voices[i];
            status = v->on ? 1 : v->last == 2 ? 3 : v->level ? 2 : 0;
            break;
        }
    LeaveCriticalSection(&lock);
    return status;
}

/* SpuCommonAttr: mask, volume (2), modes (2), now (2), CD volume (2)... */
void pc_SpuSetCommonAttr(u32 a)
{
    u32 mask = MEM_LW(a);
    EnterCriticalSection(&lock);
    if (!mask || mask & 1)
        main_left = (s16)MEM_LH(a + 4);
    if (!mask || mask & 2)
        main_right = (s16)MEM_LH(a + 6);
    if (!mask || mask & 0x40)
        cd_left = (s16)MEM_LH(a + 16);
    if (!mask || mask & 0x80)
        cd_right = (s16)MEM_LH(a + 18);
    LeaveCriticalSection(&lock);
}

u32 pc_SpuSetTransferStartAddr(u32 addr)
{
    write_at = (addr + 7) & (MEMORY - 8);
    return write_at;
}

static void put_data(u32 from, u32 size)
{
    EnterCriticalSection(&lock);
    for (u32 i = 0; i < size && write_at + i < MEMORY; i++)
        memory[write_at + i] = (u8)MEM_LB(from + i);
    LeaveCriticalSection(&lock);
}

u32 pc_SpuWrite(u32 data, u32 size)
{
    put_data(data, size);
    return size;
}

u32 pc_SpuWritePartly(u32 data, u32 size) /* the next one goes on from there */
{
    put_data(data, size);
    write_at += size;
    return size;
}

s32 pc_SpuIsTransferCompleted(void) { return 1; }

/* All voices begin with an endless silent sample, which noise voices keep playing */
void pc_SpuInit(void)
{
    EnterCriticalSection(&lock);
    memset(memory + 0x1000, 7, 16);
    for (int i = 0; i < VOICES; i++)
        voices[i].start = 0x1000;
    LeaveCriticalSection(&lock);
}

u32 pc_SpuSetNoiseVoice(u32 on, u32 bits)
{
    EnterCriticalSection(&lock);
    if (on == 0)
        noise_voices &= ~bits;
    else if (on == 1)
        noise_voices |= bits & 0xFFFFFF;
    LeaveCriticalSection(&lock);
    return noise_voices;
}

s32 pc_SpuSetNoiseClock(s32 n)
{
    return noise_clock = n < 0 ? 0 : n > 63 ? 63 : n;
}

/* nothing to do here: start, stop, DMA mode, mute off */
void pc_SpuStart(void) {}
void pc_SpuQuit(void) {}
u32 pc_SpuSetTransferMode(u32 mode) { return mode; }
u32 pc_SpuSetMute(u32 on) { return on; }

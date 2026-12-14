/* The sound without the game (soundtest.sh). The disc's music must come out of the mixer unchanged but for
 * its volume, at normal speed and in fast forward; a movie's sound keeps its speed and its place; then the sound card plays silence, and it is counted how
 * often it ran out of data. Prints "0 wrong". */
#include "../../port/sound.c"

volatile int game_speed = 1;
int music_takes(int track) { (void)track; return 0; }
void music_start(int go_on) { (void)go_on; }
int music_next(s32 *l, s32 *r) { (void)l; (void)r; return 0; }
void music_init(void) {}
u32 rt_watch;
void rt_watch_hit(u32 a, u32 v) { (void)a; (void)v; }
u32 rt_io_read(u32 a, int n) { (void)a; (void)n; return 0; }
void rt_io_write(u32 a, u32 v, int n) { (void)a; (void)v; (void)n; }

static int wrong;

static void compare(int speed, int volume)
{
    static s16 out[RATE * 2], real[RATE * 2 + PER_SECTOR * 2];
    int worst = 0, peak = 0;
    sound_cd_volume(volume, volume);
    sound_music_play(tracks[1].start + 75 * 30, 0);
    for (int i = 0; i < 100; i++)
        mix(out + i * PART * 2, PART, speed);
    for (u32 i = 0; i < 75; i++)
        read_sector(tracks[1].start + 75 * 30 + i, (u8 *)real + i * RAW);
    for (int i = 0; i < RATE * 2; i++) {
        int d = abs(out[i] - real[i] * volume / 0x80);
        worst = d > worst ? d : worst;
        peak = abs(real[i]) > peak ? abs(real[i]) : peak;
    }
    printf("speed %d, volume %d: up to %d beside the disc's (its loudest %d)\n", speed, volume, worst, peak);
    wrong += worst > 4 || peak < 1000;
    sound_music_stop();
}

/* Fast forward: until the first jump a movie sounds as ever, and it stays with the pictures (150 sectors a second) */
static void movie(void)
{
    enum { START = 27600 + 3000, SECONDS = 4 };
    static s16 out[2][RATE * SECONDS * 2];
    int peak = 0;
    for (int k = 0; k < 2; k++) {
        int speed = k ? 3 : 1, at;
        sound_movie(tracks[0].start + START, tracks[0].start + START + 4000);
        for (int i = 0; i < 100 * SECONDS; i++)
            mix(out[k] + i * PART * 2, PART, speed);
        at = (int)(movie_lba - tracks[0].start) - START;
        printf("movie, speed %d: sector %d after %d s, should be %d\n", speed, at, SECONDS, 150 * speed * SECONDS);
        wrong += abs(at - 150 * speed * SECONDS) > 100;
        sound_movie(0, 0);
    }
    for (int i = 0; i < 2 * RATE * SECONDS; i++)
        peak = abs(out[0][i]) > peak ? abs(out[0][i]) : peak;
    int same = !memcmp(out[0], out[1], 5000 * 4);
    printf("movie: loudest %d, the same until the first jump: %d\n", peak, same);
    wrong += !same || peak < 1000;
}

/* Minimized or not in use: silence, and afterwards the music goes on from where it was */
static void minimized(void)
{
    static s16 out[3][PART * 2], whole[2][PART * 2];
    int loud = 0;
    u32 lba;
    for (int i = 0; i < 2; i++) {
        if (!i)
            sound_music_play(tracks[1].start + 75 * 30, 0);
        mix(whole[i], PART, 1);
    }
    sound_music_play(tracks[1].start + 75 * 30, 0);
    mix(out[0], PART, 1);
    sound_silent = 1;
    Voice before = voices[0]; /* an effect that plays must not be heard either */
    voices[0] = (Voice){.left = 0x3FFF, .right = 0x3FFF, .on = 1, .samples = {20000, 20000, 20000, 20000}};
    for (int i = 0; i < 300; i++) {
        mix(out[1], PART, 1);
        for (int k = 0; k < PART * 2; k++)
            loud += out[1][k] != 0;
    }
    int plays = sound_music_playing(&lba);
    sound_silent = 0;
    Voice still = voices[0];
    int heard = abs(voice_sample(&still)) > 1000; /* it was there to be heard */
    voices[0] = before;
    mix(out[2], PART, 1);
    int good = !loud && heard && plays == 1 && !memcmp(out[0], whole[0], sizeof out[0]) && !memcmp(out[2], whole[1], sizeof out[0]);
    printf("minimized: %d samples not silent, %s\n", loud, good ? "then it goes on" : "WRONG");
    wrong += !good;
    sound_music_stop();
}

int wmain(int argc, wchar_t **argv)
{
    int seconds = argc > 3 ? _wtoi(argv[3]) : 10;
    InitializeCriticalSection(&lock);
    init_curve();
    sound_set_tracks(argv + 1, 2);
    compare(1, 0x60);
    compare(1, 0x7F);
    compare(3, 0x60);
    movie();
    minimized();
    device = 1;
    CreateThread(NULL, 0, player, NULL, 0, NULL);
    Sleep(1000); /* the start */
    LONG before = sound_dry;
    for (int speed = 1; speed <= 3; speed += 2) {
        game_speed = speed;
        before = sound_dry;
        Sleep((DWORD)seconds * 1000);
        printf("speed %d: out of data %ld times in %d s, device %d\n", speed, sound_dry - before, seconds, device);
        wrong += sound_dry != before;
    }
    printf("%d wrong\n", wrong);
    return wrong != 0;
}

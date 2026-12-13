/* The sound without the game (soundtest.sh). The disc's music must come out of the mixer unchanged but for
 * its volume, at normal speed and in fast forward; then the sound card plays silence, and it is counted how
 * often it ran out of data. Prints "0 wrong". */
#include "../../port/sound.c"

volatile int game_speed = 1;
int music_takes(int track) { (void)track; return 0; }
void music_start(int go_on) { (void)go_on; }
int music_next(s32 *l, s32 *r) { (void)l; (void)r; return 0; }
int music_previewing(void) { return 0; }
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
    sound_music_play(tracks[0].start + 75 * 30, 0);
    for (int i = 0; i < 100; i++)
        mix(out + i * PART * 2, PART, speed);
    for (u32 i = 0; i < 75; i++)
        read_sector(tracks[0].start + 75 * 30 + i, (u8 *)real + i * RAW);
    for (int i = 0; i < RATE * 2; i++) {
        int d = abs(out[i] - real[i] * volume / 0x80);
        worst = d > worst ? d : worst;
        peak = abs(real[i]) > peak ? abs(real[i]) : peak;
    }
    printf("speed %d, volume %d: up to %d beside the disc's (its loudest %d)\n", speed, volume, worst, peak);
    wrong += worst > 4 || peak < 1000;
    sound_music_stop();
}

int wmain(int argc, wchar_t **argv)
{
    int seconds = argc > 2 ? _wtoi(argv[2]) : 10;
    InitializeCriticalSection(&lock);
    init_curve();
    sound_set_tracks(argv + 1, 1);
    compare(1, 0x60);
    compare(1, 0x7F);
    compare(3, 0x60);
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

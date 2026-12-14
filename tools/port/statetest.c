/* Save and load state with the whole program, but with test_main in place of the game's main(): statetest.sh.
 * A saved state must come back exactly, in the same run and in another one, with the code going on where it was;
 * and nothing in it may be an address of Windows or of malloc, which the next run does not have. */
#include "vars.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

extern char state_data_begin[], state_data_end[], state_bss_begin[], state_bss_end[];
extern volatile int state_wanted;
extern u16 gpu_vram[512][1024];
extern u32 rt_vblank_count_cycles(void);
s32 pc_VSync(s32 mode);
u32 rt_enter_c(void *fn, const uptr *args);
u32 rt_c_to_pc(void *fn, u32 addr, const uptr *args);
u32 host_stack_end(void);
u32 pc_SpuSetTransferStartAddr(u32 addr);
u32 pc_SpuWrite(u32 data, u32 size);
void pc_SpuSetCommonAttr(u32 a);
void sound_music_play(u32 lba, double delay);
void sound_track_place(int number, u32 *start, u32 *end);
int sound_music_playing(u32 *lba);
void port_rival_set(s32 player, s32 rival);
s32 port_rival(s32 player);
s32 port_rival_wear(s32 player, s32 rider, s32 jacket, s32 trousers);
u8 *port_rival_show(s32 rival);
void port_rival_portrait(s32 rival);
u8 *port_rival_model(s32 player, u8 *loaded);
void port_boss_dress(s32 jacket);
u32 *port_guest_award(void);
s32 port_suit(s32 who, s32 n, u32 **upper, u32 **lower, u8 **shape);
s32 port_own_boards_find(void);
s32 port_other_boards(void);
s32 port_other_loading(s32 random);
void port_unit_labels(void);
void port_speed_picture(void);
const u8 *movie_still(const char *name, u32 n);
void gpu_gp0(u32 w);
int mc_open(const char *dev, u32 flags);
int mc_close(int fd);

/* not part of a state: what the test knows */
PC_OWN static int wrong, loads, where;
PC_OWN static int another_run;
#define CHECK(what) do { if (!(what)) { wrong++; printf("wrong: %s (line %d)\n", #what, __LINE__); } } while (0)

static int passed; /* part of it */
static u32 model_sum;

static u32 sum(const void *p, u32 n)
{
    u32 h = 0x811C9DC5u;
    for (u32 i = 0; i < n; i++)
        h = (h ^ ((const u8 *)p)[i]) * 0x01000193u;
    return h;
}

/* Everything that keeps files and pictures for later is used once */
static void use_all(void)
{
    u32 *a, *b;
    u8 *shape;
    for (int r = 4; r <= 6; r++) {
        port_rival_show(r);
        port_rival_portrait(r);
    }
    static u8 loaded[0xABE0];
    for (int r = 4; r <= 9; r++) {
        port_rival_set(0, r);
        port_rival_wear(0, 0, 1, 1);
        if (r > 6)
            port_rival_model(0, loaded);
        port_guest_award();
    }
    port_boss_dress(1);
    port_boss_dress(0);
    port_suit(2, 0, &a, &b, &shape);
    port_own_boards_find();
    port_other_boards();
    port_other_loading(0);
    port_unit_labels();
    port_speed_picture();
    movie_still("\\MOVIE\\STAFFA.STR;1", 20);
    gpu_gp0(0x80000000);
    gpu_gp0(0);
    gpu_gp0(16);
    gpu_gp0(1 << 16 | 1);
}

static u32 clothes_sum(void)
{
    port_boss_dress(1);
    port_rival_portrait(4);
    return sum(gpu_vram, sizeof gpu_vram) ^ sum(port_rival_show(5), 0x4000);
}

/* Is it an address that Windows has given? */
static void look_for_addresses(const char *name, uptr from, uptr to)
{
    int found = 0;
    for (uptr p = (from + 7) & ~(uptr)7; p + 8 <= to; p += 8) {
        u64 v = *(const u64 *)p;
        MEMORY_BASIC_INFORMATION m;
        if (v < 0x100000000u || v >> 47 || !VirtualQuery((void *)v, &m, sizeof m) || m.State != MEM_COMMIT)
            continue;
        if (found++ < 12)
            printf("wrong: %s has an address of Windows at %08llX: %llX\n", name, p, v);
    }
    wrong += found;
}

static u8 *ram(u32 at) { return (u8 *)(uptr)(0x80000000u + at); }

static void fill(u32 seed)
{
    for (u32 i = 0x50000; i < RAM_SIZE; i += 4)
        *(u32 *)(void *)ram(i) = seed = seed * 1103515245u + 12345;
    memcpy(rt_scratch, ram(0x100000), 0x400);
    memcpy(gpu_vram, ram(0x80000), sizeof gpu_vram);
    memcpy(game_packets, ram(0x90000), GAME_PACKETS);
    pc_SpuSetTransferStartAddr(0x2000);
    pc_SpuWrite(0x80100000u, 0x10000);
}

static u32 all_sum(void)
{
    return sum(ram(0x50000), RAM_SIZE - 0x50000) ^ sum(rt_scratch, 0x400) * 3 ^ sum(gpu_vram, sizeof gpu_vram) * 5 ^
           sum(game_packets, GAME_PACKETS) * 7;
}

static void frame(void)
{
    static const uptr none[16];
    rt_c_to_pc((void *)pc_VSync, 0x80000000u, none);
}

/* On the game's stack, as the game's code: with things on the stack and in registers */
static u32 deep(u32 n, double x)
{
    volatile u32 here[50];
    u32 a = n * 3, b = n ^ 0x55, c = n + 1000, d = n * n;
    double y = x * 1.5, z = x + 0.25;
    for (u32 i = 0; i < 50; i++)
        here[i] = i * n;
    if (n) {
        u32 r = deep(n - 1, x + 1);
        for (u32 i = 0; i < 50; i++)
            CHECK(here[i] == i * n);
        CHECK(a == n * 3 && b == (n ^ 0x55) && c == n + 1000 && d == n * n && y == x * 1.5 && z == x + 0.25);
        return r + 1;
    }
    use_all();
    look_for_addresses(".data", (uptr)state_data_begin, (uptr)state_data_end);
    /* (below what is in use, the game's stack has what Windows left there) */
    look_for_addresses(".bss", (uptr)state_bss_begin, (uptr)game_stack);
    look_for_addresses("the game's stack", (uptr)__builtin_frame_address(0), (uptr)game_stack + GAME_STACK);
    look_for_addresses(".bss", (uptr)game_stack + GAME_STACK, (uptr)state_bss_end);
    model_sum = clothes_sum();
    port_rival_set(0, 5);
    fill(1);
    u32 whole = all_sum(), lba, song, other, end;
    sound_track_place(4, &song, &end);
    sound_track_place(9, &other, &end);
    sound_music_play(song, 0);
    frame();
    passed = 1;
    where = 1;
    CHECK(whole == all_sum());
    state_wanted = 1;
    frame(); /* the state is this moment */
    CHECK(passed == 1 && whole == all_sum() && port_rival(0) == 5);
    CHECK(sound_music_playing(&lba) && lba > song && lba < song + 20);
    if (loads < 3 && !another_run) { /* other things happen, then back */
        loads++;
        passed = 7;
        port_rival_set(0, 0);
        fill(2 + (u32)loads);
        sound_music_play(other, 0);
        for (int i = 0; i < loads * 5; i++)
            frame();
        CHECK(whole != all_sum());
        state_wanted = 2;
        frame();
        CHECK(!"the state was loaded");
    }
    CHECK(another_run || loads == 3);
    for (int i = 0; i < 30; i++)
        frame();
    memset(gpu_vram, 0, sizeof gpu_vram);
    u32 now = clothes_sum();
    memset(gpu_vram, 0, sizeof gpu_vram);
    CHECK(now == clothes_sum());
    return 5;
}

static u32 begin(uptr n)
{
    return deep((u32)n, 2.5);
}

static void tell(void)
{
    printf("%s: %d wrong\n", another_run ? "another run" : "the same run", wrong);
    fflush(stdout);
    TerminateProcess(GetCurrentProcess(), wrong != 0);
}

void test_main(CPU *c)
{
    (void)c;
    another_run = getenv("CB2_STATETEST") && !strcmp(getenv("CB2_STATETEST"), "load");
    if (another_run) {
        void *other = malloc(12345678); /* so that malloc gives other addresses */
        CHECK(other != NULL);
        for (int i = 0; i < 3; i++)
            pc_VSync(0);
        int fd = mc_open("bu00:TEST", 1 << 16 | 0x200);
        CHECK(fd >= 0 && where == 0);
        state_wanted = 2; /* not while a file is open on the card */
        pc_VSync(0);
        CHECK(where == 0 && mc_close(fd) == fd);
        state_wanted = 2;
        pc_VSync(0);
        CHECK(!"the state was loaded");
        tell();
    }
    const uptr args[16] = {20};
    u32 r = rt_enter_c((void *)begin, args);
    CHECK(r == 25);
    tell();
}

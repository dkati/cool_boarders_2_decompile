/* Runs the original (recompiled) and the PC version of each libgte function with the same random
 * input and compares the result, the memory and all GTE registers. Built by gtetest.sh. */
#include <windows.h>
#include "../../port/gte.c"
#include "gtetest.h"
#include <stdio.h>
#include <stdlib.h>

u64 rt_cycles, rt_next_due = ~0ull;
u32 rt_last_loop, rt_watch;
volatile int rt_irq_pending;
void ovr_ClearOTagR(CPU *c) { (void)c; }
void rt_fn_enter(u32 a) { (void)a; }
void rt_service_irq(void) {}
void rt_loop_check(void) {}
void rt_watch_hit(u32 a, u32 v) { (void)a; (void)v; }
u32 rt_io_read(u32 a, int n) { (void)a; (void)n; return 0; }
void rt_io_write(u32 a, u32 v, int n) { (void)a; (void)v; (void)n; }
void rt_call(CPU *c, u32 a) { (void)c; printf("call to %08X\n", a); }
void rt_fell_off(CPU *c, u32 a) { (void)c; printf("fell off at %08X\n", a); }
void rt_break(CPU *c, u32 pc, u32 code) { (void)c; (void)pc; (void)code; }
void rt_syscall(CPU *c, u32 pc) { (void)c; (void)pc; }
void rt_bad_insn(CPU *c, u32 pc, u32 w) { (void)c; (void)pc; (void)w; }

#define BUF 0x80100000u
enum { SLOT = 0x40, BUF_SIZE = SLOT * 16, SP_AT = 0x1F0000, AREA = 0x800, /* the special arguments' place */
       G_AT = 0x58A00, G_SIZE = 0x2200, /* libgs's variables */
       FRAME = 0x5AB38 };

static u32 seed = 1;
static u32 rnd(void)
{
    seed ^= seed << 13;
    seed ^= seed >> 17;
    seed ^= seed << 5;
    return seed;
}
static u32 any_size(void) /* a number of any magnitude and sign */
{
    u32 v = rnd() >> (rnd() & 31);
    return rnd() & 1 ? -v : v;
}

static void load_elf(const char *path)
{
    FILE *f = fopen(path, "rb");
    static u8 b[4 << 20];
    if (!f || !fread(b, 1, sizeof b, f))
        exit(printf("cannot read %s\n", path));
    u32 ph = *(u32 *)(b + 28);
    for (int i = 0; i < *(u16 *)(b + 44); i++) {
        u32 *p = (u32 *)(b + ph + 32 * i);
        if (p[0] == 1)
            memcpy(rt_ram + (p[2] & 0x1FFFFF), b + p[1], p[4]);
    }
    fclose(f);
}

static void random_state(int wild)
{
    for (int i = 0; i < 31; i++)
        gte_write_data(0, i, rnd());
    for (int i = 0; i < 31; i++)
        gte_write_ctrl(0, i, rnd());
    u16 *m = (u16 *)(rt_ram + 0x100000);
    for (int i = 0; i < BUF_SIZE / 2; i++)
        m[i] = wild ? rnd() : (s32)(rnd() % 4000) - 2000;
    if (!wild) { /* a camera that sees the points */
        for (int i = 0; i < 5; i++)
            gte_write_ctrl(0, i, i % 2 ? 0 : 4096);
        for (int i = 5; i < 8; i++)
            gte_write_ctrl(0, i, i == 7 ? 3000 + rnd() % 8000 : 0);
        gte_write_ctrl(0, 24, 160 << 16);
        gte_write_ctrl(0, 25, 120 << 16);
        gte_write_ctrl(0, 26, 200 + rnd() % 300);
        gte_write_ctrl(0, 29, 341);
        gte_write_ctrl(0, 30, 256);
    } else if (rnd() & 1) { /* words of any size */
        for (int i = 0; i < BUF_SIZE / 4; i++)
            ((u32 *)m)[i] = any_size();
    }
}

/* The model functions: some random faces, then the packets up to the returned end, the ordering
 * table and the GTE registers must be the same. Not compared: the colour registers (6, 20-22),
 * which the PS1 versions also load for faces they do not draw. */
enum { FACES = 8, T_FACE = 0x100000, T_VERT = 0x110000, T_NORM = 0x110008, T_OUT = 0x103000,
       T_OTS = 0x104000, T_OT = 0x105000, OT_SIZE = 0x2000, T_SIZE = T_OT + OT_SIZE - T_FACE };

static int test_model(const Test *f, int rounds)
{
    static CPU start, a, b;
    static u32 d0[32], k0[32], da[32], ka[32];
    static u8 m0[T_SIZE], ma[T_SIZE];
    u8 *mem = rt_ram + T_FACE;
    int bad = 0, drawn = 0, faces = 0, lit = f->sig[0] == 'L';
    for (int i = 0; i < 0x40004; i++) /* every vertex number is a good one */
        ((s16 *)(rt_ram + T_VERT))[i] = (s32)(rnd() % 4000) - 2000;
    for (int n = 0; n < rounds; n++) {
        random_state(n % 8 == 0);
        for (int i = 0; i < T_SIZE / 4; i++)
            ((u32 *)mem)[i] = rnd();
        u32 *ots = (u32 *)(rt_ram + T_OTS);
        ots[1] = 0x80000000u + T_OT;
        ots[2] = rnd() % 3 ? 0 : rnd() % 64;
        *(u32 *)(rt_ram + 0x5A7A8) = rnd() & 1;
        memset(&start, 0, sizeof start);
        u32 count = rnd() % (FACES + 1), args[7] = { 0x80000000u + T_FACE, 0x80000000u + T_VERT };
        int i = 2;
        if (lit)
            args[i++] = 0x80000000u + T_NORM;
        args[i++] = 0x80000000u + T_OUT;
        args[i++] = count;
        args[i++] = 5 + rnd() % 4;
        args[i++] = 0x80000000u + T_OTS;
        start.r[29] = 0x80000000u + SP_AT;
        while (i--)
            if (i < 4)
                start.r[4 + i] = args[i];
            else
                MEM_SW(start.r[29] + 4 * i, args[i]);
        memcpy(d0, d, sizeof d0);
        memcpy(k0, k, sizeof k0);
        memcpy(m0, mem, T_SIZE);
        a = b = start;
        f->orig(&a);
        memcpy(da, d, sizeof da);
        memcpy(ka, k, sizeof ka);
        memcpy(ma, mem, T_SIZE);
        memcpy(d, d0, sizeof d0);
        memcpy(k, k0, sizeof k0);
        memcpy(mem, m0, T_SIZE);
        f->ours(&b);
        u32 end = a.r[2] - 0x80000000u, why = a.r[2] != b.r[2];
        if (!why && end > T_OUT)
            why |= (memcmp(rt_ram + T_OUT, ma + T_OUT - T_FACE, end - T_OUT) != 0) << 1;
        why |= (memcmp(rt_ram + T_OT, ma + T_OT - T_FACE, OT_SIZE) != 0) << 2;
        for (int r = 0; r < 32; r++)
            if (k[r] != ka[r] || (d[r] != da[r] && r != 6 && (r < 20 || r > 22)))
                why |= 8;
        drawn += end - T_OUT;
        faces += count;
        if (why && !bad++) {
            printf("%s: round %d differs in%s%s%s%s; %u faces, end %08X, ours %08X\n", f->name, n, why & 1 ? " result" : "",
                   why & 2 ? " packets" : "", why & 4 ? " table" : "", why & 8 ? " GTE" : "", count, a.r[2], b.r[2]);
            for (u32 x = T_OUT; x < end && x < T_OUT + 0x60; x += 4)
                printf("  %02X: %08X %08X\n", x - T_OUT, *(u32 *)(ma + x - T_FACE), *(u32 *)(rt_ram + x));
            for (int r = 0; r < 32; r++)
                if (d[r] != da[r] || k[r] != ka[r])
                    printf("  reg %d: data %08X ours %08X, control %08X ours %08X\n", r, da[r], d[r], ka[r], k[r]);
        }
    }
    printf("%-28s %s", f->name, bad ? "DIFFERENT" : "ok");
    if (bad)
        printf(" %d of %d", bad, rounds);
    printf(" (%d faces, %d bytes drawn)\n", faces, drawn);
    return bad != 0;
}

/* The functions for faces near the camera. One area of memory has everything they read and write;
 * only the packets behind the returned end and the return addresses that the PS1 code keeps in
 * the work area are not compared. */
void orig_InitClip(CPU *c);
void ovr_InitClip(CPU *c);
enum { N_FACE = 0x100000, N_WORK = 0x100800, N_OTS = 0x100E00, N_OT = 0x101000, N_OUT = 0x103000,
       N_SIZE = 0x8000, N_VERT = 0x110000, WORK_LEVELS = 4 };

static int test_near(const Test *f, int rounds)
{
    static CPU start, a, b;
    static u32 d0[32], k0[32], da[32], ka[32];
    static u8 m0[N_SIZE], ma[N_SIZE];
    u8 *mem = rt_ram + N_FACE;
    int bad = 0, kind = f->sig[0];
    long long total = 0;
    for (int i = 0; i < 0x40004; i++)
        ((s16 *)(rt_ram + N_VERT))[i] = (s32)(rnd() % 4000) - 2000;
    if (rounds > 20000)
        rounds = 20000;
    for (int n = 0; n < rounds; n++) {
        u32 args[10], count, screen = 200 + rnd() % 300;
        random_state(0);
        gte_write_ctrl(0, 26, screen);
        for (int i = 0; i < N_SIZE / 4; i++)
            ((u32 *)mem)[i] = rnd();
        memset(&start, 0, sizeof start);
        start.r[28] = 0x80050274; /* gp */
        start.r[29] = 0x80000000u + SP_AT;
        *(u32 *)(rt_ram + 0x5A7A8) = rnd() & 1;
        if (kind == 'C') {
            count = f->sig[1] - '0';
            u32 init[6] = { 0x80000000u + N_WORK, 320, 240, screen, rnd() % 1000, 2000 + rnd() % 8000 };
            gte_write_ctrl(0, 7, rnd() % 3000);
            for (int i = 0; i < 6; i++)
                if (i < 4)
                    start.r[4 + i] = init[i];
                else
                    MEM_SW(start.r[29] + 4 * i, init[i]);
            a = b = start;
            orig_InitClip(&a);
            ovr_InitClip(&b);
            for (u32 i = 0; i < count; i++)
                args[i] = i < 3 ? 0x80000000u + N_VERT + 8 * (rnd() & 0xFFFF) : 0x80000000u + N_FACE + 16 * i;
        } else {
            u32 *w = (u32 *)(rt_ram + N_WORK), *ots = (u32 *)(rt_ram + N_OTS);
            count = kind == 'D' ? 2 : 8;
            w[0] = 1 + rnd() % 3;
            w[1] = 320;
            w[2] = 240;
            ots[1] = 0x80000000u + N_OT;
            ots[2] = rnd() % 64;
            if (rnd() % 4 == 0)
                gte_write_ctrl(0, 7, rnd() % 3000);
            if (kind == 'D') {
                args[0] = 0x80000000u + N_OUT;
                args[1] = 0x80000000u + N_WORK;
                w[5] = 0x80000000u + N_OT;
                for (int i = 0; i < 3; i++) {
                    u32 *v = w + 6 + 6 * i;
                    for (int j = 0; j < 4; j++)
                        ((s16 *)v)[j] = (s32)(rnd() % 4000) - 2000;
                    ((s16 *)v)[8] = (s32)(rnd() % 700) - 200;
                    ((s16 *)v)[9] = (s32)(rnd() % 600) - 200;
                    v[5] = rnd() % 1000;
                    w[24 + 18 + i] = 0x80000000u + N_WORK + 24 + 24 * i;
                }
            } else {
                args[0] = 0x80000000u + N_FACE;
                args[1] = 0x80000000u + N_VERT;
                args[2] = 0x80000000u + N_VERT + 8;
                args[3] = 0x80000000u + N_OUT;
                args[4] = rnd() % 3;
                args[5] = 5 + rnd() % 4;
                args[6] = 0x80000000u + N_OTS;
                args[7] = 0x80000000u + N_WORK;
            }
        }
        for (u32 i = 0; i < count; i++)
            if (i < 4)
                start.r[4 + i] = args[i];
            else
                MEM_SW(start.r[29] + 4 * i, args[i]);
        memcpy(d0, d, sizeof d0);
        memcpy(k0, k, sizeof k0);
        memcpy(m0, mem, N_SIZE);
        a = b = start;
        f->orig(&a);
        memcpy(da, d, sizeof da);
        memcpy(ka, k, sizeof ka);
        memcpy(ma, mem, N_SIZE);
        memcpy(d, d0, sizeof d0);
        memcpy(k, k0, sizeof k0);
        memcpy(mem, m0, N_SIZE);
        f->ours(&b);
        if (kind != 'C')
            for (int i = 0; i < WORK_LEVELS; i++) {
                u32 at = N_WORK + 96 + 88 * i + 84;
                memcpy(rt_ram + at, ma + at - N_FACE, 4);
            }
        u32 why = a.r[2] != b.r[2], x = 0;
        while (x < N_SIZE && mem[x] == ma[x])
            x++;
        why |= (x < N_SIZE) << 1;
        why |= (memcmp(d, da, sizeof da) || memcmp(k, ka, sizeof ka)) << 2;
        total += kind == 'C' ? a.r[2] : a.r[2] - 0x80000000u - N_OUT;
        if (why && !bad++) {
            printf("%s: round %d differs in%s%s%s; result %08X, ours %08X\n", f->name, n, why & 1 ? " result" : "",
                   why & 2 ? " memory" : "", why & 4 ? " GTE" : "", a.r[2], b.r[2]);
            if (why & 2)
                printf("  first at %06X (work area + %X): %08X %08X\n", N_FACE + x, x - (N_WORK - N_FACE),
                       *(u32 *)(ma + (x & ~3)), *(u32 *)(mem + (x & ~3)));
            for (int r = 0; r < 32; r++)
                if (d[r] != da[r] || k[r] != ka[r])
                    printf("  reg %d: data %08X ours %08X, control %08X ours %08X\n", r, da[r], d[r], ka[r], k[r]);
        }
    }
    printf("%-28s %s", f->name, bad ? "DIFFERENT" : "ok");
    if (bad)
        printf(" %d of %d", bad, rounds);
    printf(kind == 'C' ? " (%lld corners)\n" : " (%lld bytes drawn)\n", total);
    return bad != 0;
}

/* A special argument of a libgs function, in the area behind the buffers. */
static u32 special(int letter)
{
    u32 *w = (u32 *)(rt_ram + 0x100000 + BUF_SIZE), at = BUF + BUF_SIZE;
    static const u8 codes[] = { 0x20, 0x21, 0x24, 0x25, 0x28, 0x29, 0x2C, 0x2D, 0x30, 0x31, 0x34, 0x35, 0x38, 0x39, 0x3C, 0x3D };
    if (letter == 'c') { /* up to 5 coordinate systems of 80 bytes, some with a ready result */
        int n = 1 + rnd() % 5;
        u32 frame = *(u32 *)(rt_ram + FRAME) = 5;
        for (int i = 0; i < n; i++) {
            w[i * 20] = rnd() % 3 == 0 ? 0 : rnd() & 1 ? frame : 4;
            for (int j = 1; j < 18; j++)
                w[i * 20 + j] = rnd();
            w[i * 20 + 18] = i + 1 < n ? at + 80 * (i + 1) : 0;
        }
    }
    if (letter == 'w')
        for (int i = 0; i < AREA / 4; i++)
            w[i] = rnd() % 3;
    if (letter == 'm') {
        w[4] = w[11] = w[18] = at + 0x80; /* the faces of three objects */
        w[5] = rnd() % 20, w[12] = rnd() % 20, w[19] = rnd() % 20;
        u32 code = 0x20, flags = 0;
        for (int i = 0x20; i < AREA / 4; i++) {
            if (rnd() % 12 == 0)
                code = codes[rnd() & 15] | (rnd() & 2), flags = rnd() & 0xFF;
            w[i] = code << 24 | flags << 16 | (rnd() & 0xFFFF);
        }
    }
    return at;
}

int main(int argc, char **argv)
{
    int rounds = argc > 2 ? atoi(argv[2]) : 100000, failed = 0;
    static CPU start, a, b;
    static u32 d0[32], k0[32], da[32], ka[32];
    static u8 m0[BUF_SIZE + AREA], ma[BUF_SIZE + AREA], g0[G_SIZE], ga[G_SIZE];
    if (VirtualAlloc((void *)0x80000000u, RAM_SIZE, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE) != rt_ram)
        return printf("no memory at 0x80000000\n");
    load_elf(argv[1]);
    for (int t = 0; t < test_count; t++) {
        const Test *f = &tests[t];
        if (f->sig[0] == 'U' || f->sig[0] == 'L') {
            failed += test_model(f, rounds);
            continue;
        }
        if (strchr("CDT", f->sig[0])) {
            failed += test_near(f, rounds);
            continue;
        }
        int bad = 0, want_v0 = strchr(f->sig, 'r') != 0, globals = strchr(f->sig, 'g') != 0, front = 0;
        for (int n = 0; n < rounds; n++) {
            random_state(n % 2);
            if (globals)
                for (int i = 0; i < G_SIZE / 4; i++)
                    ((u32 *)(rt_ram + G_AT))[i] = rnd();
            memset(&start, 0, sizeof start);
            for (int i = 1; i < 32; i++)
                start.r[i] = rnd();
            start.r[29] = 0x80000000u + SP_AT;
            for (int i = 0; f->sig[i] && f->sig[i] != 'r' && f->sig[i] != 'g' && f->sig[i] != '-'; i++) {
                u32 v = BUF + SLOT * i;
                switch (f->sig[i]) {
                case 'q': if (rnd() % 4 == 0) v = BUF; break;
                case 'a': v = n < 65536 ? (u32)(n - 32768) : any_size(); break;
                case 'k': v = rnd() % 3; break;
                case 'c': case 'm': case 'w': v = special(f->sig[i]); break;
                case 'i': v = any_size(); break;
                case 'n': v = any_size() & 0x7FFFFFFF; break;
                case 's': v = (s16)any_size(); break;
                }
                if (i < 4)
                    start.r[4 + i] = v;
                else
                    MEM_SW(start.r[29] + 4 * i, v);
            }
            memcpy(d0, d, sizeof d0);
            memcpy(k0, k, sizeof k0);
            memcpy(m0, rt_ram + 0x100000, BUF_SIZE + AREA);
            if (globals)
                memcpy(g0, rt_ram + G_AT, G_SIZE);
            a = b = start;
            f->orig(&a);
            memcpy(da, d, sizeof da);
            memcpy(ka, k, sizeof ka);
            memcpy(ma, rt_ram + 0x100000, BUF_SIZE + AREA);
            if (globals) {
                memcpy(ga, rt_ram + G_AT, G_SIZE);
                memcpy(rt_ram + G_AT, g0, G_SIZE);
            }
            memcpy(d, d0, sizeof d0);
            memcpy(k, k0, sizeof k0);
            memcpy(rt_ram + 0x100000, m0, BUF_SIZE + AREA);
            f->ours(&b);
            front += (s32)a.r[2] > 0;
            int why = (want_v0 && a.r[2] != b.r[2]) | (memcmp(d, da, sizeof da) != 0) << 1
                    | (memcmp(k, ka, sizeof ka) != 0) << 2
                    | (memcmp(rt_ram + 0x100000, ma, BUF_SIZE + AREA)
                       || (globals && memcmp(rt_ram + G_AT, ga, G_SIZE))) << 3;
            if (why && !bad++) {
                printf("%s: round %d differs in%s%s%s%s; args %08X %08X %08X; v0 %08X, ours %08X\n", f->name,
                       n, why & 1 ? " result" : "", why & 2 ? " GTE-data" : "", why & 4 ? " GTE-control" : "",
                       why & 8 ? " memory" : "", start.r[4], start.r[5], start.r[6], a.r[2], b.r[2]);
                for (int i = 0; i < 32; i++)
                    if (d[i] != da[i] || k[i] != ka[i])
                        printf("  reg %d: data %08X ours %08X, control %08X ours %08X\n", i, da[i], d[i], ka[i], k[i]);
            }
        }
        printf("%-28s %s", f->name, bad ? "DIFFERENT" : "ok");
        if (bad)
            printf(" %d of %d", bad, rounds);
        if (strstr(f->name, "Nclip"))
            printf(" (%d%% front faces)", (int)(100.0 * front / rounds));
        printf("\n");
        failed += bad != 0;
    }
    printf("%d functions, %d different\n", test_count, failed);
    return failed != 0;
}

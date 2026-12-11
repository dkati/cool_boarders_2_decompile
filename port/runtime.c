/* PC runtime: RAM, hardware register stubs, BIOS calls, function lookup, and
 * main(), which loads the game's executable from disc/ and starts it. */
#include "runtime.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

#include "main_funcs.h"

u8 rt_ram[RAM_SIZE];
u32 rt_watch = 0xFFFFFFFF;
void rt_dump_trace(void);

CPU *rt_cpu;

void rt_watch_hit(u32 addr, u32 value)
{
    fprintf(stderr, "watch: store %08X to %08X\n", value, addr);
    if (rt_cpu)
        for (int i = 0; i < 32; i += 4)
            fprintf(stderr, "  r%-2d %08X %08X %08X %08X\n", i, rt_cpu->r[i], rt_cpu->r[i + 1],
                    rt_cpu->r[i + 2], rt_cpu->r[i + 3]);
    rt_dump_trace();
}
u8 rt_scratch[0x400];

extern const FuncEntry main_func_table[];
extern const int main_func_count;

/* ---- tracing: ring buffer of the last functions entered -------------------- */
#define TRACE_N 64
static u32 trace_buf[TRACE_N];
static unsigned trace_pos;
int rt_verbose = 1;

void rt_fn_enter(u32 addr)
{
    trace_buf[trace_pos++ % TRACE_N] = addr;
}

extern const OverlayInfo *const rt_overlays[];
extern const int rt_overlay_count;

static const FuncEntry *search(const FuncEntry *t, int n, u32 addr)
{
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        u32 a = t[mid].addr;
        if (a == addr)
            return &t[mid];
        if (a < addr)
            lo = mid + 1;
        else
            hi = mid - 1;
    }
    return NULL;
}

/* which overlay is in RAM now: compare its signature windows */
const OverlayInfo *rt_current_overlay(void)
{
    static const OverlayInfo *last;
    if (last) {
        int ok = 1;
        for (int k = 0; k < 3 && ok; k++)
            ok = !memcmp(rt_ptr(last->sig_addr[k], 1), last->sig[k], 64);
        if (ok)
            return last;
    }
    for (int i = 0; i < rt_overlay_count; i++) {
        const OverlayInfo *o = rt_overlays[i];
        int ok = 1;
        for (int k = 0; k < 3 && ok; k++)
            ok = !memcmp(rt_ptr(o->sig_addr[k], 1), o->sig[k], 64);
        if (ok) {
            if (o != last && rt_verbose)
                fprintf(stderr, "overlay %s is loaded\n", o->name);
            return last = o;
        }
    }
    return NULL;
}

static const FuncEntry *find_func(u32 addr)
{
    addr |= 0x80000000u;
    if (addr >= 0x8005AB68u && addr < 0x80200000u) {
        const OverlayInfo *o = rt_current_overlay();
        return o ? search(o->table, o->count, addr) : NULL;
    }
    return search(main_func_table, main_func_count, addr);
}

const char *rt_func_name(u32 addr)
{
    const FuncEntry *f = find_func(addr);
    return f ? f->name : "?";
}

void rt_dump_trace(void)
{
    unsigned n = trace_pos < TRACE_N ? trace_pos : TRACE_N;
    fprintf(stderr, "last %u functions entered (oldest first):\n", n);
    for (unsigned i = trace_pos - n; i != trace_pos; i++) {
        u32 a = trace_buf[i % TRACE_N];
        fprintf(stderr, "  %08X %s\n", a, rt_func_name(a));
    }
}

void rt_fatal(CPU *c, const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    fprintf(stderr, "FATAL: ");
    vfprintf(stderr, fmt, ap);
    fprintf(stderr, "\n");
    va_end(ap);
    if (c) {
        for (int i = 0; i < 32; i += 4)
            fprintf(stderr, "  r%-2d %08X %08X %08X %08X\n", i, c->r[i], c->r[i + 1], c->r[i + 2],
                    c->r[i + 3]);
    }
    rt_dump_trace();
    if (getenv("CB2_DUMP")) {
        FILE *d = fopen(getenv("CB2_DUMP"), "wb");
        if (d) {
            fwrite(rt_ram, 1, RAM_SIZE, d);
            fclose(d);
        }
    }
    exit(1);
}

/* ---- hardware registers (0x1F80xxxx) -------------------------------------- */
static u32 io_regs[0x1000];
static u32 fake_counter;

u32 rt_io_read(u32 phys, int size)
{
    u32 off = phys - 0x1F801000;
    if (off < 0x1000) {
        switch (off & ~3u) {
        case 0x814: /* GPU status: always ready for commands / DMA / VRAM transfer */
            return 0x1C000000;
        case 0x100: case 0x110: case 0x120: /* root counter values */
            return (fake_counter += 16) & 0xFFFF;
        }
        u32 v = io_regs[off >> 2];
        if (size == 1)
            v = (v >> ((off & 3) * 8)) & 0xFF;
        else if (size == 2)
            v = (v >> ((off & 2) * 8)) & 0xFFFF;
        return v;
    }
    if (rt_verbose)
        fprintf(stderr, "io read %d at %08X\n", size, phys);
    return 0;
}

void rt_io_write(u32 phys, u32 value, int size)
{
    u32 off = phys - 0x1F801000;
    if (off < 0x1000) {
        if (off == 0x0B8 && size == 4 && (value & 0x01000000)) {
            /* DMA 3 (CD-ROM): copy the sector data at once and report it done */
            void cd_dma_read(u32 dst, u32 words);
            u32 bcr = io_regs[0x0B4 >> 2];
            u32 words = (bcr & 0xFFFF) * ((bcr >> 16) ? (bcr >> 16) : 1);
            cd_dma_read(io_regs[0x0B0 >> 2], words);
            value &= ~0x01000000u;
        }
        if (size == 4)
            io_regs[off >> 2] = value;
        else {
            u32 sh = (off & 3) * 8, mask = (size == 1 ? 0xFFu : 0xFFFFu) << sh;
            io_regs[off >> 2] = (io_regs[off >> 2] & ~mask) | ((value << sh) & mask);
        }
        return;
    }
    if (rt_verbose > 1)
        fprintf(stderr, "io write %d at %08X = %08X\n", size, phys, value);
}

/* ---- CPU system instructions ---------------------------------------------- */
void rt_syscall(CPU *c, u32 pc)
{
    (void)pc;
    switch (c->r[4]) {
    case 1: /* EnterCriticalSection */
        c->r[2] = 1;
        break;
    case 2: /* ExitCriticalSection */
        break;
    default:
        if (rt_verbose)
            fprintf(stderr, "syscall %u\n", c->r[4]);
    }
}

void rt_break(CPU *c, u32 pc, u32 code)
{
    rt_fatal(c, "break 0x%X at %08X", code, pc);
}

void rt_bad_insn(CPU *c, u32 pc, u32 word)
{
    rt_fatal(c, "unknown instruction %08X at %08X", word, pc);
}

u32 rt_cop0_read(CPU *c, int reg)
{
    return c->cop0[reg];
}

void rt_cop0_write(CPU *c, int reg, u32 v)
{
    c->cop0[reg] = v;
}

void rt_rfe(CPU *c)
{
    u32 sr = c->cop0[12];
    c->cop0[12] = (sr & ~0xFu) | ((sr >> 2) & 0xF);
}

void rt_fell_off(CPU *c, u32 addr)
{
    rt_fatal(c, "ran off the end of a function into %08X", addr);
}

/* ---- BIOS (calls through 0xA0 / 0xB0 / 0xC0 with the function number in t1) */
void bios_call(CPU *c, u32 table, u32 fn);

void rt_call(CPU *c, u32 addr)
{
    if (addr == 0xA0 || addr == 0xB0 || addr == 0xC0 || addr == 0x800000A0 ||
        addr == 0x800000B0 || addr == 0x800000C0) {
        bios_call(c, addr & 0xFF, c->r[9]);
        return;
    }
    const FuncEntry *f = find_func(addr);
    if (f) {
        f->fn(c);
        return;
    }
    rt_fatal(c, "call to unknown address %08X", addr);
}

/* ---- start-up ------------------------------------------------------------- */
static int load_exe(const char *path, u32 *pc, u32 *gp, u32 *sp)
{
    FILE *f = fopen(path, "rb");
    u8 hdr[0x800];
    if (!f)
        return 0;
    if (fread(hdr, 1, sizeof hdr, f) != sizeof hdr || memcmp(hdr, "PS-X EXE", 8)) {
        fclose(f);
        return 0;
    }
    u32 t_addr, t_size;
    memcpy(pc, hdr + 0x10, 4);
    memcpy(gp, hdr + 0x14, 4);
    memcpy(&t_addr, hdr + 0x18, 4);
    memcpy(&t_size, hdr + 0x1C, 4);
    memcpy(sp, hdr + 0x30, 4);
    size_t got = fread(rt_ram + (t_addr & (RAM_SIZE - 1)), 1, t_size, f);
    fclose(f);
    return got == t_size;
}

int main(int argc, char **argv)
{
    static CPU cpu;
    CPU *c = &cpu;
    rt_cpu = c;
    u32 pc, gp, sp;
    const char *exe = argc > 1 ? argv[1] : "disc/SCUS_943.58";
    if (getenv("CB2_WATCH"))
        rt_watch = (u32)strtoul(getenv("CB2_WATCH"), NULL, 16) & 0x1FFFFC;
    if (getenv("CB2_VERBOSE"))
        rt_verbose = atoi(getenv("CB2_VERBOSE"));

    if (!load_exe(exe, &pc, &gp, &sp)) {
        fprintf(stderr, "cannot load %s (run from the repository folder, with the game's "
                        "files extracted to disc/)\n", exe);
        return 1;
    }
    void plat_init(void);
    plat_init();
    c->r[28] = gp;
    c->r[29] = sp ? sp : 0x801FFFF0;
    c->r[30] = c->r[29];
    c->r[31] = 0;
    fprintf(stderr, "loaded %s, entry %08X (%s)\n", exe, pc, rt_func_name(pc));
    rt_call(c, pc);
    fprintf(stderr, "game returned from its entry point\n");
    rt_dump_trace();
    return 0;
}

/* PC runtime: RAM, hardware register stubs, BIOS calls, function lookup, and
 * main(), which loads the game's executable from disc/ and starts it. */
#include "runtime.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

#include "main_funcs.h"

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

extern const FuncEntry main_func_table[];
extern const int main_func_count;

/* ---- tracing: ring buffer of the last functions entered -------------------- */
#define TRACE_N 1024
static u32 trace_buf[TRACE_N];
static unsigned trace_pos;
int rt_verbose = 1;

void rt_tick(u32 cycles);

/* CB2_COUNT=addr,addr,... counts calls of those functions (printed at the end) */
static u32 count_addr[16];
static unsigned long count_n[16];
static int count_len = -1;

static void count_init(void)
{
    count_len = 0;
    const char *e = getenv("CB2_COUNT");
    while (e && *e && count_len < 16) {
        count_addr[count_len++] = (u32)strtoul(e, (char **)&e, 16);
        if (*e == ',')
            e++;
    }
}

void rt_print_counts(void)
{
    extern u32 rt_last_loop;
    fprintf(stderr, "last loop jump at %08X\n", rt_last_loop);
    for (int i = 0; i < count_len; i++)
        fprintf(stderr, "count %08X: %lu\n", count_addr[i], count_n[i]);
}

void rt_fn_enter(u32 addr)
{
    trace_buf[trace_pos++ % TRACE_N] = addr;
    rt_tick(120);
    if (count_len) {
        if (count_len < 0)
            count_init();
        for (int i = 0; i < count_len; i++)
            if (count_addr[i] == addr)
                count_n[i]++;
    }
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

/* hardware registers: see hw.c */

/* ---- CPU system instructions ---------------------------------------------- */
void rt_syscall(CPU *c, u32 pc)
{
    (void)pc;
    extern int rt_crit;
    switch (c->r[4]) {
    case 1: /* EnterCriticalSection */
        c->r[2] = !rt_crit;
        rt_crit = 1;
        break;
    case 2: /* ExitCriticalSection */
        rt_crit = 0;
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
    if (HOST_ADDR(addr)) {
        /* a hand-decompiled C function (passed around as a callback): call it
           with the argument registers and the stack arguments */
        u32 sp = c->r[29];
        typedef u32 (*CFuncN)(u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32, u32);
        c->r[2] = ((CFuncN)(uintptr_t)addr)(c->r[4], c->r[5], c->r[6], c->r[7], MEM_LW(sp + 16),
                                            MEM_LW(sp + 20), MEM_LW(sp + 24), MEM_LW(sp + 28),
                                            MEM_LW(sp + 32), MEM_LW(sp + 36), MEM_LW(sp + 40),
                                            MEM_LW(sp + 44));
        return;
    }
    const FuncEntry *f = find_func(addr);
    if (f) {
        f->fn(c);
        return;
    }
    rt_fatal(c, "call to unknown address %08X", addr);
}

/* hand-decompiled C calls recompiled code (or a library function) at addr:
   arguments 1-4 in a0-a3, 5-12 on the guest stack; returns v0. Callee-saved
   registers are kept by the recompiled callee itself; the stack is restored. */
u32 rt_c_to_guest(u32 addr, const u32 *args)
{
    CPU *c = rt_cpu;
    u32 sp = c->r[29], ra = c->r[31];
    c->r[29] = sp - 0x40;
    for (int i = 0; i < 4; i++) {
        c->r[4 + i] = args[i];
    }
    for (int i = 4; i < 12; i++)
        MEM_SW(c->r[29] + 4 * i, args[i]);
    c->r[31] = 0;
    rt_call(c, addr);
    c->r[29] = sp;
    c->r[31] = ra;
    return c->r[2];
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

/* ---- memory map and stack (see runtime.h) ---------------------------------- */
#include <windows.h>

static void map_memory(void)
{
    HANDLE m = CreateFileMappingA(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, RAM_SIZE, NULL);
    void *a = m ? MapViewOfFileEx(m, FILE_MAP_ALL_ACCESS, 0, 0, RAM_SIZE, (void *)0x80000000u) : NULL;
    void *b = m ? MapViewOfFileEx(m, FILE_MAP_ALL_ACCESS, 0, 0, RAM_SIZE, (void *)0xA0000000u) : NULL;
    void *s = VirtualAlloc((void *)0x1F800000u, 0x10000, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    if (a != (void *)0x80000000u || b != (void *)0xA0000000u || s != (void *)0x1F800000u) {
        fprintf(stderr, "cannot map PS1 memory at its addresses (%p %p %p)\n", a, b, s);
        exit(1);
    }
}

static int main_argc;
static char **main_argv;
static int main_result;
static int game_main(int argc, char **argv);

static void game_main_thunk(void)
{
    main_result = game_main(main_argc, main_argv);
}

/* run f on a stack at 0x6F000000 (inside the PC-memory window) */
static void run_on_host_stack(void (*f)(void))
{
    enum { STACK = 16 << 20 };
    u8 *stk = VirtualAlloc((void *)0x6E000000u, STACK, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    if (!stk) {
        fprintf(stderr, "cannot allocate the stack at 0x6E000000\n");
        exit(1);
    }
    u8 *top = stk + STACK - 64;
    __asm__ volatile("movl %%esp, %%esi\n\t"
                     "movl %0, %%esp\n\t"
                     "calll *%1\n\t"
                     "movl %%esi, %%esp"
                     :
                     : "r"(top), "r"(f)
                     : "esi", "eax", "ecx", "edx", "memory", "cc");
}

/* Hand-decompiled C that calls a PS1 code address through a pointer (an overlay
 * entry, a callback the game stored) jumps into PS1 RAM, which is not
 * executable: the fault is caught here and the call is redirected to
 * guest_call_trampoline, entered exactly as if it had been called (return
 * address and arguments on the stack), which runs the recompiled code. */
static volatile u32 trampoline_target;

static u32 guest_call_trampoline(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7,
                                 u32 a8, u32 a9, u32 a10, u32 a11)
{
    u32 addr = trampoline_target;
    u32 a[12] = {a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11};
    return rt_c_to_guest(addr, a);
}

static LONG WINAPI on_guest_jump(EXCEPTION_POINTERS *e)
{
    EXCEPTION_RECORD *r = e->ExceptionRecord;
    u32 at = (u32)(uintptr_t)r->ExceptionAddress;
    if (r->ExceptionCode == EXCEPTION_ACCESS_VIOLATION && r->NumberParameters >= 2 &&
        r->ExceptionInformation[0] == 8 && ((at >> 28) == 8 || (at >> 28) == 0xA)) {
        trampoline_target = at;
        e->ContextRecord->Eip = (DWORD)(uintptr_t)guest_call_trampoline;
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    return EXCEPTION_CONTINUE_SEARCH;
}

/* a crash (for example in hand-decompiled C): say where, then the call trace */
static LONG WINAPI on_crash(EXCEPTION_POINTERS *e)
{
    EXCEPTION_RECORD *r = e->ExceptionRecord;
    fprintf(stderr, "CRASH: exception %08lX at %p", r->ExceptionCode, r->ExceptionAddress);
    if (r->ExceptionCode == EXCEPTION_ACCESS_VIOLATION && r->NumberParameters >= 2)
        fprintf(stderr, " (%s %08lX)", r->ExceptionInformation[0] == 8 ? "execute" :
                r->ExceptionInformation[0] ? "write" : "read", (unsigned long)r->ExceptionInformation[1]);
    fprintf(stderr, "\n");
    rt_dump_trace();
    fflush(stderr);
    return EXCEPTION_EXECUTE_HANDLER;
}

int main(int argc, char **argv)
{
    SetUnhandledExceptionFilter(on_crash);
    AddVectoredExceptionHandler(1, on_guest_jump);
    map_memory();
    main_argc = argc;
    main_argv = argv;
    run_on_host_stack(game_main_thunk);
    return main_result;
}

static int game_main(int argc, char **argv)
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

/* PC runtime for the recompiled PS1 code: CPU registers, memory access, and the
 * hooks that the generated C (build/recomp/) calls. */
#pragma once
#include <stdint.h>
#include <string.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef int8_t s8;
typedef int16_t s16;
typedef int32_t s32;
typedef int64_t s64;
typedef uint64_t u64;
typedef uintptr_t uptr; /* a number as large as a pointer */

typedef struct CPU {
    u32 r[32];
    u32 hi, lo;
    u32 cop0[32];
} CPU;

#define ZERO c->r[0]
#define AT c->r[1]
#define V0 c->r[2]
#define V1 c->r[3]
#define A0 c->r[4]
#define A1 c->r[5]
#define A2 c->r[6]
#define A3 c->r[7]
#define T0 c->r[8]
#define T1 c->r[9]
#define T2 c->r[10]
#define T3 c->r[11]
#define T4 c->r[12]
#define T5 c->r[13]
#define T6 c->r[14]
#define T7 c->r[15]
#define S0 c->r[16]
#define S1 c->r[17]
#define S2 c->r[18]
#define S3 c->r[19]
#define S4 c->r[20]
#define S5 c->r[21]
#define S6 c->r[22]
#define S7 c->r[23]
#define T8 c->r[24]
#define T9 c->r[25]
#define K0 c->r[26]
#define K1 c->r[27]
#define GP c->r[28]
#define SP c->r[29]
#define FP c->r[30]
#define RA c->r[31]

typedef void (*RecompFunc)(CPU *c);
typedef struct FuncEntry {
    u32 addr;
    RecompFunc fn;
    const char *name;
} FuncEntry;

/* A recompiled overlay (all are loaded at the same address; the signature
   windows tell which one is in RAM) */
typedef struct OverlayInfo {
    const char *name;
    u32 text_start, text_end;
    const FuncEntry *table;
    int count;
    u32 sig_addr[3];
    u8 sig[3][64];
} OverlayInfo;

/* ---- memory --------------------------------------------------------------
 * 2 MB main RAM (mirrored through KUSEG/KSEG0/KSEG1) and the 1 KB scratchpad
 * are plain arrays; everything else (hardware registers, BIOS ROM) goes to the
 * slow path in memory.c. The PC is little-endian like the PS1, so words are
 * read directly. */
#define RAM_SIZE 0x200000
/* The port is a 64-bit program, but it keeps PS1 RAM at its real address
 * (0x80000000, also mirrored at 0xA0000000) and the scratchpad at 0x1F800000,
 * so a PS1 pointer is also a valid PC pointer: hand-decompiled C code can use
 * game data directly, with the same struct layouts. The program itself and its
 * stack live at 0x6xxxxxxx, an area the PS1 never uses; addresses there are
 * plain PC memory (HOST_ADDR). So an address always fits in a u32. */
#define rt_ram ((u8 *)0x80000000u)
#define rt_scratch ((u8 *)0x1F800000u)
#define HOST_ADDR(a) (((a) >> 28) == 6)
/* Packets for the GPU are linked with 24-bit addresses. The PS1's RAM is in the first 2 MB of each
 * 16 MB; the program starts 2 MB above such a place (--image-base in build.sh), so its own
 * variables and the RAM never have the same 24 bits. */
#define PROGRAM_16M 0x60000000u
static inline u32 *link_ptr(u32 link)
{
    link &= 0xFFFFFC;
    return (u32 *)(uintptr_t)((link < RAM_SIZE ? 0x80000000u : PROGRAM_16M) + link);
}

u32 rt_io_read(u32 phys, int size);
void rt_io_write(u32 phys, u32 value, int size);

/* debugging: CB2_WATCH=address reports every store to that word */
extern u32 rt_watch;
void rt_watch_hit(u32 addr, u32 value);
#define WATCH(a, v) do { if (rt_watch == ((a) & 0x1FFFFC)) rt_watch_hit(a, v); } while (0)

static inline u8 *rt_ptr(u32 addr, int size)
{
    if (HOST_ADDR(addr))
        return (u8 *)(uintptr_t)addr;
    u32 p = addr & 0x1FFFFFFF;
    if (p < 0x00800000)
        return rt_ram + (p & (RAM_SIZE - 1));
    if ((p & 0xFFFFFC00) == 0x1F800000)
        return rt_scratch + (p & 0x3FF);
    (void)size;
    return 0;
}

static inline u32 MEM_LW(u32 a)
{
    u8 *p = rt_ptr(a, 4);
    u32 v;
    if (!p)
        return rt_io_read(a & 0x1FFFFFFF, 4);
    memcpy(&v, p, 4);
    return v;
}
static inline u32 MEM_LH(u32 a)
{
    u8 *p = rt_ptr(a, 2);
    u16 v;
    if (!p)
        return rt_io_read(a & 0x1FFFFFFF, 2);
    memcpy(&v, p, 2);
    return v;
}
static inline u32 MEM_LB(u32 a)
{
    u8 *p = rt_ptr(a, 1);
    if (!p)
        return rt_io_read(a & 0x1FFFFFFF, 1);
    return *p;
}
static inline void MEM_SW(u32 a, u32 v)
{
    WATCH(a, v);
    u8 *p = rt_ptr(a, 4);
    if (!p) {
        rt_io_write(a & 0x1FFFFFFF, v, 4);
        return;
    }
    memcpy(p, &v, 4);
}
static inline void MEM_SH(u32 a, u32 v)
{
    WATCH(a, v);
    u8 *p = rt_ptr(a, 2);
    u16 h = (u16)v;
    if (!p) {
        rt_io_write(a & 0x1FFFFFFF, v & 0xFFFF, 2);
        return;
    }
    memcpy(p, &h, 2);
}
static inline void MEM_SB(u32 a, u32 v)
{
    WATCH(a, v);
    u8 *p = rt_ptr(a, 1);
    if (!p) {
        rt_io_write(a & 0x1FFFFFFF, v & 0xFF, 1);
        return;
    }
    *p = (u8)v;
}

/* unaligned word access (lwl/lwr/swl/swr), little-endian rules */
static inline u32 rt_lwl(u32 rt, u32 a)
{
    u32 sh = (a & 3) * 8, w = MEM_LW(a & ~3u);
    return (rt & (0x00FFFFFFu >> sh)) | (w << (24 - sh));
}
static inline u32 rt_lwr(u32 rt, u32 a)
{
    u32 sh = (a & 3) * 8, w = MEM_LW(a & ~3u);
    return (rt & (u32)((u64)0xFFFFFF00u << (24 - sh))) | (w >> sh);
}
static inline void rt_swl(u32 a, u32 rt)
{
    u32 sh = (a & 3) * 8, w = MEM_LW(a & ~3u);
    MEM_SW(a & ~3u, (w & (u32)((u64)0xFFFFFF00u << sh)) | (rt >> (24 - sh)));
}
static inline void rt_swr(u32 a, u32 rt)
{
    u32 sh = (a & 3) * 8, w = MEM_LW(a & ~3u);
    MEM_SW(a & ~3u, (w & (0x00FFFFFFu >> (24 - sh))) | (rt << sh));
}

/* ---- arithmetic with PS1 semantics ---------------------------------------- */
static inline void rt_mult(CPU *c, u32 a, u32 b)
{
    s64 r = (s64)(s32)a * (s64)(s32)b;
    c->lo = (u32)r;
    c->hi = (u32)((u64)r >> 32);
}
static inline void rt_multu(CPU *c, u32 a, u32 b)
{
    u64 r = (u64)a * (u64)b;
    c->lo = (u32)r;
    c->hi = (u32)(r >> 32);
}
static inline void rt_div(CPU *c, u32 a, u32 b)
{
    s32 n = (s32)a, d = (s32)b;
    if (d == 0) { /* R3000 result for divide by zero */
        c->hi = a;
        c->lo = n >= 0 ? 0xFFFFFFFFu : 1;
    } else if (a == 0x80000000u && d == -1) {
        c->hi = 0;
        c->lo = 0x80000000u;
    } else {
        c->lo = (u32)(n / d);
        c->hi = (u32)(n % d);
    }
}
static inline void rt_divu(CPU *c, u32 a, u32 b)
{
    if (b == 0) {
        c->hi = a;
        c->lo = 0xFFFFFFFFu;
    } else {
        c->lo = a / b;
        c->hi = a % b;
    }
}

void rt_fn_enter(u32 addr);
extern volatile int rt_irq_pending;
void rt_service_irq(void);
#define FN_ENTER(a) do { rt_fn_enter(a); if (rt_irq_pending) rt_service_irq(); } while (0)

/* every loop iteration (backward jump): about 16 cycles pass; due "interrupts" run */
extern u64 rt_cycles, rt_next_due;
extern u32 rt_last_loop; /* address of the last loop jump (debugging) */
#define LOOP_TICK(a) do { rt_cycles += 16; rt_last_loop = (a); \
    if (rt_cycles >= rt_next_due || rt_irq_pending) rt_loop_check(); } while (0)
void rt_loop_check(void);

/* ---- control flow and system ---------------------------------------------- */
void rt_call(CPU *c, u32 addr);           /* call code at a computed address */
void rt_fell_off(CPU *c, u32 addr);       /* ran past the end of a function */
void rt_break(CPU *c, u32 pc, u32 code);

/* ---- GTE (geometry coprocessor), gte.c ----------------------------------- */
u32 gte_read_data(CPU *c, int reg);
u32 gte_read_ctrl(CPU *c, int reg);
void gte_write_data(CPU *c, int reg, u32 v);
void gte_write_ctrl(CPU *c, int reg, u32 v);
void gte_command(CPU *c, u32 op);
int gte_exact_polygon(int n, const u32 *xy, float *x, float *y, float *dist); /* the exact positions and distances of a
                                                    polygon's n corners, by their rounded x, y; 0 = not all from the GTE */
void gte_exact_frame(void);                /* a frame is done */

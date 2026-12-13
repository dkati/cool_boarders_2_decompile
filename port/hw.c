/* Hardware registers (0x1F801xxx): DMA, GPU ports, MDEC ports, timers; and the
 * "interrupts" that matter here: when a DMA transfer ends, the callback the game
 * registered with DMACallback runs soon afterwards (at the next function entry
 * outside a critical section), like the real interrupt would. */
#include "runtime.h"
#include <stdio.h>

extern int rt_verbose;
u32 rt_call_guest2(CPU *c, u32 addr, u32 a0, u32 a1);
extern CPU *rt_cpu;

void gpu_gp0(u32 w);
void gpu_gp1(u32 w);
u32 gpu_read(void);
u32 gpu_status(void);
void mdec_write_cmd(u32 w);
void mdec_write_ctrl(u32 w);
u32 mdec_read_data(void);
u32 mdec_status(void);
void cd_dma_read(u32 dst, u32 words);

static u32 io[0x400]; /* 0x1F801000 .. 0x1F801FFF as words */
#define REG(off) io[(off) >> 2]

/* ---- emulated clock and "interrupts" ---------------------------------------
 * Time is counted in CPU cycles (33.8688 MHz). Running code advances it
 * (RT_CYCLES_PER_CALL per function entered, a rough average), and so do polled
 * hardware reads. Vertical blank (60 a second) and CD sectors (75 or 150 a
 * second) become due at their times; they and finished DMA transfers are handled
 * at the next function entry outside a critical section, like interrupts. */
#define CPU_HZ 33868800u
#define VBLANK_CYCLES (CPU_HZ / 60)
#define RT_CYCLES_PER_CALL 120
u64 rt_cycles;
static u64 next_vblank = VBLANK_CYCLES;
u64 rt_next_sector = ~0ull; /* set by cdrom.c while reading */
static u32 dma_cb[8];
static u32 irq_cb[16];
volatile int rt_irq_pending;
static u32 pending_dma;
int rt_crit; /* inside EnterCriticalSection */

void vblank_irq(CPU *c);     /* overrides.c */
void cd_sector_irq(CPU *c);  /* cdrom.c */

u32 rt_last_loop;
u64 rt_next_due = VBLANK_CYCLES; /* the earlier of the two, for LOOP_TICK */

static inline void check_time(void)
{
    rt_next_due = next_vblank < rt_next_sector ? next_vblank : rt_next_sector;
    if (rt_cycles >= rt_next_due)
        rt_irq_pending = 1;
}

void rt_time_changed(void)
{
    check_time();
}

void rt_loop_check(void)
{
    check_time();
    if (rt_irq_pending)
        rt_service_irq();
}

void rt_tick(u32 cycles)
{
    rt_cycles += cycles;
    check_time();
}

/* For hand-written C: one round of a busy-wait loop (PORT_WAIT in
   src/ovl/shared.h), so time passes and due "interrupts" run, as the
   recompiled code does at every backward jump */
void _port_wait(void)
{
    rt_tick(16);
    rt_loop_check();
}

void rt_service_irq(void)
{
    static int busy;
    CPU *c = rt_cpu;
    if (busy || rt_crit || !c)
        return;
    busy = 1;
    rt_irq_pending = 0;
    for (;;) {
        if (pending_dma) {
            int ch = __builtin_ctz(pending_dma);
            pending_dma &= ~(1u << ch);
            if (rt_verbose > 2 && ch == 3)
                fprintf(stderr, "dma3 callback %08X\n", dma_cb[ch]);
            if (dma_cb[ch])
                rt_call_guest2(c, dma_cb[ch], 0, 0);
        } else if (rt_cycles >= rt_next_sector) {
            cd_sector_irq(c);
        } else if (rt_cycles >= next_vblank) {
            next_vblank += VBLANK_CYCLES;
            vblank_irq(c);
        } else {
            break;
        }
    }
    rt_next_due = next_vblank < rt_next_sector ? next_vblank : rt_next_sector;
    busy = 0;
}

/* wait for the next vertical blank: jump the clock there */
void rt_wait_vblank(void)
{
    u64 target = next_vblank;
    if (rt_cycles < target)
        rt_cycles = target;
    /* everything due by then (CD sectors first, then the vblank itself) */
    int saved = rt_crit;
    rt_crit = 0;
    while (next_vblank <= target) {
        rt_irq_pending = 1;
        rt_service_irq();
    }
    rt_crit = saved;
}

u32 rt_vblank_count_cycles(void)
{
    return (u32)(rt_cycles - (next_vblank - VBLANK_CYCLES));
}

void ovr_DMACallback(CPU *c)
{
    u32 ch = c->r[4] & 7, old = dma_cb[ch];
    dma_cb[ch] = c->r[5];
    /* like libetc: a callback enables the channel's interrupt in DICR */
    if (c->r[5])
        REG(0x0F4) |= 0x00800000u | (1u << (16 + ch));
    else
        REG(0x0F4) &= ~(1u << (16 + ch));
    c->r[2] = old;
}

void ovr_InterruptCallback(CPU *c)
{
    u32 irq = c->r[4] & 15, old = irq_cb[irq];
    irq_cb[irq] = c->r[5];
    c->r[2] = old;
}

/* libetc sets up and removes the PS1's interrupt handlers with these; the PC has none */
void ovr_ResetCallback(CPU *c) { c->r[2] = 0; }
void ovr_StopCallback(CPU *c) { c->r[2] = 0; }
void ovr_PadStop(CPU *c) { (void)c; }

/* ---- DMA ----------------------------------------------------------------- */
static void dma_run(int ch)
{
    u32 base = 0x080 + ch * 0x10;
    u32 madr = REG(base) & 0x1FFFFC, bcr = REG(base + 4), chcr = REG(base + 8);
    int to_ram = !(chcr & 1);
    int step = (chcr & 2) ? -4 : 4;
    int mode = (chcr >> 9) & 3;
    u32 words;
    if (mode == 0)
        words = (bcr & 0xFFFF) ? (bcr & 0xFFFF) : 0x10000;
    else
        words = (bcr & 0xFFFF) * (bcr >> 16);

    if (ch == 3 && rt_verbose > 2)
        fprintf(stderr, "dma3 madr %08X bcr %08X chcr %08X\n", madr, bcr, chcr);
    if (ch == 2 && mode == 2) { /* GPU linked list (ordering table) */
        u32 a = madr, guard = 0;
        while (guard++ < 0x100000) {
            u32 hdr = MEM_LW(a);
            u32 n = hdr >> 24;
            for (u32 i = 1; i <= n; i++)
                gpu_gp0(MEM_LW(a + 4 * i));
            if (hdr & 0x800000)
                break;
            a = hdr & 0x1FFFFC;
        }
    } else if (ch == 6) { /* clear an ordering table, backwards */
        u32 a = madr;
        for (u32 i = 0; i < words; i++, a -= 4)
            MEM_SW(a, i == words - 1 ? 0x00FFFFFF : ((a - 4) & 0x1FFFFF));
    } else {
        u32 a = madr;
        for (u32 i = 0; i < words; i++, a += step) {
            switch (ch) {
            case 0: /* RAM -> MDEC */
                mdec_write_cmd(MEM_LW(a));
                break;
            case 1: /* MDEC -> RAM */
                MEM_SW(a, mdec_read_data());
                break;
            case 2:
                if (to_ram)
                    MEM_SW(a, gpu_read());
                else
                    gpu_gp0(MEM_LW(a));
                break;
            case 3:
                cd_dma_read(a, 1);
                break;
            default: /* SPU, PIO: sound is not emulated yet */
                break;
            }
        }
    }
    REG(base + 8) = chcr & ~0x11000000u; /* done */
    /* the interrupt: flag in DICR, then the callback */
    u32 dicr = REG(0x0F4);
    if (dicr & (1u << (16 + ch))) { /* only an enabled channel interrupts */
        dicr |= 1u << (24 + ch);
        REG(0x0F4) = dicr | 0x80000000u;
        pending_dma |= 1u << ch;
        rt_irq_pending = 1;
    }
}

/* ---- register access ------------------------------------------------------ */
static u32 timer;

u32 rt_io_read(u32 phys, int size)
{
    u32 off = phys - 0x1F801000, v;
    if (off >= 0x1000) {
        if (rt_verbose)
            fprintf(stderr, "io read %d at %08X\n", size, phys);
        return 0;
    }
    rt_tick(40); /* polling loops let time pass */
    if (rt_irq_pending)
        rt_service_irq();
    if (off >= 0x800 && off < 0x804) { /* CD-ROM controller (byte ports) */
        u32 cd_port_read(u32 off);
        return cd_port_read(off & 3);
    }
    switch (off & ~3u) {
    case 0x810:
        v = gpu_read();
        break;
    case 0x814:
        v = gpu_status();
        break;
    case 0x820:
        v = mdec_read_data();
        break;
    case 0x824:
        v = mdec_status();
        break;
    case 0x100: case 0x110: case 0x120: /* root counters */
        v = (timer += 64) & 0xFFFF;
        break;
    default:
        v = REG(off & ~3u);
    }
    if (size == 1)
        v = (v >> ((off & 3) * 8)) & 0xFF;
    else if (size == 2)
        v = (v >> ((off & 2) * 8)) & 0xFFFF;
    return v;
}

void rt_io_write(u32 phys, u32 value, int size)
{
    u32 off = phys - 0x1F801000;
    if (off >= 0x1000) {
        if (rt_verbose > 1)
            fprintf(stderr, "io write %d at %08X = %08X\n", size, phys, value);
        return;
    }
    if (size != 4) {
        u32 sh = (off & 3) * 8, mask = (size == 1 ? 0xFFu : 0xFFFFu) << sh;
        u32 cur = REG(off & ~3u);
        if ((off & ~3u) == 0x0F4)
            cur &= 0x00FFFFFF; /* DICR: untouched flag bits must not be cleared */
        value = (cur & ~mask) | ((value << sh) & mask);
        off &= ~3u;
    }
    switch (off) {
    case 0x810:
        gpu_gp0(value);
        return;
    case 0x814:
        gpu_gp1(value);
        return;
    case 0x820:
        mdec_write_cmd(value);
        return;
    case 0x824:
        mdec_write_ctrl(value);
        return;
    case 0x0F4: /* DICR: writing 1 to a flag bit clears it */
        REG(off) = (value & 0x00FFFFFF) | (REG(off) & 0x7F000000 & ~(value & 0x7F000000));
        if (REG(off) & 0x7F000000)
            REG(off) |= 0x80000000u;
        return;
    }
    REG(off) = value;
    if (off >= 0x080 && off < 0x0F0 && (off & 0xF) == 8 && (value & 0x01000000))
        dma_run((off - 0x080) >> 4);
}

/* The PS1's clock, and the "interrupts" the game depends on: the vertical blank and the next
 * sector from the disc. */
#include "runtime.h"
#include <stdio.h>

extern int rt_verbose;
u32 rt_call_guest2(CPU *c, u32 addr, u32 a0, u32 a1);
extern CPU *rt_cpu;

/* ---- emulated clock and "interrupts" ---------------------------------------
 * Time is counted in CPU cycles (33.8688 MHz). Running code advances it
 * (RT_CYCLES_PER_CALL per function entered, a rough average). Vertical blank
 * (60 a second) and CD sectors (75 or 150 a second) become due at their times
 * and are handled at the next function entry outside a critical section, like
 * interrupts. */
#define CPU_HZ 33868800u
#define VBLANK_CYCLES (CPU_HZ / 60)
#define RT_CYCLES_PER_CALL 120
u64 rt_cycles;
static u64 next_vblank = VBLANK_CYCLES;
u64 rt_next_sector = ~0ull; /* set by cdrom.c while reading */
volatile int rt_irq_pending;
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
        if (rt_cycles >= rt_next_sector) {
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

/* libetc sets up and removes the PS1's interrupt handlers with these; the PC has none */
s32 pc_ResetCallback(void) { return 0; }
s32 pc_StopCallback(void) { return 0; }
void pc_PadStop(void) {}

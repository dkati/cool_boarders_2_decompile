/* PC versions of PsyQ library functions (listed in port/overrides.txt).
 * Each ovr_NAME gets its arguments in a0-a3 (then the stack) and returns in v0,
 * like the original. */
#include "runtime.h"
#include <stdlib.h>
#include <stdio.h>

extern int rt_verbose;
void rt_fatal(CPU *c, const char *fmt, ...);

/* Call guest code (a callback) from the runtime, keeping the caller's registers. */
u32 rt_call_guest2(CPU *c, u32 addr, u32 a0, u32 a1)
{
    CPU saved = *c;
    u32 v0;
    c->r[4] = a0;
    c->r[5] = a1;
    c->r[29] -= 0x100; /* leave the interrupted code's frame alone */
    c->r[31] = 0;
    rt_call(c, addr);
    v0 = c->r[2];
    *c = saved;
    return v0;
}

u32 rt_call_guest(CPU *c, u32 addr, u32 a0)
{
    return rt_call_guest2(c, addr, a0, 0);
}

/* ---- controllers --------------------------------------------------------- */
static u32 pad_buf[2], pad_len[2];
u16 rt_pad_buttons = 0xFFFF; /* port 1, active low, filled in by the platform layer */

void ovr_InitPAD(CPU *c)
{
    pad_buf[0] = c->r[4];
    pad_len[0] = c->r[5];
    pad_buf[1] = c->r[6];
    pad_len[1] = c->r[7];
    c->r[2] = 1;
}

void ovr_StartPAD(CPU *c)
{
    c->r[2] = 1;
}

void ovr_StopPAD(CPU *c)
{
    (void)c;
}

static void pad_update(void)
{
    if (pad_buf[0]) {
        MEM_SB(pad_buf[0] + 0, 0x00);  /* data valid */
        MEM_SB(pad_buf[0] + 1, 0x41);  /* digital pad */
        MEM_SB(pad_buf[0] + 2, rt_pad_buttons & 0xFF);
        MEM_SB(pad_buf[0] + 3, rt_pad_buttons >> 8);
    }
    if (pad_buf[1])
        MEM_SB(pad_buf[1], 0xFF); /* nothing plugged into port 2 */
}

/* ---- vertical blank ------------------------------------------------------- */
static u32 vsync_count;
static u32 vsync_callback;
void cd_frame(void);    /* cdrom.c: is the game loading? */
void sound_frame(void); /* sound.c */
void plat_frame(void);  /* platform.c: show the picture, handle the window */
void rt_wait_vblank(void);
u32 rt_vblank_count_cycles(void);

/* the vertical blank interrupt (hw.c calls this 60 times a second) */
void vblank_irq(CPU *c)
{
    vsync_count++;
    pad_update();
    cd_frame();
    sound_frame();
    plat_frame();
    if (vsync_callback)
        rt_call_guest(c, vsync_callback, 0);
}

/* VSync(mode): 0 = wait for the next vblank, n > 1 = wait n vblanks,
   1 = time since the last one (in horizontal lines), < 0 = the vblank counter */
void ovr_VSync(CPU *c)
{
    s32 mode = (s32)c->r[4];
    if (mode < 0) {
        c->r[2] = vsync_count;
        return;
    }
    if (mode == 1) {
        /* CB2_VSYNC1=n fixes the value (tests: the C and recompiled builds
           count cycles differently, and games seed random effects with it) */
        static int fixed = -2;
        if (fixed == -2) {
            const char *e = getenv("CB2_VSYNC1");
            fixed = e ? atoi(e) : -1;
        }
        c->r[2] = fixed >= 0 ? (u32)fixed : rt_vblank_count_cycles() / 2154; /* cycles per line */
        return;
    }
    int n = mode == 0 ? 1 : mode;
    for (int i = 0; i < n; i++)
        rt_wait_vblank();
    c->r[2] = 0;
}

void ovr_VSyncCallback(CPU *c)
{
    vsync_callback = c->r[4];
    c->r[2] = 0;
}

void ovr_SendPAD(CPU *c)
{
    c->r[2] = 1;
}

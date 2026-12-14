/* PC versions of PsyQ library functions (listed in port/native.txt).
 * pc_NAME is NAME with ordinary arguments. */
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
u16 rt_pad_buttons[2] = {0xFFFF, 0xFFFF}; /* ports 1 and 2, active low, filled in by the platform layer */
int rt_pad2; /* there is a controller for port 2 */

s32 pc_InitPAD(u32 buf1, u32 len1, u32 buf2, u32 len2)
{
    pad_buf[0] = buf1;
    pad_len[0] = len1;
    pad_buf[1] = buf2;
    pad_len[1] = len2;
    return 1;
}

s32 pc_StartPAD(void)
{
    return 1;
}

void pc_StopPAD(void)
{
}

static void pad_update(void)
{
    for (int i = 0; i < 2; i++) {
        if (!pad_buf[i])
            continue;
        if (i == 1 && !rt_pad2) {
            MEM_SB(pad_buf[i], 0xFF); /* nothing plugged in */
            continue;
        }
        MEM_SB(pad_buf[i] + 0, 0x00);  /* data valid */
        MEM_SB(pad_buf[i] + 1, 0x41);  /* digital pad */
        MEM_SB(pad_buf[i] + 2, rt_pad_buttons[i] & 0xFF);
        MEM_SB(pad_buf[i] + 3, rt_pad_buttons[i] >> 8);
    }
}

/* ---- vertical blank ------------------------------------------------------- */
static u32 vsync_count;
void cd_frame(void);    /* cdrom.c: is the game loading? */
void sound_frame(void); /* sound.c */
void plat_frame(void);  /* platform.c: show the picture, handle the window */
void state_frame(void); /* state.c: save or load a state */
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
    state_frame();
}

/* VSync(mode): 0 = wait for the next vblank, n > 1 = wait n vblanks,
   1 = time since the last one (in horizontal lines), < 0 = the vblank counter */
s32 pc_VSync(s32 mode)
{
    if (mode < 0) {
        return vsync_count;
    }
    if (mode == 1) {
        /* CB2_VSYNC1=n fixes the value (tests: the C and recompiled builds
           count cycles differently, and games seed random effects with it) */
        static int fixed = -2;
        if (fixed == -2) {
            const char *e = getenv("CB2_VSYNC1");
            fixed = e ? atoi(e) : -1;
        }
        return fixed >= 0 ? (u32)fixed : rt_vblank_count_cycles() / 2154; /* cycles per line */
    }
    int n = mode == 0 ? 1 : mode;
    for (int i = 0; i < n; i++)
        rt_wait_vblank();
    return 0;
}

s32 pc_SendPAD(void)
{
    return 1;
}

/* The functions of the PS1's system and of the C library that the game uses, with ordinary
 * arguments. Listed in native.txt, called through rt_c_to_pc (runtime.c). */
#include "runtime.h"
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>

void rt_fatal(CPU *c, const char *fmt, ...);

static u32 rng_state = 0x24040001;

/* events: card operations finish at once and report their result as an event:
   0x0004 done (EvSpIOE), 0x0100 no card (EvSpTIMOUT) */
#define MAX_EVENTS 32
static struct { u32 cls, spec, pending; } events[MAX_EVENTS];
static int n_events;

static void card_result(u32 spec)
{
    for (int i = 0; i < n_events; i++)
        if (events[i].cls == 0xF4000001u || events[i].cls == 0xF0000011u)
            events[i].pending = events[i].spec == spec;
}

/* memcard.c */
int mc_open(const char *dev, u32 flags);
int mc_read(int fd, u8 *buf, int len);
int mc_write(int fd, u8 *buf, int len);
int mc_lseek(int fd, int off, int whence);
int mc_close(int fd);
int mc_format(const char *dev);
int mc_present(u32 chan);

extern int rt_crit;
extern CPU *rt_cpu;

void pc_bzero(u8 *to, u32 n)
{
    while (n--)
        *to++ = 0;
}
u8 *pc_memcpy(u8 *to, const u8 *from, u32 n)
{
    for (u32 i = 0; i < n; i++)
        to[i] = from[i];
    return to;
}
u8 *pc_memset(u8 *to, int value, u32 n)
{
    for (u32 i = 0; i < n; i++)
        to[i] = (u8)value;
    return to;
}
char *pc_strcat(char *to, const char *from) { return strcat(to, from); }
char *pc_strcpy(char *to, const char *from) { return strcpy(to, from); }
int pc_strlen(const char *s) { return (int)strlen(s); }
int pc_Memory_Compare(const u8 *a, const u8 *b, int n)
{
    for (; *a == *b; a++, b++)
        if (--n <= 0)
            return 0;
    return *a - *b;
}

int pc_rand(void) /* the BIOS formula */
{
    rng_state = rng_state * 0x41C64E6D + 0x3039;
    return (rng_state >> 16) & 0x7FFF;
}
void pc_srand(u32 seed) { rng_state = seed; }

/* A closed event's place is used again (cls 0): each use of the memory card opens and closes 8 */
u32 pc_OpenEvent(u32 cls, u32 spec)
{
    int i;
    for (i = 0; i < n_events && events[i].cls != 0; i++)
        ;
    if (i == MAX_EVENTS)
        rt_fatal(rt_cpu, "too many events");
    events[i].cls = cls;
    events[i].spec = spec;
    events[i].pending = 0;
    if (i == n_events)
        n_events++;
    return 0xF1000000u + (u32)i;
}
int pc_CloseEvent(u32 event)
{
    u32 i = event - 0xF1000000u;
    if (i < (u32)n_events)
        events[i].cls = 0;
    return 1;
}
int pc_EnableEvent(void) { return 1; }
int pc_TestEvent(u32 event)
{
    u32 i = event - 0xF1000000u;
    if (i >= (u32)n_events)
        return 0;
    if (events[i].cls == 0xF0000009u)
        return 1; /* SPU (sound) transfers finish at once (sound.c) */
    if (!events[i].pending)
        return 0;
    events[i].pending = 0;
    return 1;
}
int pc_EnterCriticalSection(void)
{
    int was = rt_crit;
    rt_crit = 1;
    return !was;
}
void pc_ExitCriticalSection(void) { rt_crit = 0; }
int pc_ChangeClearPAD(void) { return 1; }
void pc_Program_End(void) { exit(0); } /* the end of the program */
void pc___main(void) {}

void pc__bu_init(void) {}
int pc__card_info(u32 chan)
{
    card_result(mc_present(chan) ? 0x0004 : 0x0100);
    return 1;
}
int pc__card_load(u32 chan) { return pc__card_info(chan); }
int pc_open(const char *name, u32 flags) { return mc_open(name, flags); }
int pc_close(int fd) { return mc_close(fd); }
int pc_lseek(int fd, int offset, int whence) { return mc_lseek(fd, offset, whence); }
static int card_done(int n) /* for asynchronous callers */
{
    card_result(n >= 0 ? 0x0004 : 0x8000);
    return n;
}
int pc_read(int fd, u8 *buf, int n) { return card_done(mc_read(fd, buf, n)); }
int pc_write(int fd, u8 *buf, int n) { return card_done(mc_write(fd, buf, n)); }
int pc_format(const char *dev) { return mc_format(dev); }

/* the link cable: AddDrv, DelDrv and _sio_control, which finds no other console */
void pc_AddCOMB(void) {}
void pc_DelCOMB(void) {}
int pc_Comb_Control(void) { return 0; }

/* text for debugging (the game never loads its font), files on the developers' PC */
int pc_FntPrint(void) { return -1; }
int pc_FntFlush(void) { return -1; }
int pc_PCcreat(void) { return -1; }
int pc_PCclose(void) { return -1; }
int pc_PCwrite(void) { return -1; }

/* ---- library functions around the BIOS ------------------------------------- */
/* The PS1 versions patch the memory card driver in the BIOS; there is none here. */
void pc_InitCARD(void) {}
void pc_StartCARD(void) {}
void pc_StopCARD(void) {}

s32 pc__card_clear(u32 chan) /* take note of a new card */
{
    card_result(mc_present(chan) ? 0x0004 : 0x0100);
    return 1;
}

int pc_sprintf(char *to, const char *format, ...)
{
    va_list values;
    va_start(values, format);
    int n = vsprintf(to, format, values);
    va_end(values);
    return n;
}

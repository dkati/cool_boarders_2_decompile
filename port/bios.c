/* High-level stand-ins for the PS1 BIOS functions the PsyQ library calls
 * (through 0xA0 / 0xB0 / 0xC0 with the function number in t1). */
#include "runtime.h"
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>

void rt_fatal(CPU *c, const char *fmt, ...);
extern int rt_verbose;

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

static char *host_str(u32 addr)
{
    return (char *)rt_ptr(addr, 1);
}

/* printf with the format and arguments in emulated memory/registers */
static void bios_printf(CPU *c)
{
    const char *f = host_str(c->r[4]);
    int argn = 1;
    char out[1024];
    int o = 0;
#define NEXT_ARG() (argn < 4 ? c->r[4 + argn++] : MEM_LW(c->r[29] + 4 * argn++))
    if (!f)
        return;
    while (*f && o < (int)sizeof out - 64) {
        if (*f != '%') {
            out[o++] = *f++;
            continue;
        }
        char spec[32];
        int s = 0;
        spec[s++] = *f++;
        while (*f && strchr("-+ #0123456789.l", *f) && s < 30)
            spec[s++] = *f++;
        char conv = *f ? *f++ : 0;
        spec[s++] = conv;
        spec[s] = 0;
        switch (conv) {
        case 's': {
            const char *str = host_str(NEXT_ARG());
            o += snprintf(out + o, sizeof out - o, spec, str ? str : "(null)");
            break;
        }
        case '%':
            out[o++] = '%';
            break;
        default:
            o += snprintf(out + o, sizeof out - o, spec, NEXT_ARG());
        }
        if (o > (int)sizeof out - 64)
            break;
    }
    out[o] = 0;
    fputs(out, stdout);
    fflush(stdout);
    c->r[2] = o;
#undef NEXT_ARG
}

void bios_call(CPU *c, u32 table, u32 fn)
{
    u32 a0 = c->r[4], a1 = c->r[5], a2 = c->r[6];
    u32 v0 = 0;
    switch (table << 8 | fn) {
    /* ---- A table: C library ---- */
    case 0xA013: /* setjmp: only ever returns 0 here */
        v0 = 0;
        break;
    case 0xA015: /* strcat */
        strcat(host_str(a0), host_str(a1));
        v0 = a0;
        break;
    case 0xA017:
        v0 = (u32)strcmp(host_str(a0), host_str(a1));
        break;
    case 0xA018:
        v0 = (u32)strncmp(host_str(a0), host_str(a1), a2);
        break;
    case 0xA019:
        strcpy(host_str(a0), host_str(a1));
        v0 = a0;
        break;
    case 0xA01B:
        v0 = (u32)strlen(host_str(a0));
        break;
    case 0xA028: /* bzero */
        for (u32 i = 0; i < a1; i++)
            MEM_SB(a0 + i, 0);
        break;
    case 0xA02A: /* memcpy */
        for (u32 i = 0; i < a2; i++)
            MEM_SB(a0 + i, MEM_LB(a1 + i));
        v0 = a0;
        break;
    case 0xA02B: /* memset */
        for (u32 i = 0; i < a2; i++)
            MEM_SB(a0 + i, a1);
        v0 = a0;
        break;
    case 0xA02E: /* memchr */
        v0 = 0;
        for (u32 i = 0; i < a2; i++)
            if (MEM_LB(a0 + i) == (a1 & 0xFF)) {
                v0 = a0 + i;
                break;
            }
        break;
    case 0xA02F: /* rand: the BIOS formula */
        rng_state = rng_state * 0x41C64E6D + 0x3039;
        v0 = (rng_state >> 16) & 0x7FFF;
        break;
    case 0xA030: /* srand */
        rng_state = a0;
        break;
    case 0xA03F:
        bios_printf(c);
        return;
    case 0xA039: /* InitHeap: the PsyQ malloc keeps its own heap */
    case 0xA044: /* FlushCache */
    case 0xA072: /* CdRemove */
    case 0xA070: /* _bu_init */
    case 0xA071: /* _96_init */
        break;
    case 0xA049: /* GPU_cw: one GP0 command word */
        rt_io_write(0x1F801810, a0, 4);
        break;
    case 0xA0AB: /* _card_info(chan) */
    case 0xA0AC: /* _card_load(chan) */
        card_result(mc_present(a0) ? 0x0004 : 0x0100);
        v0 = 1;
        break;

    /* ---- B table: kernel ---- */
    case 0xB007: /* DeliverEvent */
    case 0xB009: /* CloseEvent */
    case 0xB00D: /* DisableEvent */
    case 0xB012: /* InitPAD2 */
    case 0xB013: /* StartPAD2 */
    case 0xB014: /* StopPAD2 */
    case 0xB015: /* PAD_init2 */
    case 0xB016: /* PAD_dr */
    case 0xB019: /* HookEntryInt */
    case 0xB047: /* AddDrv */
    case 0xB048: /* DelDrv */
    case 0xB04A: /* InitCARD2 */
    case 0xB04B: /* StartCARD2 */
    case 0xB04C: /* StopCARD2 */
    case 0xB05B: /* ChangeClearPAD */
        v0 = 1;
        break;
    case 0xB008: /* OpenEvent(class, spec, mode, func) */
        if (n_events == MAX_EVENTS)
            rt_fatal(c, "too many events");
        events[n_events].cls = a0;
        events[n_events].spec = a1;
        events[n_events].pending = 0;
        v0 = 0xF1000000u + n_events++;
        break;
    case 0xB00B: { /* TestEvent */
        u32 i = a0 - 0xF1000000u;
        v0 = 0;
        if (i < (u32)n_events && events[i].cls == 0xF0000009u) {
            v0 = 1; /* SPU (sound) transfers finish at once (sound.c) */
        } else if (i < (u32)n_events && events[i].pending) {
            events[i].pending = 0;
            v0 = 1;
        }
        break;
    }
    case 0xB00C: /* EnableEvent */
        v0 = 1;
        break;
    case 0xB018: /* ResetEntryInt */
        break;
    case 0xB017: /* ReturnFromException */
        rt_fatal(c, "ReturnFromException called");
        break;
    case 0xB032: /* open(name, flags) */
        v0 = (u32)mc_open(host_str(a0), a1);
        break;
    case 0xB033: /* lseek(fd, offset, whence) */
        v0 = (u32)mc_lseek((int)a0, (int)a1, (int)a2);
        break;
    case 0xB034: /* read(fd, buf, len) */
    case 0xB035: { /* write(fd, buf, len) */
        u8 *buf = (u8 *)rt_ptr(a1, a2);
        int n = buf ? (fn == 0x34 ? mc_read((int)a0, buf, (int)a2) : mc_write((int)a0, buf, (int)a2)) : -1;
        card_result(n >= 0 ? 0x0004 : 0x8000); /* for asynchronous callers */
        v0 = (u32)n;
        break;
    }
    case 0xB036: /* close(fd) */
        v0 = (u32)mc_close((int)a0);
        break;
    case 0xB041: /* format(dev) */
        v0 = (u32)mc_format(host_str(a0));
        break;
    case 0xB04E: /* _card_write(chan, sector, buf): only used to clear the card's flag */
        card_result(mc_present(a0) ? 0x0004 : 0x0100);
        v0 = 1;
        break;
    case 0xB050: /* _new_card */
        break;
    case 0xB03F: /* puts */
        puts(host_str(a0));
        break;
    case 0xB056: /* GetC0Table: point at an empty table in low (kernel) RAM */
        v0 = 0x00000200;
        break;
    case 0xB057: /* GetB0Table */
        v0 = 0x00000874;
        break;

    /* ---- C table ---- */
    case 0xC002: /* SysEnqIntRP */
    case 0xC003: /* SysDeqIntRP */
    case 0xC00A: /* ChangeClearRCnt */
        v0 = 1;
        break;
    default:
        rt_fatal(c, "unhandled BIOS call %02X(%02X)", table, fn);
    }
    if (rt_verbose > 1)
        fprintf(stderr, "bios %02X(%02X) a0=%08X -> %08X\n", table, fn, a0, v0);
    c->r[2] = v0;
}

/* ---- the same functions for the game's C ------------------------------------
 * Listed in native.txt: ordinary arguments, called through rt_c_to_pc (runtime.c). */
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
int pc_func_80045300(const u8 *a, const u8 *b, int n) /* memcmp */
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

u32 pc_OpenEvent(u32 cls, u32 spec)
{
    if (n_events == MAX_EVENTS)
        rt_fatal(rt_cpu, "too many events");
    events[n_events].cls = cls;
    events[n_events].spec = spec;
    events[n_events].pending = 0;
    return 0xF1000000u + n_events++;
}
int pc_CloseEvent(void) { return 1; }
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
void pc_func_80044938(void) { exit(0); } /* the end of the program */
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
void pc_func_8003D0D4(void) {}
void pc_func_8003D10C(void) {}
int pc_func_8003D714(void) { return 0; }

/* text for debugging (the game never loads its font), files on the developers' PC */
int pc_FntPrint(void) { return -1; }
int pc_FntFlush(void) { return -1; }
int pc_PCcreat(void) { return -1; }
int pc_PCclose(void) { return -1; }
int pc_func_80044860(void) { return -1; } /* PCwrite */

/* ---- library functions around the BIOS ------------------------------------- */
/* The PS1 versions patch the memory card driver in the BIOS; there is none here. */
void ovr_InitCARD(CPU *c) { (void)c; }
void ovr_StartCARD(CPU *c) { (void)c; }
void ovr_StopCARD(CPU *c) { (void)c; }

void ovr__card_clear(CPU *c) /* take note of a new card */
{
    card_result(mc_present(c->r[4]) ? 0x0004 : 0x0100);
    c->r[2] = 1;
}

/* buffer, format, values. The values are 32-bit words, as vsprintf expects them here */
void ovr_sprintf(CPU *c)
{
    u32 a[32];
    for (int i = 0; i < 32; i++)
        a[i] = i < 2 ? c->r[6 + i] : MEM_LW(c->r[29] + 8 + 4 * i);
    c->r[2] = (u32)vsprintf(host_str(c->r[4]), host_str(c->r[5]), (va_list)a);
}

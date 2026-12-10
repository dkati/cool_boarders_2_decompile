#ifndef PSYQ_H
#define PSYQ_H

/* Minimal declarations from the PsyQ 3.7 SDK headers, added as the game uses them. */

#include "common.h"

/* ---- libcd ---- */
typedef struct {
    u_char minute;
    u_char second;
    u_char sector;
    u_char track;
} CdlLOC;

typedef struct {
    CdlLOC pos;      /* position on the disc */
    u_long size;     /* size in bytes */
    char name[16];
} CdlFILE;

/* CD-ROM primitive commands (libcd.h) */
#define CdlNop 0x01
#define CdlPlay 0x03
#define CdlSetloc 0x02
#define CdlSetmode 0x0E
#define CdlPause 0x09
#define CdlSeekL 0x15
#define CdlSeekP 0x16

/* CdlNop status bits */
#define CdlStatPlay 0x80

/* CdlSetmode mode bits */
#define CdlModeSize1 0x20
#define CdlModeSpeed 0x80

extern int CdInit(void);
extern CdlFILE *CdSearchFile(CdlFILE *fp, char *name);
extern int CdControl(u_char com, u_char *param, u_char *result);
extern int CdControlF(u_char com, u_char *param);
extern int CdControlB(u_char com, u_char *param, u_char *result);
extern int CdRead(int sectors, u_long *buf, int mode);
extern int CdReadSync(int mode, u_char *result);
extern void CdFlush(void);
extern void *CdSyncCallback(void (*func)());
extern void *CdReadyCallback(void (*func)());

/* ---- libgpu ---- */
typedef struct {
    unsigned addr : 24;
    unsigned len : 8;
    u_char r0, g0, b0, code;
} P_TAG;

typedef struct {
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0;
    short w, h;
} TILE;

#define setlen(p, _len) (((P_TAG *)(p))->len = (u_char)(_len))
#define setaddr(p, _addr) (((P_TAG *)(p))->addr = (u_long)(_addr))
#define setcode(p, _code) (((P_TAG *)(p))->code = (u_char)(_code))
#define getaddr(p) (u_long)(((P_TAG *)(p))->addr)
#define addPrim(ot, p) setaddr(p, getaddr(ot)), setaddr(ot, p)
#define setRGB0(p, _r0, _g0, _b0) (p)->r0 = _r0, (p)->g0 = _g0, (p)->b0 = _b0
#define setXY0(p, _x0, _y0) (p)->x0 = (_x0), (p)->y0 = (_y0)
#define setWH(p, _w, _h) (p)->w = _w, (p)->h = _h
#define setTile(p) setlen(p, 3), setcode(p, 0x60)
#define setSprt16(p) setlen(p, 3), setcode(p, 0x7C)

typedef struct {
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0;
    u_char u0, v0;
    u_short clut;
} SPRT_16;

extern int DrawSync(int mode);
extern void SetDispMask(int mask);
extern int ResetGraph(int mode);
extern int DrawSyncCallback(void (*func)());

/* ---- libspu ---- */
#define SpuOff 0
extern void SpuSetKey(long on_off, unsigned long voice_bit);
extern void SpuQuit(void);

/* ---- libpad / libapi ---- */
extern void PadStop(void);
extern void StopPAD(void);
extern void StopCallback(void);
extern int open(char *name, int mode);
extern int close(int fd);

/* ---- libapi ---- */
extern long TestEvent(unsigned long event);
extern long CloseEvent(unsigned long event);
extern void EnterCriticalSection(void);
extern void ExitCriticalSection(void);

/* ---- libetc / libc ---- */
extern int VSync(int mode);
extern int rand(void);

/* ---- libcard / libapi ---- */
extern void InitCARD(long val);
extern long StartCARD(void);
extern long StopCARD(void);
extern void _bu_init(void);

#endif /* PSYQ_H */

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
#define CdlSetmode 0x0E
#define CdlPause 0x09
#define CdlSeekL 0x15
#define CdlSeekP 0x16

/* CdlSetmode mode bits */
#define CdlModeSize1 0x20
#define CdlModeSpeed 0x80

extern int CdInit(void);
extern CdlFILE *CdSearchFile(CdlFILE *fp, char *name);
extern int CdControl(u_char com, u_char *param, u_char *result);
extern int CdControlF(u_char com, u_char *param);

/* ---- libspu ---- */
#define SpuOff 0
extern void SpuSetKey(long on_off, unsigned long voice_bit);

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

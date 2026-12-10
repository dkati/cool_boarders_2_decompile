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
#define CdlPause 0x09
#define CdlSeekL 0x15
#define CdlSeekP 0x16

extern int CdInit(void);
extern CdlFILE *CdSearchFile(CdlFILE *fp, char *name);
extern int CdControlF(u_char com, u_char *param);

/* ---- libcard / libapi ---- */
extern void InitCARD(long val);
extern long StartCARD(void);
extern long StopCARD(void);
extern void _bu_init(void);

#endif /* PSYQ_H */

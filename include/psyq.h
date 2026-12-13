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
#define CdlReadN 0x06
#define CdlSetmode 0x0E
#define CdlPause 0x09
#define CdlSeekL 0x15
#define CdlSeekP 0x16
#define CdlGetlocP 0x11

/* CdlNop status bits */
#define CdlStatPlay 0x80

/* CdlSetmode mode bits */
#define CdlModeRept 0x04
#define CdlModeSize1 0x20
#define CdlModeSpeed 0x80

extern int CdInit(void);
extern CdlFILE *CdSearchFile(CdlFILE *fp, char *name);
extern int CdControl(u_char com, u_char *param, u_char *result);
extern int CdControlF(u_char com, u_char *param);
extern int CdControlB(u_char com, u_char *param, u_char *result);
extern int CdRead(int sectors, u_long *buf, int mode);
extern int CdReadSync(int mode, u_char *result);
extern int CdPosToInt(CdlLOC *p);
extern CdlLOC *CdIntToPos(int i, CdlLOC *p);
extern void CdFlush(void);
extern int CdGetSector(void *madr, int size);

typedef struct {
    u_char val0; /* CD left -> SPU left */
    u_char val1; /* CD left -> SPU right */
    u_char val2; /* CD right -> SPU right */
    u_char val3; /* CD right -> SPU left */
} CdlATV;
extern int CdMix(CdlATV *vol);
extern void *CdSyncCallback(void (*func)());
extern void *CdReadyCallback(void (*func)());

/* ---- libgpu ---- */
typedef struct {
    unsigned addr : 24;
    unsigned len : 8;
    u_char r0, g0, b0, code;
} P_TAG;
typedef struct { /* the part of it that an entry of an ordering table has too */
    unsigned addr : 24;
    unsigned len : 8;
} P_LINK;

typedef struct {
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0;
    short w, h;
} TILE;

#define setlen(p, _len) (((P_LINK *)(p))->len = (u_char)(_len))
#define setaddr(p, _addr) (((P_LINK *)(p))->addr = (uptr)(_addr))
#define setcode(p, _code) (((P_TAG *)(p))->code = (u_char)(_code))
#define getaddr(p) (u_long)(((P_LINK *)(p))->addr)
#define addPrim(ot, p) setaddr(p, getaddr(ot)), setaddr(ot, p)
#define setRGB0(p, _r0, _g0, _b0) (p)->r0 = _r0, (p)->g0 = _g0, (p)->b0 = _b0
#define setXY0(p, _x0, _y0) (p)->x0 = (_x0), (p)->y0 = (_y0)
#define setWH(p, _w, _h) (p)->w = _w, (p)->h = _h
#define setTile(p) setlen(p, 3), setcode(p, 0x60)
#define setSprt16(p) setlen(p, 3), setcode(p, 0x7C)
#define setSprt(p) setlen(p, 4), setcode(p, 0x64)
#define setTile16(p) setlen(p, 2), setcode(p, 0x78)
#define getcode(p) (u_char)(((P_TAG *)(p))->code)
#define setSemiTrans(p, abe) \
    ((abe) ? setcode(p, getcode(p) | 0x02) : setcode(p, getcode(p) & ~0x02))

typedef struct {
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0;
} TILE_16;

typedef struct {
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0;
    short x1, y1;
    short x2, y2;
} POLY_F3;
#define setPolyF3(p) setlen(p, 4), setcode(p, 0x20)

typedef struct {
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0;
    short x1, y1;
    short x2, y2;
    short x3, y3;
} POLY_F4;
#define setPolyF4(p) setlen(p, 5), setcode(p, 0x28)

typedef struct {
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0;
    u_char u0, v0;
    u_short clut;
    short x1, y1;
    u_char u1, v1;
    u_short tpage;
    short x2, y2;
    u_char u2, v2;
    u_short pad1;
    short x3, y3;
    u_char u3, v3;
    u_short pad2;
} POLY_FT4;

typedef struct {
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0;
    u_char u0, v0;
    u_short clut;
    u_char r1, g1, b1, p1;
    short x1, y1;
    u_char u1, v1;
    u_short tpage;
    u_char r2, g2, b2, p2;
    short x2, y2;
    u_char u2, v2;
    u_short pad2;
    u_char r3, g3, b3, p3;
    short x3, y3;
    u_char u3, v3;
    u_short pad3;
} POLY_GT4;

typedef struct {
    u_char r, g, b, cd;
} CVECTOR;

typedef struct {
    long vx, vy, vz, pad;
} VECTOR;

typedef struct {
    short vx, vy;
} DVECTOR;

typedef struct {
    u_long tag;
    u_long code[2];
} DR_MODE;

typedef struct {
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0, x1, y1;
} LINE_F2;

typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 r1, g1, b1, p1;
    s16 x1, y1;
} LINE_G2;

typedef struct {
    u32 tag;
    u32 code[2];
} DR_TWIN;

typedef struct {
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0, x1, y1, x2, y2, x3, y3;
    u_long pad;
} LINE_F4;

typedef struct {
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0;
    u_char r1, g1, b1, pad1;
    short x1, y1;
    u_char r2, g2, b2, pad2;
    short x2, y2;
    u_char r3, g3, b3, pad3;
    short x3, y3;
} POLY_G4;
typedef struct {
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0;
    u_char r1, g1, b1, pad1;
    short x1, y1;
    u_char r2, g2, b2, pad2;
    short x2, y2;
} POLY_G3;

typedef struct {
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0;
    u_char u0, v0;
    u_short clut;
    short x1, y1;
    u_char u1, v1;
    u_short tpage;
    short x2, y2;
    u_char u2, v2;
    u_short pad1;
} POLY_FT3;

typedef struct {
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0;
    u_char u0, v0;
    u_short clut;
    u_char r1, g1, b1, p1;
    short x1, y1;
    u_char u1, v1;
    u_short tpage;
    u_char r2, g2, b2, p2;
    short x2, y2;
    u_char u2, v2;
    u_short pad2;
} POLY_GT3;
#define setPolyFT4(p) setlen(p, 9), setcode(p, 0x2C)
#define setPolyGT4(p) setlen(p, 12), setcode(p, 0x3C)
#define setLineF2(p) setlen(p, 3), setcode(p, 0x40)
#define setLineF4(p) setlen(p, 6), setcode(p, 0x4C), (p)->pad = 0x55555555
#define setPolyG4(p) setlen(p, 8), setcode(p, 0x38)

typedef struct {
    u_long tag;
    u_long code[1];
} DR_TPAGE;

extern int GetGraphType(void);

typedef struct {
    short x, y;
    short w, h;
} RECT;

typedef struct {
    u_long tag;
    u_long code[15];
} DR_ENV;

typedef struct {
    RECT clip;
    short ofs[2];
    RECT tw;
    u_short tpage;
    u_char dtd;
    u_char dfe;
    u_char isbg;
    u_char r0, g0, b0;
    DR_ENV dr_env;
} DRAWENV;

typedef struct {
    RECT disp;
    RECT screen;
    u_char isinter;
    u_char isrgb24;
    u_char pad0, pad1;
} DISPENV;

extern DRAWENV *SetDefDrawEnv(DRAWENV *env, int x, int y, int w, int h);
extern void SetDrawEnv(DR_ENV *dr_env, DRAWENV *env);
extern int LoadImage(RECT *rect, u_long *p);
extern int StoreImage(RECT *rect, u_long *p);
extern DISPENV *SetDefDispEnv(DISPENV *env, int x, int y, int w, int h);

typedef struct {
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0;
    u_char u0, v0;
    u_short clut;
    u_short w, h;
} SPRT;

typedef struct {
    u_long tag;
    u_char r0, g0, b0, code;
    short x0, y0;
    u_char u0, v0;
    u_short clut;
} SPRT_16;

extern int DrawSync(int mode);
extern void DrawOTag(u_long *p);
extern u_long *ClearOTag(u_long *ot, int n);
extern int rsin(int a);
extern int rcos(int a);
extern DRAWENV *PutDrawEnv(DRAWENV *env);
extern DISPENV *PutDispEnv(DISPENV *env);
extern void DrawPrim(void *p);
extern void SetSprt(SPRT *p);
extern void SetDrawTPage(DR_TPAGE *p, int dfe, int dtd, int tpage);
#define getTPage(tp, abr, x, y) \
    ((((tp) & 0x3) << 7) | (((abr) & 0x3) << 5) | (((y) & 0x100) >> 4) | (((x) & 0x3ff) >> 6) | \
     (((y) & 0x200) << 2))
extern int MoveImage(RECT *rect, int x, int y);
extern void SetDispMask(int mask);
extern int ResetGraph(int mode);
extern int SetVideoMode(long mode);
extern int ClearImage(RECT *rect, u_char r, u_char g, u_char b);
extern void GsInitGraph(unsigned short x, unsigned short y, unsigned short intmode,
                        unsigned short dith, unsigned short varmmode);
extern void GsDefDispBuff(unsigned short x0, unsigned short y0, unsigned short x1,
                          unsigned short y1);
extern void GsInit3D(void);
extern int DrawSyncCallback(void (*func)());

/* ---- libspu ---- */
#define SpuOff 0
extern void SpuSetKey(long on_off, unsigned long voice_bit);
extern void SpuQuit(void);

typedef struct {
    short left;
    short right;
} SpuVolume;

typedef struct {
    unsigned long voice;
    unsigned long mask;
    SpuVolume volume;
    SpuVolume volmode;
    SpuVolume volumex;
    unsigned short pitch;
    unsigned short note;
    unsigned short sample_note;
    short envx;
    unsigned long addr;
    unsigned long loop_addr;
    long a_mode;
    long s_mode;
    long r_mode;
    unsigned short ar;
    unsigned short dr;
    unsigned short sr;
    unsigned short rr;
    unsigned short sl;
    unsigned short adsr1;
    unsigned short adsr2;
} SpuVoiceAttr;

#define SPU_VOICE_VOLL (1 << 0)
#define SPU_VOICE_VOLR (1 << 1)
#define SPU_VOICE_PITCH (1 << 4)
#define SPU_VOICE_WDSA (1 << 7)

typedef struct {
    SpuVolume volume;
    long reverb;
    long mix;
} SpuExtAttr;

typedef struct {
    unsigned long mask;
    SpuVolume mvol;
    SpuVolume mvolmode;
    SpuVolume mvolx;
    SpuExtAttr cd;
    SpuExtAttr ext;
} SpuCommonAttr;

extern void SpuStart(void);
extern void SpuSetCommonAttr(SpuCommonAttr *attr);
extern long SpuSetMute(long on_off);
extern long SpuSetTransferMode(long mode);
extern unsigned long SpuSetTransferStartAddr(unsigned long addr);
extern unsigned long SpuWritePartly(unsigned char *addr, unsigned long size);
extern long SpuIsTransferCompleted(long flag);
extern unsigned long SpuSetNoiseVoice(long on_off, unsigned long voice_bit);
extern long SpuGetKeyStatus(unsigned long voice_bit);
extern void SpuSetVoiceAttr(SpuVoiceAttr *arg);
extern void SpuSetKeyOnWithAttr(SpuVoiceAttr *attr);

/* ---- libpad / libapi ---- */
extern void PadStop(void);
extern void StopPAD(void);
extern void StopCallback(void);
extern void ResetCallback(void);
extern void ChangeClearPAD(long val);
extern void InitPAD(char *bufA, long lenA, char *bufB, long lenB);
extern void SendPAD(char *bufA, long lenA, char *bufB, long lenB);
extern void StartPAD(void);
extern int open(char *name, int mode);
extern int close(int fd);
extern int read(int fd, void *buf, int n);
extern int write(int fd, void *buf, int n);
extern int lseek(int fd, unsigned int offset, int flag);
extern int format(char *fs);

/* ---- libapi ---- */
extern long TestEvent(unsigned long event);
extern long CloseEvent(unsigned long event);
extern long OpenEvent(unsigned long desc, long spec, long mode, long (*func)());
extern long EnableEvent(unsigned long event);
extern long _card_info(long chan);
extern long _card_clear(long chan);
extern long _card_load(long chan);
extern int PCcreat(char *name, int perms);
extern int PCclose(int fd);
extern void EnterCriticalSection(void);
extern void ExitCriticalSection(void);

/* ---- libetc / libc ---- */
extern int VSync(int mode);
extern int rand(void);
extern void srand(unsigned int seed);

/* ---- libcard / libapi ---- */
extern void InitCARD(long val);
extern long StartCARD(void);
extern long StopCARD(void);
extern void _bu_init(void);

#endif /* PSYQ_H */

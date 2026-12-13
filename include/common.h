#ifndef COMMON_H
#define COMMON_H

/* Use macro.inc for INCLUDE_ASM'd functions: its jlabel is global, so jump tables in
   the separate rodata .s files can reach labels inside not-yet-decompiled functions. */
#define INCLUDE_ASM_USE_MACRO_INC 1
#include "include_asm.h"

/* PsyQ-style integer types (sizes on the R3000: char 8, short 16, int/long 32) */
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

typedef unsigned char u_char;
typedef unsigned short u_short;
typedef unsigned int u_int;
typedef unsigned long u_long;

/* whole number that can hold a pointer, also in a 64-bit program */
#ifdef PORT
typedef __UINTPTR_TYPE__ uptr;
#else
typedef unsigned long uptr;
#endif

/* Files from the disc, the state passed from part to part and the 3D library's objects keep a
   pointer in 4 bytes. The game's memory is below 4 GB, so it fits there in a 64-bit program too.
   FROM32: the pointer in such a number; TO32: the number for a pointer */
#ifdef PORT
#define FROM32(type, n) ((type)(uptr)(u32)(n))
#define TO32(p) ((s32)(uptr)(p))
#else
#define FROM32(type, n) ((type)(n))
#define TO32(p) ((s32)(p))
#endif

/* Files from the disc, the state passed from part to part and the 3D library's objects keep a
   pointer in 4 bytes. The game's memory is below 4 GB, so it fits there in a 64-bit program too.
   FROM32: the pointer in such a number; TO32: the number for a pointer */
#ifdef PORT
#define FROM32(type, n) ((type)(uptr)(u32)(n))
#define TO32(p) ((s32)(uptr)(p))
#else
#define FROM32(type, n) ((type)(n))
#define TO32(p) ((s32)(p))
#endif

/* Files from the disc, the state passed from part to part and the 3D library's objects keep a
   pointer in 4 bytes. The game's memory is below 4 GB, so it fits there in a 64-bit program too.
   FROM32: the pointer in such a number; TO32: the number for a pointer */
#ifdef PORT
#define FROM32(type, n) ((type)(uptr)(u32)(n))
#define TO32(p) ((s32)(uptr)(p))
#else
#define FROM32(type, n) ((type)(n))
#define TO32(p) ((s32)(p))
#endif

/* Files from the disc, the state passed from part to part and the 3D library's objects keep a
   pointer in 4 bytes. The game's memory is below 4 GB, so it fits there in a 64-bit program too.
   FROM32: the pointer in such a number; TO32: the number for a pointer */
#ifdef PORT
#define FROM32(type, n) ((type)(uptr)(u32)(n))
#define TO32(p) ((s32)(uptr)(p))
#else
#define FROM32(type, n) ((type)(n))
#define TO32(p) ((s32)(p))
#endif

#define NULL ((void *)0)

#endif /* COMMON_H */

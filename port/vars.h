/* The game's variables: one block in the PC program for the main program and one for each overlay
 * (made by tools/port/gen_vars.py). PS1 addresses of variables are only used to find them. */
#pragma once
#include "runtime.h"

/* A variable with pointers in it is larger than on the PS1, so it has a place of its own.
 * Its parts: where they are on the PS1 and here, and how many bytes; 0 = a pointer */
typedef struct {
    u32 from, to, size;
} VarPart;
typedef struct {
    u32 addr, size; /* on the PS1 */
    u8 *at;
    const VarPart *parts;
    int part_count;
} MovedVar;

typedef struct {
    const char *name;
    u8 *at;
    u32 start, size;     /* the PS1's addresses */
    const u32 *pointers; /* offsets of the words that point to variables */
    int pointer_count;
    void *entry;         /* the overlay's main function */
    const MovedVar *moved;
    int moved_count;
} VarBlock;

extern const VarBlock var_blocks[]; /* [0] is the main program */
extern const int var_block_count;

/* a variable of the main program, by its PS1 address */
extern u8 main_vars[];
/* (gen_vars.py checks that it is not one that has moved: those have a name) */
#define MAIN_VAR(a) ((u32)(uintptr_t)main_vars + ((a) - 0x80010000u))

extern u8 g_NextPrim[]; /* libgs: GsOUT_PACKET_P, where the next packet goes */
#define NEXT_PRIM ((u32)(uintptr_t)g_NextPrim)

/* The C code needs more stack than the PS1's 2 MB have left, so it gets one among the
 * game's variables, where the GPU's links reach it too */
extern u8 game_stack[];
extern u8 game_packets[]; /* what a race draws: two buffers (port_packets in vars.c) */
enum { GAME_STACK = 0x80000, GAME_PACKETS = 0x80000 }; /* as in gen_vars.py */
enum { PORT_PIECES_MOST = 48 }; /* pieces of a course drawn in a frame, at most (port_pieces_drawn) */
s32 port_pieces_ahead(s32 ps1);
s32 *port_pieces_drawn(void);

void vars_start(const u8 *exe, u32 addr, u32 size); /* starting values from the disc's program */
u32 vars_find(u32 addr);        /* where the variable at a PS1 address is now (debugging) */

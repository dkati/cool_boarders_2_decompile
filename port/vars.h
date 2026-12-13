/* The game's variables: one block in the PC program for the main program and one for each overlay
 * (made by tools/port/gen_vars.py). PS1 addresses of variables are only used to find them. */
#pragma once
#include "runtime.h"

typedef struct {
    const char *name;
    u8 *at;
    u32 start, size;     /* the PS1's addresses */
    const u32 *pointers; /* offsets of the words that point to variables */
    int pointer_count;
    void *entry;         /* the overlay's main function */
} VarBlock;

extern const VarBlock var_blocks[]; /* [0] is the main program */
extern const int var_block_count;

/* a variable of the main program, by its PS1 address */
extern u8 main_vars[];
#define MAIN_VAR(a) ((u32)(uintptr_t)main_vars + ((a) - 0x80010000u))

void vars_start(const u8 *exe, u32 addr, u32 size); /* starting values from the disc's program */
u32 vars_find(u32 addr);        /* where the variable at a PS1 address is now (debugging) */

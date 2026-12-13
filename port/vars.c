/* The game's variables get their starting values: those of the main program once, from the program on
 * the disc; those of an overlay (a menu, a race) each time it starts, from its file, which the game
 * has just loaded. */
#include "vars.h"
#include <stdio.h>

void rt_fatal(CPU *c, const char *fmt, ...);
void rt_c_to_c(u32 addr);
const OverlayInfo *rt_current_overlay(void);

static const VarBlock *overlay = &var_blocks[0]; /* the one that runs */

static u32 find(const VarBlock *b, u32 addr)
{
    return addr - b->start < b->size ? (u32)(uintptr_t)b->at + (addr - b->start) : 0;
}

u32 vars_find(u32 addr)
{
    u32 a = find(&var_blocks[0], addr);
    if (!a)
        a = find(overlay, addr);
    return a ? a : addr;
}

/* pointers to other variables hold PS1 addresses on the disc */
static void fix_pointers(const VarBlock *b)
{
    overlay = b;
    for (int i = 0; i < b->pointer_count; i++) {
        u32 *p = (u32 *)(b->at + b->pointers[i]);
        *p = vars_find(*p);
    }
}

void vars_start(const u8 *exe, u32 addr, u32 size)
{
    const VarBlock *b = &var_blocks[0];
    if (addr != b->start || size > b->size)
        rt_fatal(0, "the game's program has another size");
    /* lists of packets can be in them (link_ptr in runtime.h) */
    for (int i = 0; i < var_block_count; i++)
        if ((u32)(uintptr_t)var_blocks[i].at + var_blocks[i].size - PROGRAM_16M > 0x1000000u)
            rt_fatal(0, "the program is too large: variables above %08X", PROGRAM_16M + 0x1000000u);
    memcpy(b->at, exe, size);
    fix_pointers(b);
}

/* game.c: the overlay that has been loaded takes over (its function at the PS1's 0x8005AB6C) */
s32 port_run_overlay(void *state)
{
    const OverlayInfo *o = rt_current_overlay();
    for (int i = 1; o && i < var_block_count; i++) {
        const VarBlock *b = &var_blocks[i];
        if (strcmp(b->name, o->name))
            continue;
        memcpy(b->at, rt_ptr(b->start, 4), b->size);
        fix_pointers(b);
        rt_c_to_c(0x8005AB6Cu);
        return ((s32 (*)(void *))b->entry)(state);
    }
    rt_fatal(0, "the overlay in memory is not known");
    return -1;
}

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
    for (int i = 0; i < b->moved_count; i++) {
        const MovedVar *v = &b->moved[i];
        u32 in = addr - v->addr;
        if (in >= v->size)
            continue;
        const VarPart *p = v->parts;
        while (p + 1 < v->parts + v->part_count && p[1].from <= in)
            p++;
        return (u32)(uintptr_t)v->at + p->to + (in - p->from);
    }
    return addr - b->start < b->size ? (u32)(uintptr_t)b->at + (addr - b->start) : 0;
}

u32 vars_find(u32 addr)
{
    u32 a = find(&var_blocks[0], addr);
    if (!a)
        a = find(overlay, addr);
    return a ? a : addr;
}

/* pointers to other variables hold PS1 addresses on the disc; then the variables that have places of
 * their own get their values */
static void fix_pointers(const VarBlock *b)
{
    overlay = b;
    for (int i = 0; i < b->pointer_count; i++) {
        u32 *p = (u32 *)(b->at + b->pointers[i]);
        *p = vars_find(*p);
    }
    for (int i = 0; i < b->moved_count; i++) {
        const MovedVar *v = &b->moved[i];
        const u8 *from = b->at + (v->addr - b->start);
        for (const VarPart *p = v->parts; p < v->parts + v->part_count; p++) {
            if (p->size)
                memcpy(v->at + p->to, from + p->from, p->size);
            else
                *(uptr *)(v->at + p->to) = *(const u32 *)(from + p->from);
        }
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
    if ((u32)(uintptr_t)game_packets + GAME_PACKETS - PROGRAM_16M > 0x1000000u)
        rt_fatal(0, "the program is too large: its packet buffers are above %08X", PROGRAM_16M + 0x1000000u);
    memcpy(b->at, exe, size);
    fix_pointers(b);
}

void state_start(const void *main_state); /* state.c */

/* For state.c: memory and variables are those of the moment when this overlay began, and so it begins again */
s32 vars_run_again(void *state)
{
    const OverlayInfo *o = rt_current_overlay();
    for (int i = 1; o && i < var_block_count; i++)
        if (!strcmp(var_blocks[i].name, o->name)) {
            overlay = &var_blocks[i];
            rt_c_to_c(0x8005AB6Cu);
            return ((s32 (*)(void *))overlay->entry)(state);
        }
    rt_fatal(0, "the saved state has no race in it");
    return -1;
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
        state_start(state);
        rt_c_to_c(0x8005AB6Cu);
        return ((s32 (*)(void *))b->entry)(state);
    }
    rt_fatal(0, "the overlay in memory is not known");
    return -1;
}

/* How many pieces of the course a race draws ahead of the rider: twice as many as on the PS1, so that the course,
 * its trees and its signs come into view further away. The pieces drawn in a frame are listed here, not in the game's
 * memory, where there is room for 20 (src/ovl/shared/Course_Draw.c, Course_DrawPiece.c). */
s32 port_pieces_ahead(s32 ps1) { return ps1 * 2; }

s32 *port_pieces_drawn(void)
{
    static s32 list[PORT_PIECES_MOST];
    return list;
}

/* Where a race puts what it draws in a frame. The game's own buffers are only as large as the PS1
 * needed: the wide picture shows more, so these are larger. */
void *port_packets(s32 buf)
{
    return game_packets + (buf & 1) * (GAME_PACKETS / 2);
}

/* Room left in the race's buffer that is being filled (for the kickers, src/ovl/shared/kickers.h, which the game's
 * own drawing does not count on) */
s32 port_packets_left(void)
{
    u32 at = MEM_LW(NEXT_PRIM), from = (u32)(uintptr_t)game_packets, half = GAME_PACKETS / 2;
    if (at < from || at >= from + GAME_PACKETS)
        return 0;
    return (s32)(from + (at - from < half ? half : GAME_PACKETS) - at);
}

/* The new grabs in the game: the movements made from the figure's own (new_grabs.c), and room for the button
 * sequences. The game keeps the places of the frames in 4 bytes, so the movements are below 4 GB */
#include "new_grabs.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

typedef int32_t s32;
enum { MADE = 64, SLOT = 16 << 10, RIDERS = 16 };

/* each movement made has a slot of its own */
static uint8_t *room, *slot;

static void *in_slot(size_t n) { return n <= SLOT ? slot : NULL; }

static uint32_t sum_of(const uint8_t *m)
{
    uint32_t s = 2166136261u;
    for (int i = 0; i < 64; i++)
        s = (s ^ m[i]) * 16777619u;
    return s;
}

/* lists: those of the figure (Figure.lists), each 8 bytes into its movement */
s32 *port_grab_move(s32 **lists, s32 move)
{
    static struct { const uint8_t *base; uint32_t sum; s32 move; int there; } done[MADE];
    static int next;
    int fakie = move >= NEW_GRAB_MOVE + NEW_GRAB_FAKIE, k = move - NEW_GRAB_MOVE - (fakie ? NEW_GRAB_FAKIE : 0);
    if (k < 0 || k >= NEW_MOVES)
        return NULL;
    const uint8_t *base = (const uint8_t *)lists[new_grab_base(k, fakie)] - 8;
    uint32_t sum = sum_of(base);
    for (int i = 0; i < MADE; i++)
        if (done[i].there && done[i].base == base && done[i].move == move && done[i].sum == sum)
            return (s32 *)(room + (size_t)i * SLOT);
    for (uintptr_t at = 0x6D000000u; !room && at > 0x40000000u; at -= MADE * SLOT)
        room = VirtualAlloc((void *)at, MADE * SLOT, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    if (!room)
        return (s32 *)base;
    slot = room + (size_t)next * SLOT;
    uint8_t *m = new_grab_make(base, 1, move, in_slot);
    if (!m)
        return (s32 *)base;
    uint32_t frames = (uint32_t)((s32 *)m)[1];
    for (uint32_t i = 0; i < frames; i++) /* as Anim_Relocate */
        ((s32 *)m)[2 + i] += (s32)(uintptr_t)m;
    m[1] = (uint8_t)-2;
    done[next].base = base;
    done[next].sum = sum;
    done[next].move = move;
    done[next].there = 1;
    next = (next + 1) % MADE;
    return (s32 *)m;
}

void *port_grab_commands(const void *rider, s32 size)
{
    static struct { const void *rider; uint8_t *room; } riders[RIDERS];
    for (int i = 0; i < RIDERS; i++)
        if (riders[i].rider == rider)
            return riders[i].room;
    for (int i = 0; i < RIDERS; i++)
        if (!riders[i].rider) {
            riders[i].rider = rider;
            riders[i].room = calloc(1, (size_t)size);
            return riders[i].room;
        }
    return NULL;
}

/* the tricks on the snow, by rider (src/ovl/rider.h) */
void *port_snow(const void *rider, s32 size)
{
    static struct { const void *rider; void *snow; } riders[RIDERS];
    for (int i = 0; i < RIDERS; i++)
        if (riders[i].rider == rider)
            return riders[i].snow;
    for (int i = 0; i < RIDERS; i++)
        if (!riders[i].rider) {
            riders[i].rider = rider;
            riders[i].snow = calloc(1, (size_t)size);
            return riders[i].snow;
        }
    return NULL;
}

const char *port_grab_name(s32 k) { return new_grab_name(k); }
const char *port_air_name(s32 k) { return new_air_name(k); }
s32 port_air_points(s32 k) { return new_air_points(k); }
s32 port_air_frames(s32 k, s32 more) { return new_air_frames(k, more); }
s32 port_grab_points(s32 k) { return new_grab_points(k); }

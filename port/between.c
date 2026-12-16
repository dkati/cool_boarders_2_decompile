/* 60 pictures a second in races: the game works out a race 30 times a second and draws each moment once. Between two
 * of them src/ovl/shared/Race_DrawFrame.c draws one more picture: the riders and the camera halfway between the moment
 * before and this one. Here is the memory for it: the game's memory as it was after the last moment was drawn (old),
 * and as it is now (kept), so that the picture between can be drawn in the game's memory and all of it put back after.
 * So what the game works with never sees the picture between: speed, physics, records and save states stay the same. */
#include "runtime.h"
#include "vars.h"
#include <stdlib.h>
#include <string.h>

enum { NO_RAM = 0x10000, NO_RAM_END = 0x50000, SCRATCH = 0x400 }; /* as port/state.c: the main program's place stays */
#define VARS_SIZE ((u32)(game_stack - main_vars))

extern int opt_sixty;           /* settings.c: sixty_fps */
extern volatile int game_speed; /* platform.c: more than 1 while fast forward is held */
s32 port_redraw;      /* 1 while the picture between is drawn: src/ovl/shared/Rider_DrawView.c only draws */

typedef struct {
    u8 low[NO_RAM], high[RAM_SIZE - NO_RAM_END], scratch[SCRATCH];
    u8 *vars;
    int ok;
} Memory;
static Memory *memory[2]; /* the moment before, this one */
static int old_one;

static u8 *ram(u32 at) { return (u8 *)(uptr)(0x80000000u + at); }

static int room(void)
{
    for (int i = 0; i < 2; i++) {
        if (!memory[i])
            memory[i] = calloc(1, sizeof *memory[i]);
        if (memory[i] && !memory[i]->vars)
            memory[i]->vars = malloc(VARS_SIZE);
        if (!memory[i] || !memory[i]->vars)
            return 0;
    }
    return 1;
}

static void keep(Memory *m)
{
    memcpy(m->low, ram(0), sizeof m->low);
    memcpy(m->high, ram(NO_RAM_END), sizeof m->high);
    memcpy(m->scratch, (void *)0x1F800000u, sizeof m->scratch);
    memcpy(m->vars, main_vars, VARS_SIZE);
    m->ok = 1;
}

static void put(const Memory *m)
{
    memcpy(ram(0), m->low, sizeof m->low);
    memcpy(ram(NO_RAM_END), m->high, sizeof m->high);
    memcpy((void *)0x1F800000u, m->scratch, sizeof m->scratch);
    memcpy(main_vars, m->vars, VARS_SIZE);
}

void port_between_forget(void);

static void unblank(void); /* below */

/* After a moment is drawn: keep the memory. 1 = the moment before is there too, so a picture between can be drawn */
s32 port_between_keep(void)
{
    if (!opt_sixty || game_speed > 1 || !room()) { /* fast forward shows only every so many pictures: none between */
        port_between_forget();
        return 0;
    }
    keep(memory[!old_one]);
    return memory[old_one]->ok;
}

/* The same place (of the game's memory) in the moment before; NULL for what is not kept */
void *port_between_old(const void *p)
{
    const Memory *m = memory[old_one];
    u32 a = (u32)(uptr)p;
    u8 *v = (u8 *)(uptr)p;
    if (!m || !m->ok)
        return NULL;
    if (a >= 0x80000000u && a < 0x80000000u + NO_RAM)
        return (void *)(m->low + (a - 0x80000000u));
    if (a >= 0x80000000u + NO_RAM_END && a < 0x80000000u + RAM_SIZE)
        return (void *)(m->high + (a - 0x80000000u - NO_RAM_END));
    if (a >= 0x1F800000u && a < 0x1F800000u + SCRATCH)
        return (void *)(m->scratch + (a - 0x1F800000u));
    if (v >= main_vars && v < main_vars + VARS_SIZE)
        return (void *)(m->vars + (v - main_vars));
    return NULL;
}

/* The picture between is drawn: the memory of this moment back, but what the 3D library (port/libgs.c) knows of the two
   pictures on the screen as the drawing left it: which one is shown, which drawn into. This moment becomes the one before */
void port_between_done(void)
{
    static const u32 gs[][2] = {
        {0x80058BA0u, 0x80058C20u}, /* GS_DRAWENV, GS_DISPENV, GS_OFFSET */
        {0x80058F70u, 0x80058F78u}, /* GS_CLIP */
        {0x8005AB38u, 0x8005AB48u}, /* GS_FRAME, GS_ACTIVE, GS_GPU_OFFSET */
    };
    unblank();
    u8 keep_gs[0x80 + 8 + 0x10], *k = keep_gs;
    for (int i = 0; i < 3; i++)
        memcpy(k, (void *)(uptr)MAIN_VAR(gs[i][0]), gs[i][1] - gs[i][0]), k += gs[i][1] - gs[i][0];
    put(memory[!old_one]);
    k = keep_gs;
    for (int i = 0; i < 3; i++)
        memcpy((void *)(uptr)MAIN_VAR(gs[i][0]), k, gs[i][1] - gs[i][0]), k += gs[i][1] - gs[i][0];
    old_one = !old_one;
}

/* For src/ovl/shared/Race_DrawFrame.c: three drawing tables (0x800 words) of its own; NULL if there is no room */
u32 *port_between_table(s32 which)
{
    static u32 *table[3];
    which = which < 0 || which > 2 ? 0 : which;
    if (!table[which])
        table[which] = malloc(0x800 * 4);
    return table[which];
}

/* For src/ovl/shared/Hud_Draw.c and Rider_DrawArrow(2).c: the arrow down the course in the picture between, at the angle
   and the size halfway between the two moments: [0] on, [1] the angle, [2] the size */
s32 port_arrow_between[3];

/* Packets of this moment left out of the picture between (their length 0: still linked, not drawn), put back after it */
static struct { u32 *at, was; } blanked[256];
static int blanks;

void port_between_blank(u32 *p)
{
    if (blanks < (int)(sizeof blanked / sizeof *blanked)) {
        blanked[blanks].at = p;
        blanked[blanks++].was = *p;
        *p &= 0xFFFFFF;
    }
}

static void unblank(void)
{
    while (blanks > 0) {
        blanks--;
        *blanked[blanks].at = blanked[blanks].was;
    }
}

/* For src/ovl/shared/Rider_DrawView.c: the drawing table once the panels and words of the moment are in it */
void port_between_hud(void *org)
{
    u32 *t = port_between_table(0);
    if (t)
        memcpy(t, org, 0x800 * 4);
}

/* No picture between this time (paused, a menu over the race): the next one starts again */
void port_between_forget(void)
{
    for (int i = 0; i < 2; i++)
        if (memory[i])
            memory[i]->ok = 0;
}

/* After port_between_keep: no picture between, this moment becomes the moment before */
void port_between_skip(void) { old_one = !old_one; }

/* One screen refresh, without what VSync does more (save states wait there: not while the memory is the picture's) */
void rt_wait_vblank(void);
void port_between_wait(void) { rt_wait_vblank(); }

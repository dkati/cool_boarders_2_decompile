/* Save and load state with the whole program, without window, sound and player: tools/port/statetest.sh.
 *   CB2_TEST="save|load MODE COURSE" CB2_NOTES=FILE
 * A race starts as the menus start it. save: after some seconds it is paused and saved through the pause menu. It
 * goes on with certain buttons, and what the first rider does is noted (FILE). Then the state is loaded, the same
 * buttons are pressed, and the rider must do the same. load: another program, with its code at other places, loads
 * the state while the game's warning is shown, and the rider must do the same again. */
#include "vars.h"
#include "state.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

extern volatile int state_wanted;
extern u16 rt_pad_buttons[2];
s32 __real_port_run_overlay(void *state);
s32 __real_port_state_point(const StateVar *v, s32 count, s32 paused);
void __real_plat_frame(void);
const OverlayInfo *rt_current_overlay(void);
s32 gm_State_GoRace(void *state, s32 arg);
void port_rival_set(s32 player, s32 rival);
void gm_Heap_Init(s32 start, s32 end);
extern u8 g_SetupBlock[];
extern char __bss_end__[];

#define EACH(X) X(bp) X(free) X(hp) X(omt) X(sbc1) X(sbc2) X(tm) X(vs)
#define RIDERS(o) extern u8 *o##_c_g_Riders[];
EACH(RIDERS)

enum { UP = 0x10, RIGHT = 0x20, DOWN = 0x40, LEFT = 0x80, START = 0x08, CROSS = 0x4000, SQUARE = 0x8000 };
enum { AFTER = 240 };
static int second, mode, course, rival, before = 240, after = AFTER; /* pictures before the pause and after it */
static const char *file;
static u32 note[AFTER], last[0x2000]; /* last: the first rider when it went on */
static int part, at, wrong, races, races_seen;
static u16 buttons;
static int in_race, since; /* since: pictures since the race's loop was last seen */

static void end(void)
{
    printf("%s, mode %d, course %d, rider %d: %d wrong\n", second ? "other program" : "same program", mode, course, rival, wrong);
    fflush(stdout);
    TerminateProcess(GetCurrentProcess(), wrong != 0);
}

/* The controller, after platform.c has read it */
void __wrap_plat_frame(void)
{
    static int frames;
    __real_plat_frame();
    if (++since > 60 && (races > 1 || part == 6)) { /* what comes after a race, and the standings */
        in_race = 0;
        buttons = frames / 20 % 2 ? START : CROSS;
    }
    rt_pad_buttons[0] = (u16)~(in_race || frames % 20 < 10 ? buttons : 0);
    if (++frames > 20000) {
        printf("wrong: nothing happens any more (part %d, %d)\n", part, at);
        if (getenv("CB2_CODE"))
            DebugBreak();
        wrong++;
        end();
    }
}

/* In a race at once, so that the same picture of it always gets the same buttons */
u32 __real_gm_Pad_Read(s32 port, u8 *info);
u32 __wrap_gm_Pad_Read(s32 port, u8 *info)
{
    u32 now = __real_gm_Pad_Read(port, info);
    return port == 0 && in_race ? (u32)(u16)(buttons << 8 | buttons >> 8) : now;
}

s32 __wrap_port_run_overlay(void *state)
{
    if (part == 6)
        end();
    if (races++ != 1) {
        if (races == 1 && second)
            state_wanted = 2; /* loaded while the first one runs */
        buttons = START; /* also for what comes before a race */
        in_race = 0;
        return __real_port_run_overlay(state);
    }
    /* in place of the main menu. The competition shows its standings until Start is pressed */
    buttons = START;
    if (second) {
        printf("wrong: the state was not loaded\n");
        wrong++;
        end();
    }
    memset(g_SetupBlock, 0, 20); /* riders and boards */
    *(s16 *)(void *)(g_SetupBlock + 0x14) = (s16)course;
    *(s32 *)(void *)(g_SetupBlock + 0x18) = mode == 1 ? 0 : mode; /* the competition begins with a jump */
    for (int i = 0; i < 16; i++)
        ((s32 *)state)[i] = 0;
    memset((void *)0x80180000u, 0, 0x71E00); /* no recorded run */
    gm_Heap_Init((s32)0x800B0000u, (s32)0x80180000u); /* the menus have freed theirs */
    port_rival_set(0, rival);
    return gm_State_GoRace(state, 0);
}

static int is_code(u32 v)
{
    u32 from = (u32)(uptr)game_stack;
    return v >= from && v < (u32)(uptr)__bss_end__ && v - (u32)(uptr)game_packets >= GAME_PACKETS;
}

/* What the first rider is and does. show: what is different from the last time with show = 1 */
static u32 rider(const StateVar *v, int show)
{
    const char *name = rt_current_overlay()->name;
    const u32 *r = NULL;
#define FIND(o) if (!strcmp(name, #o)) r = (const u32 *)(const void *)o##_c_g_Riders[0];
    EACH(FIND)
    u32 h = 1;
    int shown = 0;
    for (int i = 0; i < *(s32 *)v[0].at / 4; i++)
        if (!is_code(r[i])) {
            if (show == 2 && last[i] != r[i] && shown++ < 12)
                printf("  at %X: %08X, now %08X\n", i * 4, last[i], r[i]);
            if (show == 1)
                last[i] = r[i];
            h = (h ^ r[i]) * 0x01000193u, h ^= h >> 13;
        }
    return h;
}

static const s32 *find(const StateVar *v, s32 count, const char *name)
{
    for (int i = 0; i < count; i++)
        if (!strcmp(v[i].name, name))
            return v[i].at;
    return NULL;
}

static u16 playing(int k)
{
    return (u16)((k % 90 < 50 ? CROSS : 0) | (k / 30 % 3 == 0 ? LEFT : k / 30 % 3 == 1 ? RIGHT : UP));
}

/* Words in the saved data that are addresses in this program: state.c leaves them out, and the start of a race must
 * make them again */
static void show_code(void)
{
    int n = 0;
    for (u32 *p = (u32 *)(void *)main_vars; p < (u32 *)(void *)game_stack; p++)
        if (is_code(*p) && n++ < 40)
            printf("  variable %08X: %08X\n", (u32)(uptr)p, *p);
    for (u32 *p = (u32 *)0x80050000u; p < (u32 *)0x80200000u; p++)
        if (is_code(*p) && n++ < 40)
            printf("  memory %08X: %08X\n", (u32)(uptr)p, *p);
}

s32 __wrap_port_state_point(const StateVar *v, s32 count, s32 paused)
{
    const s32 *state = find(v, count, "state");
    static int loaded, goes;
    static u32 whole;
    in_race = 1, since = 0;
    if (mode == 1 && !strcmp(rt_current_overlay()->name, "sbc1")) { /* the jump before this race */
        buttons = playing(++at);
        return __real_port_state_point(v, count, paused);
    }
    if (!races_seen++)
        at = 0;
    int saves = state_wanted == 1 && paused;
    if (saves)
        whole = rider(v, 0);
    s32 r = __real_port_state_point(v, count, paused);
    at++;
    paused = *state == 1 || *state == 2;
    if (r) {
        loaded = 1;
        part = 3, at = 0;
        if (*state != 2) {
            printf("wrong: the loaded race is not paused\n");
            wrong++;
        }
        if (whole && rider(v, 0) != whole) {
            printf("wrong: the loaded rider is another\n");
            wrong++;
        }
    }
    switch (part) {
    case 0: /* ride, then pause */
        buttons = at < before ? playing(at) : at % 10 < 3 ? START : 0;
        if (paused)
            part = 1, at = 0, buttons = 0;
        break;
    case 1: /* two lines up (there is no state to load yet), and take it. Two players have no Exit */
        buttons = at == 10 || (at == 20 && mode != 3) ? UP : at == 30 ? CROSS : 0;
        if (at > 60) {
            printf("wrong: the menu does not save\n");
            wrong++;
            end();
        }
        if (saves) {
            if (GetFileAttributesA(getenv("CB2_STATE")) == INVALID_FILE_ATTRIBUTES) {
                printf("wrong: nothing was saved\n");
                wrong++;
                end();
            }
            if (getenv("CB2_CODE"))
                show_code();
            part = 2, at = 0;
        }
        break;
    case 2: /* now "load" is there too: three lines down to the first, and go on */
        buttons = at == 10 || at == 20 || (at == 30 && mode != 3) ? DOWN : at == 40 ? CROSS : 0;
        goes = 0;
        if (!paused)
            part = 4, at = 0;
        break;
    case 3: /* loaded: it stands on the first line */
        buttons = at == 40 ? CROSS : 0; /* after as many pictures as above */
        goes = 0;
        if (!paused)
            part = 4, at = 0;
        break;
    }
    if (part == 6) /* pause and take the last line: the next menu must come */
        buttons = !paused ? at % 10 < 3 ? START : 0 : at % 30 == 10 ? UP : at % 30 == 20 ? CROSS : 0;
    if (part == 4) {
        if (goes < after) {
            u32 now = rider(v, goes ? 0 : loaded ? 2 : 1);
            if (!loaded)
                note[goes] = now;
            else if (note[goes] != now) {
                printf("wrong: the rider does something else after %d pictures\n", goes);
                wrong++;
                end();
            }
            buttons = playing(goes++);
        } else if (loaded && second && mode != 3) {
            part = 6, at = 0;
        } else if (loaded) {
            end();
        } else {
            FILE *f = fopen(file, "wb");
            fwrite(note, sizeof note, 1, f);
            fwrite(last, sizeof last, 1, f);
            fclose(f);
            part = 5;
            state_wanted = 2;
        }
    }
    return r;
}

__attribute__((constructor)) static void what(void)
{
    const char *e = getenv("CB2_TEST");
    char how[8] = "";
    file = getenv("CB2_NOTES");
    if (!e || !file || sscanf(e, "%7s %d %d %d", how, &mode, &course, &rival) < 3)
        exit(2);
    second = !strcmp(how, "load");
    if (mode == 0 || mode == 5 || mode == 6) /* one jump is soon over */
        before = 60, after = 40;
    if (second) {
        FILE *f = fopen(file, "rb");
        if (!f || fread(note, sizeof note, 1, f) != 1 || fread(last, sizeof last, 1, f) != 1)
            exit(2);
        fclose(f);
    }
}

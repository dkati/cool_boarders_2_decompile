/* libgpu for the PC: the functions of PsyQ's LIBGPU SYS.OBJ the game uses, written against the
 * renderer in gpu.c. The PS1 versions queue their work, start DMA transfers and wait for the
 * GPU; here a call draws at once, so there is no queue and DrawSync never has to wait.
 * Listed in native.txt.
 * Most functions that build primitives in memory are macros in the game; the rest are at the end. */
#include "lib.h"
#include <stdlib.h>

/* gpu.c */
void gpu_gp0(u32 w);
void gpu_reset(void);
void gpu_show(int on);
void gpu_set_display(int x, int y, int mode);
void gpu_fill(int x, int y, int w, int h, u32 rgb);
void gpu_load(int x, int y, int w, int h, const u16 *p);
void gpu_store(int x, int y, int w, int h, u16 *p);

void rt_tick(u32 cycles);

enum { VRAM_W = 1024, VRAM_H = 512, GRAPH_TYPE = 3 };
/* an empty list entry ending an ordering table; in the PS1 program's data */
#define OT_END 0x04E10Cu

static DRAWENV draw_env;
static DISPENV disp_env;
static u8 debug_level, queue_mode = 1;


static int clamp(int v, int max)
{
    return v < 0 ? 0 : v > max ? max : v;
}

/* ---- set-up -------------------------------------------------------------- */
s32 pc_ResetGraph(s32 mode)
{
    mode &= 7;
    if (mode == 0 || mode == 3 || mode == 5) {
        if (mode != 3 || !draw_env.clip.w)
            gpu_reset();
        memset(&draw_env, 0xFF, sizeof draw_env);
        memset(&disp_env, 0xFF, sizeof disp_env);
        debug_level = 0;
        queue_mode = 1;
        return GRAPH_TYPE;
    } else {
        return 0;
    }
}

s32 pc_SetGraphDebug(s32 level)
{
    u8 old = debug_level;
    debug_level = (u8)level;
    return old;
}

s32 pc_GetGraphDebug(void) { return debug_level; }

s32 pc_SetGraphQueue(s32 mode) /* no queue on the PC */
{
    u8 old = queue_mode;
    queue_mode = (u8)mode;
    return old;
}

s32 pc_GetGraphType(void) { return GRAPH_TYPE; }

u32 pc_DrawSyncCallback(void) { return 0; } /* the game only ever clears it */

s32 pc_DrawSync(void)
{
    rt_tick(120); /* some time passes in loops that wait */
    return 0;
}

s32 pc_GetODE(void) /* which field is shown */
{
    static u32 odd;
    rt_tick(120);
    return odd ^= 1;
}

/* ---- VRAM ---------------------------------------------------------------- */
static void clear(RECT *r, u32 rgb)
{
    r->w = clamp(r->w, VRAM_W - 1);
    r->h = clamp(r->h, VRAM_H - 1);
    gpu_gp0(0xE6000000);
    gpu_fill(r->x, r->y, r->w, r->h, rgb);
}

s32 pc_ClearImage(RECT *r, u32 red, u32 green, u32 blue)
{
    clear(r, (red & 0xFF) | (green & 0xFF) << 8 | (blue & 0xFF) << 16);
    return 0;
}

s32 pc_ClearImage2(RECT *r, u32 red, u32 green, u32 blue) { return pc_ClearImage(r, red, green, blue); }

s32 pc_LoadImage(RECT *r, const u16 *p)
{
    r->w = clamp(r->w, VRAM_W);
    r->h = clamp(r->h, VRAM_H);
    if (r->w * r->h && p)
        gpu_load(r->x, r->y, r->w, r->h, p);
    return 0;
}

s32 pc_StoreImage(RECT *r, u16 *p)
{
    r->w = clamp(r->w, VRAM_W);
    r->h = clamp(r->h, VRAM_H);
    if (r->w * r->h && p) {
        gpu_store(r->x, r->y, r->w, r->h, p);
        if (r->w * r->h & 1) /* whole words are written */
            p[r->w * r->h] = 0;
    }
    return 0;
}

s32 pc_MoveImage(RECT *r, u32 x, u32 y)
{
    if (r->w == 0 || r->h == 0) {
        return -1;
    }
    gpu_gp0(0x80000000);
    gpu_gp0((u16)r->x | (u32)(u16)r->y << 16);
    gpu_gp0((x & 0xFFFF) | y << 16);
    gpu_gp0((u16)r->w | (u32)(u16)r->h << 16);
    return 0;
}

/* ---- ordering tables and primitives --------------------------------------- */
u32 pc_ClearOTag(u32 ot, s32 n) /* each entry points to the next */
{
    u32 a = ot;
    for (; n > 1; n--, a += 4)
        MEM_SW(a, (a + 4) & 0xFFFFFF);
    MEM_SW(a, OT_END);
    return ot;
}

u32 pc_ClearOTagR(u32 ot, s32 n) /* each entry points to the one before */
{
    u32 a = ot;
    for (s32 i = 1; i < n; i++)
        MEM_SW(a + 4 * i, (a + 4 * (i - 1)) & 0x1FFFFF);
    MEM_SW(a, OT_END);
    return a;
}

/* A primitive starts with its tag: the next one's address and its length in words */
static void draw_list(u32 a)
{
    for (u32 guard = 0; guard < 0x100000; guard++) {
        const u32 *p = (const u32 *)(rt_ram + (a & 0x1FFFFC));
        u32 n = p[0] >> 24;
        for (u32 i = 1; i <= n; i++)
            gpu_gp0(p[i]);
        if (p[0] & 0x800000)
            break;
        a = p[0];
    }
}

void pc_DrawOTag(u32 ot)
{
    draw_list(ot);
}

void pc_DrawPrim(const u32 *p) /* one primitive, without its followers */
{
    u32 n = p[0] >> 24;
    for (u32 i = 1; i <= n; i++)
        gpu_gp0(p[i]);
}

/* ---- GPU commands that change the drawing settings ------------------------ */
static u32 cmd_mode(int dfe, int dtd, u32 tpage)
{
    return 0xE1000000 | (dtd ? 0x200 : 0) | (tpage & 0x9FF) | (dfe ? 0x400 : 0);
}

static u32 cmd_area(u32 op, int x, int y)
{
    return op | (u32)clamp((s16)y, VRAM_H - 1) << 10 | (u32)clamp((s16)x, VRAM_W - 1);
}

static u32 cmd_offset(int x, int y)
{
    return 0xE5000000 | (y & 0x7FFu) << 11 | (x & 0x7FFu);
}

static u32 cmd_window(const RECT *w)
{
    if (!w)
        return 0;
    return 0xE2000000 | (u32)((u8)w->y >> 3) << 15 | (u32)((u8)w->x >> 3) << 10 |
           (u32)((-w->h & 0xFF) >> 3) << 5 | (u32)((-w->w & 0xFF) >> 3);
}

static void set_prim(u32 p, u32 code0, u32 code1)
{
    MEM_SB(p + 3, 2);
    MEM_SW(p + 4, code0);
    MEM_SW(p + 8, code1);
}

void pc_SetTexWindow(u32 prim, const RECT *window) { set_prim(prim, cmd_window(window), 0); }

void pc_SetDrawArea(u32 prim, const RECT *r)
{
    set_prim(prim, cmd_area(0xE3000000, r->x, r->y),
             cmd_area(0xE4000000, r->x + r->w - 1, r->y + r->h - 1));
}

void pc_SetDrawOffset(u32 prim, const s16 *o)
{
    set_prim(prim, cmd_offset(o[0], o[1]), 0);
}

void pc_SetPriority(u32 prim, s32 check, s32 set)
{
    set_prim(prim, 0xE6000000 | (check ? 2 : 0) | (set ? 1 : 0), 0);
}

void pc_SetDrawMode(u32 prim, s32 dfe, s32 dtd, u32 tpage, const RECT *window)
{
    set_prim(prim, cmd_mode(dfe, dtd, tpage & 0xFFFF), cmd_window(window));
}

/* The primitive that sets up a drawing environment. The library fills the background with a
   rectangle (always = 1), or, when its x and w allow it, with the faster fill command. */
static void build_env(u32 *dr, const DRAWENV *e, int always)
{
    int n = 7;
    dr[1] = cmd_area(0xE3000000, e->clip.x, e->clip.y);
    dr[2] = cmd_area(0xE4000000, e->clip.x + e->clip.w - 1, e->clip.y + e->clip.h - 1);
    dr[3] = cmd_offset(e->ofs[0], e->ofs[1]);
    dr[4] = cmd_mode(e->dfe, e->dtd, e->tpage);
    dr[5] = cmd_window(&e->tw);
    dr[6] = 0xE6000000;
    if (e->isbg) {
        int x = e->clip.x, y = e->clip.y;
        u32 rgb = e->r0 | (u32)e->g0 << 8 | (u32)e->b0 << 16;
        u32 size = (u32)clamp(e->clip.w, VRAM_W - 1) | (u32)clamp(e->clip.h, VRAM_H - 1) << 16;
        if (always || (x & 0x3F) || (size & 0x3F)) {
            dr[n++] = 0x60000000 | rgb;
            x -= e->ofs[0];
            y -= e->ofs[1];
        } else {
            dr[n++] = 0x02000000 | rgb;
        }
        dr[n++] = (u16)x | (u32)(u16)y << 16;
        dr[n++] = size;
    }
    ((u8 *)dr)[3] = (u8)(n - 1);
}

void pc_SetDrawEnv(u32 *prim, const DRAWENV *e) { build_env(prim, e, 1); }

DRAWENV *pc_PutDrawEnv(DRAWENV *e)
{
    build_env(&e->tag, e, 0);
    e->tag |= 0xFFFFFF;
    for (u32 i = 0; i < e->tag >> 24; i++)
        gpu_gp0(e->code[i]);
    draw_env = *e;
    return e;
}

void pc_DrawOTagEnv(u32 ot, DRAWENV *e)
{
    build_env(&e->tag, e, 0);
    e->tag = (e->tag & 0xFF000000) | (ot & 0xFFFFFF);
    for (u32 i = 0; i < e->tag >> 24; i++)
        gpu_gp0(e->code[i]);
    draw_env = *e;
    draw_list(ot);
}

DRAWENV *pc_GetDrawEnv(DRAWENV *e)
{
    *e = draw_env;
    return e;
}

/* ---- the picture on the screen --------------------------------------------- */
void pc_SetDispMask(s32 on)
{
    if (!on)
        memset(&disp_env, 0xFF, sizeof disp_env);
    gpu_show(on != 0);
}

/* The screen rectangle (where the picture sits on a television) has no use here */
DISPENV *pc_PutDispEnv(DISPENV *e)
{
    int w = e->disp.w, mode;
    mode = w <= 280 ? 0 : w <= 352 ? 1 : w <= 400 ? 0x40 : w <= 560 ? 2 : 3;
    if (e->isrgb24)
        mode |= 0x10;
    if (e->isinter)
        mode |= 0x20;
    if (e->disp.h > 256)
        mode |= 0x24;
    e->pad0 = 0; /* NTSC */
    gpu_set_display(e->disp.x, e->disp.y, mode);
    disp_env = *e;
    return e;
}

DISPENV *pc_GetDispEnv(DISPENV *e)
{
    *e = disp_env;
    return e;
}

/* ---- set-up of environments and primitives -------------------------------- */
#define VIDEO_MODE 0x8004F3B4u /* 1 = PAL */

s32 pc_SetVideoMode(s32 mode)
{
    u32 old = MEM_LW(VIDEO_MODE);
    MEM_SW(VIDEO_MODE, mode);
    return old;
}

s32 pc_GetVideoMode(void) { return MEM_LW(VIDEO_MODE); }

DRAWENV *pc_SetDefDrawEnv(DRAWENV *e, s32 x, s32 y, s32 w, s32 h)
{
    e->clip.x = e->ofs[0] = (s16)x;
    e->clip.y = e->ofs[1] = (s16)y;
    e->clip.w = (s16)w;
    e->clip.h = (s16)h;
    e->tw.x = e->tw.y = e->tw.w = e->tw.h = 0;
    e->tpage = 10;
    e->dtd = 1;
    e->dfe = h < (MEM_LW(VIDEO_MODE) ? 289 : 257); /* drawing into the shown picture */
    e->isbg = e->r0 = e->g0 = e->b0 = 0;
    return e;
}

DISPENV *pc_SetDefDispEnv(DISPENV *e, s32 x, s32 y, s32 w, s32 h)
{
    memset(e, 0, 20);
    e->disp.x = (s16)x;
    e->disp.y = (s16)y;
    e->disp.w = (s16)w;
    e->disp.h = (s16)h;
    return e;
}

u32 pc_GetTPage(u32 colors, u32 blend, u32 x, u32 y) /* colours: 0 = 4 bit, 1 = 8 bit, 2 = 15 bit */
{
    return (colors & 3) << 7 | (blend & 3) << 5 | (y & 0x100) >> 4 | (x & 0x3FF) >> 6 | (y & 0x200) << 2;
}

u32 pc_GetClut(s32 x, s32 y)
{
    return (y << 6 | (x >> 4 & 0x3F)) & 0xFFFF;
}

static void prim_head(u32 p, int words, int code)
{
    MEM_SB(p + 3, words);
    MEM_SB(p + 7, code);
}

void pc_SetPolyFT4(u32 p) { prim_head(p, 9, 0x2C); }
void pc_SetPolyGT4(u32 p) { prim_head(p, 12, 0x3C); }
void pc_SetSprt(u32 p) { prim_head(p, 4, 0x64); }

void pc_SetDrawTPage(u32 p, s32 dfe, s32 dtd, u32 tpage) /* packet, draw into the shown picture, dither, page */
{
    MEM_SB(p + 3, 1);
    MEM_SW(p + 4, 0xE1000000u | (dfe ? 0x400 : 0) | (dtd ? 0x200 : 0) | (tpage & 0x9FF));
}

/* libgpu for the PC: the functions of PsyQ's LIBGPU SYS.OBJ the game uses, written against the
 * renderer in gpu.c. The PS1 versions queue their work, start DMA transfers and wait for the
 * GPU; here a call draws at once, so there is no queue and DrawSync never has to wait.
 * Listed in overrides.txt: arguments come in a0-a3, the result goes to v0.
 * Most functions that build primitives in memory are macros in the game; the rest are at the end. */
#include "runtime.h"
#include <stdlib.h>

typedef struct { s16 x, y, w, h; } RECT;
typedef struct {
    RECT disp, screen;
    u8 isinter, isrgb24, pad0, pad1;
} DISPENV; /* 0x14 */
typedef struct {
    RECT clip;
    s16 ofs[2];
    RECT tw;
    u16 tpage;
    u8 dtd, dfe, isbg, r0, g0, b0;
    u32 tag, code[15]; /* DR_ENV */
} DRAWENV; /* 0x5C */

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

#define ARG(n) c->r[4 + (n)]
#define PTR(type, a) ((type *)rt_ptr((a), 4))
#define RET(v) (c->r[2] = (u32)(v))

static int clamp(int v, int max)
{
    return v < 0 ? 0 : v > max ? max : v;
}

/* ---- set-up -------------------------------------------------------------- */
void ovr_ResetGraph(CPU *c)
{
    int mode = ARG(0) & 7;
    if (mode == 0 || mode == 3 || mode == 5) {
        if (mode != 3 || !draw_env.clip.w)
            gpu_reset();
        memset(&draw_env, 0xFF, sizeof draw_env);
        memset(&disp_env, 0xFF, sizeof disp_env);
        debug_level = 0;
        queue_mode = 1;
        RET(GRAPH_TYPE);
    } else {
        RET(0);
    }
}

void ovr_SetGraphDebug(CPU *c)
{
    u8 old = debug_level;
    debug_level = (u8)ARG(0);
    RET(old);
}

void ovr_GetGraphDebug(CPU *c) { RET(debug_level); }

void ovr_SetGraphQueue(CPU *c) /* no queue on the PC */
{
    u8 old = queue_mode;
    queue_mode = (u8)ARG(0);
    RET(old);
}

void ovr_GetGraphType(CPU *c) { RET(GRAPH_TYPE); }

void ovr_DrawSyncCallback(CPU *c) { RET(0); } /* the game only ever clears it */

void ovr_DrawSync(CPU *c)
{
    rt_tick(120); /* some time passes in loops that wait */
    RET(0);
}

void ovr_GetODE(CPU *c) /* which field is shown */
{
    static u32 odd;
    rt_tick(120);
    RET(odd ^= 1);
}

/* ---- VRAM ---------------------------------------------------------------- */
static void clear(RECT *r, u32 rgb)
{
    r->w = clamp(r->w, VRAM_W - 1);
    r->h = clamp(r->h, VRAM_H - 1);
    gpu_gp0(0xE6000000);
    gpu_fill(r->x, r->y, r->w, r->h, rgb);
}

void ovr_ClearImage(CPU *c) /* rect, r, g, b */
{
    clear(PTR(RECT, ARG(0)), (ARG(1) & 0xFF) | (ARG(2) & 0xFF) << 8 | (ARG(3) & 0xFF) << 16);
    RET(0);
}

void ovr_ClearImage2(CPU *c) { ovr_ClearImage(c); }

void ovr_LoadImage(CPU *c) /* rect, pixels */
{
    RECT *r = PTR(RECT, ARG(0));
    const u16 *p = PTR(u16, ARG(1));
    r->w = clamp(r->w, VRAM_W);
    r->h = clamp(r->h, VRAM_H);
    if (r->w * r->h && p)
        gpu_load(r->x, r->y, r->w, r->h, p);
    RET(0);
}

void ovr_StoreImage(CPU *c)
{
    RECT *r = PTR(RECT, ARG(0));
    u16 *p = PTR(u16, ARG(1));
    r->w = clamp(r->w, VRAM_W);
    r->h = clamp(r->h, VRAM_H);
    if (r->w * r->h && p) {
        gpu_store(r->x, r->y, r->w, r->h, p);
        if (r->w * r->h & 1) /* whole words are written */
            p[r->w * r->h] = 0;
    }
    RET(0);
}

void ovr_MoveImage(CPU *c) /* rect, x, y */
{
    RECT *r = PTR(RECT, ARG(0));
    if (r->w == 0 || r->h == 0) {
        RET(-1);
        return;
    }
    gpu_gp0(0x80000000);
    gpu_gp0((u16)r->x | (u32)(u16)r->y << 16);
    gpu_gp0((ARG(1) & 0xFFFF) | ARG(2) << 16);
    gpu_gp0((u16)r->w | (u32)(u16)r->h << 16);
    RET(0);
}

/* ---- ordering tables and primitives --------------------------------------- */
void ovr_ClearOTag(CPU *c) /* ot, n: each entry points to the next */
{
    u32 a = ARG(0);
    s32 n = (s32)ARG(1);
    RET(a);
    for (; n > 1; n--, a += 4)
        MEM_SW(a, (a + 4) & 0xFFFFFF);
    MEM_SW(a, OT_END);
}

void ovr_ClearOTagR(CPU *c) /* each entry points to the one before */
{
    u32 a = ARG(0);
    s32 n = (s32)ARG(1);
    for (s32 i = 1; i < n; i++)
        MEM_SW(a + 4 * i, (a + 4 * (i - 1)) & 0x1FFFFF);
    MEM_SW(a, OT_END);
    RET(a);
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

void ovr_DrawOTag(CPU *c)
{
    draw_list(ARG(0));
    RET(0);
}

void ovr_DrawPrim(CPU *c) /* one primitive, without its followers */
{
    const u32 *p = PTR(const u32, ARG(0));
    u32 n = p[0] >> 24;
    for (u32 i = 1; i <= n; i++)
        gpu_gp0(p[i]);
    RET(0);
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

static void set_prim(CPU *c, u32 code0, u32 code1)
{
    u32 p = ARG(0);
    MEM_SB(p + 3, 2);
    MEM_SW(p + 4, code0);
    MEM_SW(p + 8, code1);
}

void ovr_SetTexWindow(CPU *c) { set_prim(c, cmd_window(ARG(1) ? PTR(RECT, ARG(1)) : NULL), 0); }

void ovr_SetDrawArea(CPU *c)
{
    const RECT *r = PTR(RECT, ARG(1));
    set_prim(c, cmd_area(0xE3000000, r->x, r->y),
             cmd_area(0xE4000000, r->x + r->w - 1, r->y + r->h - 1));
}

void ovr_SetDrawOffset(CPU *c)
{
    const s16 *o = PTR(s16, ARG(1));
    set_prim(c, cmd_offset(o[0], o[1]), 0);
}

void ovr_SetPriority(CPU *c)
{
    set_prim(c, 0xE6000000 | (ARG(1) ? 2 : 0) | (ARG(2) ? 1 : 0), 0);
}

void ovr_SetDrawMode(CPU *c) /* prim, dfe, dtd, tpage, texture window */
{
    u32 tw = MEM_LW(c->r[29] + 0x10);
    set_prim(c, cmd_mode(ARG(1), ARG(2), ARG(3) & 0xFFFF), cmd_window(tw ? PTR(RECT, tw) : NULL));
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

void ovr_SetDrawEnv(CPU *c) { build_env(PTR(u32, ARG(0)), PTR(DRAWENV, ARG(1)), 1); }

void ovr_PutDrawEnv(CPU *c)
{
    DRAWENV *e = PTR(DRAWENV, ARG(0));
    build_env(&e->tag, e, 0);
    e->tag |= 0xFFFFFF;
    for (u32 i = 0; i < e->tag >> 24; i++)
        gpu_gp0(e->code[i]);
    draw_env = *e;
    RET(ARG(0));
}

void ovr_DrawOTagEnv(CPU *c) /* ot, env */
{
    DRAWENV *e = PTR(DRAWENV, ARG(1));
    build_env(&e->tag, e, 0);
    e->tag = (e->tag & 0xFF000000) | (ARG(0) & 0xFFFFFF);
    for (u32 i = 0; i < e->tag >> 24; i++)
        gpu_gp0(e->code[i]);
    draw_env = *e;
    draw_list(ARG(0));
}

void ovr_GetDrawEnv(CPU *c)
{
    *PTR(DRAWENV, ARG(0)) = draw_env;
    RET(ARG(0));
}

/* ---- the picture on the screen --------------------------------------------- */
void ovr_SetDispMask(CPU *c)
{
    if (!ARG(0))
        memset(&disp_env, 0xFF, sizeof disp_env);
    gpu_show(ARG(0) != 0);
}

/* The screen rectangle (where the picture sits on a television) has no use here */
void ovr_PutDispEnv(CPU *c)
{
    DISPENV *e = PTR(DISPENV, ARG(0));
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
    RET(ARG(0));
}

void ovr_GetDispEnv(CPU *c)
{
    *PTR(DISPENV, ARG(0)) = disp_env;
    RET(ARG(0));
}

/* ---- set-up of environments and primitives -------------------------------- */
#define VIDEO_MODE 0x8004F3B4u /* 1 = PAL */

void ovr_SetVideoMode(CPU *c)
{
    u32 old = MEM_LW(VIDEO_MODE);
    MEM_SW(VIDEO_MODE, ARG(0));
    RET(old);
}

void ovr_GetVideoMode(CPU *c) { RET(MEM_LW(VIDEO_MODE)); }

void ovr_SetDefDrawEnv(CPU *c) /* env, x, y, w, h */
{
    u32 env = ARG(0);
    s32 h = (s32)MEM_LW(c->r[29] + 16);
    DRAWENV *e = PTR(DRAWENV, env);
    e->clip.x = e->ofs[0] = (s16)ARG(1);
    e->clip.y = e->ofs[1] = (s16)ARG(2);
    e->clip.w = (s16)ARG(3);
    e->clip.h = (s16)h;
    e->tw.x = e->tw.y = e->tw.w = e->tw.h = 0;
    e->tpage = 10;
    e->dtd = 1;
    e->dfe = h < (MEM_LW(VIDEO_MODE) ? 289 : 257); /* drawing into the shown picture */
    e->isbg = e->r0 = e->g0 = e->b0 = 0;
    RET(env);
}

void ovr_SetDefDispEnv(CPU *c) /* env, x, y, w, h */
{
    u32 env = ARG(0);
    DISPENV *e = PTR(DISPENV, env);
    memset(e, 0, 20);
    e->disp.x = (s16)ARG(1);
    e->disp.y = (s16)ARG(2);
    e->disp.w = (s16)ARG(3);
    e->disp.h = (s16)MEM_LW(c->r[29] + 16);
    RET(env);
}

void ovr_GetTPage(CPU *c) /* colours (0 = 4 bit, 1 = 8 bit, 2 = 15 bit), blending, x, y */
{
    u32 x = ARG(2), y = ARG(3);
    RET((ARG(0) & 3) << 7 | (ARG(1) & 3) << 5 | (y & 0x100) >> 4 | (x & 0x3FF) >> 6 | (y & 0x200) << 2);
}

void ovr_GetClut(CPU *c) /* x, y */
{
    RET((ARG(1) << 6 | ((s32)ARG(0) >> 4 & 0x3F)) & 0xFFFF);
}

static void prim_head(u32 p, int words, int code)
{
    MEM_SB(p + 3, words);
    MEM_SB(p + 7, code);
}

void ovr_SetPolyFT4(CPU *c) { prim_head(ARG(0), 9, 0x2C); }
void ovr_SetPolyGT4(CPU *c) { prim_head(ARG(0), 12, 0x3C); }
void ovr_SetSprt(CPU *c) { prim_head(ARG(0), 4, 0x64); }

void ovr_SetDrawTPage(CPU *c) /* packet, draw into the shown picture, dither, page */
{
    MEM_SB(ARG(0) + 3, 1);
    MEM_SW(ARG(0) + 4, 0xE1000000u | (ARG(1) ? 0x400 : 0) | (ARG(2) ? 0x200 : 0) | (ARG(3) & 0x9FF));
}

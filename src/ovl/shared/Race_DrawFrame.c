/* for: bp comb free hp omt sbc1 sbc2 tm */
#if defined(OVL_FREE) || defined(OVL_HP) || defined(OVL_OMT)
#define SKY_COLOURS g_BackColours2
#define SLOW_REPLAY
#else
#define SKY_COLOURS g_BackColours
#endif
extern SkyColours SKY_COLOURS[];
extern s32 g_RefreshesPerFrame; /* screen refreshes per frame */
extern s16 g_ScreenLayout[10];
extern s16 g_BackCourse;
extern Rider *g_Riders[RIDERS];
extern void Hud_DrawSigns();
extern s32 Rider_DrawView();
extern void Scenery_ScrollStrip();
extern void Screen_DrawBox(DrawTable *w, s32 a1, RECT *r, u8 cr, u8 cg, u8 cb);
extern void GsSwapDispBuff();
extern void GsSetOffset();
extern void GsSetClip();
extern void GsSortClear();
#ifdef PORT
extern void port_wide_frame(void); /* port/gpu.c */
extern void port_hud_wide(void *from, void *to); /* port/gpu.c: the panels to the edges of the wide picture */
/* port/between.c: 60 pictures a second, one between each two moments of the race */
extern s32 port_between_keep(void);
extern void *port_between_old(const void *p);
extern void port_between_done(void);
extern void port_between_forget(void);
extern void port_between_skip(void);
extern void port_between_wait(void);
extern void port_mix_matrix(void *out, const void *a, const void *b, s32 k); /* port/smooth_moves.c */
extern s32 port_redraw;
extern void *port_packets(s32 buf); /* port/vars.c */
extern void GsSetWorkBase();
/* port/between.c, 0x800 words each: the drawing table of this moment with what the race drew before Race_DrawFrame
   (the speed, the white of a fall) and the panels and words of Hud_DrawSigns, which the picture between shows as they
   are: drawing them moves their animations on, so drawn again they would be a step ahead and the words would shake;
   and the whole table of this moment while the picture between is made */
extern u32 *port_between_table(s32 which);
#define Between_Hud port_between_table(0)
#define Between_Table port_between_table(1)
#define TABLE_SIZE (0x800 * 4)

/* Halfway between the old matrix (of the moment before) and this one. It is a Coord2's: what was worked out from it
   (and from the ones it hangs on) is worked out again */
static void Between_Matrix(MATRIX *m) {
    MATRIX *o = (MATRIX *)port_between_old(m);
    if (o != NULL) {
        port_mix_matrix(m, o, m, 0x800);
    }
    ((s32 *)m)[-1] = 0;
}

/* The riders, their bodies and the cameras halfway between the moment before and this one */
static void Between_Mix(void) {
    s32 i, k, far;
    Rider *r, *o;
    Camera *c, *oc;
    FigurePart *p;

    for (i = 0; i < RIDERS; i++) {
        r = g_Riders[i];
        o = r != NULL ? (Rider *)port_between_old(r) : NULL;
        if (o == NULL || r->record.active == 0 || o->record.active == 0) {
            continue;
        }
        far = 0;
        for (k = 0; k < 3; k++) {
            far |= o->now.pos[k] - r->now.pos[k] > 4000 || r->now.pos[k] - o->now.pos[k] > 4000;
        }
        if (far) { /* put somewhere else (a fall, the start): as it is */
            continue;
        }
        for (k = 0; k < 3; k++) {
            r->now.pos[k] = o->now.pos[k] + (r->now.pos[k] - o->now.pos[k]) / 2;
        }
        Between_Matrix(&r->coord.coord);
        Between_Matrix(&r->boardCoord.coord);
        if (o->figure.list.count == r->figure.list.count && o->figure.list.items == r->figure.list.items) {
            p = r->figure.list.items;
            for (k = 0; k < r->figure.list.count; k++, p++) {
                if (p->id != -1 && p->coord != 0) {
                    Between_Matrix(&FROM32(Coord2 *, p->coord)->coord);
                }
            }
        }
        c = r->camera;
        oc = c != NULL ? (Camera *)port_between_old(c) : NULL;
        if (oc != NULL && oc->view == c->view && oc->super == c->super && oc->viewStep == c->viewStep) {
            for (k = 0; k < 3; k++) {
                c->from[k] = oc->from[k] + (c->from[k] - oc->from[k]) / 2;
                c->at[k] = oc->at[k] + (c->at[k] - oc->at[k]) / 2;
            }
            c->roll = oc->roll + (c->roll - oc->roll) / 2;
            Between_Matrix(&c->coord.coord);
            c->coord.flag = 0;
        }
    }
}

/* The ordering table drawn into the picture that is not shown, which then is shown */
static void Race_ShowTable(s32 view) {
    u8 *c;

    ResetGraph(1);
    port_wide_frame();
    GsSetOffset(g_ScreenLayout[0], g_ScreenLayout[1]);
    GsSetClip(&g_ScreenLayout[2]);
    if (view == -1) {
        c = SKY_COLOURS[g_BackCourse].back;
        GsSortClear(c[0], c[1], c[2], g_DrawTable[0]);
    } else {
        Screen_DrawBox(g_DrawTable[0], 0, (RECT *)&g_ScreenLayout[2], 0, 0, 0);
    }
    DrawOTag((u_long *)(g_DrawTable[0]->org + 0x7FF));
    GsSwapDispBuff();
}

/* Draw the picture between the moment before and this one and show it. The game's memory is all put back before the
   screen refreshes (where the game's own work of each refresh is done), so that nothing of the game knows of it */
static void Race_DrawBetween(s32 paused, s32 mode, s32 draw) {
    s32 buf = GsGetActiveBuff();
    s32 view;

    if (Between_Table == NULL || Between_Hud == NULL) {
        return;
    }
    Between_Mix();
    memcpy(Between_Table, g_DrawTable[0]->org, TABLE_SIZE);
    memcpy(g_DrawTable[0]->org, Between_Hud, TABLE_SIZE);
    GsSetWorkBase(port_packets(buf ^ 1)); /* what it draws goes where the picture shown before was made */
    port_redraw = 1; /* port/libgs.c: the models' faces into their other packets, those of the picture shown before */
    view = Rider_DrawView(g_DrawTable[0], 0, paused, mode, draw);
    Race_ShowTable(view);
    port_redraw = 0; /* after its drawing: port/gte.c keeps its points apart */
    port_between_done();
    memcpy(g_DrawTable[0]->org, Between_Table, TABLE_SIZE);
    VSync(0);
}
#endif

#ifdef NON_MATCHING
/* Draw one frame of the race and show the one before */
void Race_DrawFrame(s32 paused, s32 mode, s32 draw) {
    s32 view;
    u8 *c;

#ifdef PORT
    u32 *hud = g_NextPrim;

#endif
    Hud_DrawSigns(g_DrawTable[0], g_Riders[0], paused, mode);
#ifdef PORT
    port_hud_wide(hud, g_NextPrim);
    if (Between_Hud != NULL)
        memcpy(Between_Hud, g_DrawTable[0]->org, TABLE_SIZE);
#endif
    view = Rider_DrawView(g_DrawTable[0], 0, paused, mode, draw);
#ifndef OVL_BP
    if (paused == mode) {
        Scenery_ScrollStrip();
    }
#endif
#ifdef SLOW_REPLAY
    if (mode == 3 && g_Riders[0]->last.air == 0) {
        g_RefreshesPerFrame = 2;
    }
#endif
#ifdef PORT
    if (g_RefreshesPerFrame == 2 && paused == mode) {
        if (port_between_keep()) { /* the picture between, then this one, each for one refresh */
            Race_DrawBetween(paused, mode, draw);
            Race_ShowTable(view);
            VSync(0);
            Speech_Update();
            SoundQueue_Play();
            return;
        }
        port_between_skip();
    } else {
        port_between_forget();
    }
    VSync(g_RefreshesPerFrame);
#else
    VSync(g_RefreshesPerFrame);
#endif
    ResetGraph(1);
    GsSwapDispBuff();
#ifdef PORT
    port_wide_frame();
#endif
    GsSetOffset(g_ScreenLayout[0], g_ScreenLayout[1]);
    GsSetClip(&g_ScreenLayout[2]);
    if (view == -1) {
        c = SKY_COLOURS[g_BackCourse].back;
        GsSortClear(c[0], c[1], c[2], g_DrawTable[0]);
    } else {
        Screen_DrawBox(g_DrawTable[0], 0, (RECT *)&g_ScreenLayout[2], 0, 0, 0);
    }
    DrawOTag((u_long *)(g_DrawTable[0]->org + 0x7FF));
    Speech_Update();
    SoundQueue_Play();
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Race_DrawFrame);
#endif
#undef SKY_COLOURS
#undef SLOW_REPLAY
#undef Between_Hud
#undef Between_Table
#undef TABLE_SIZE

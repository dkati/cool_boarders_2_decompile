typedef struct {
    DRAWENV draw;
    DISPENV disp;
    u_long *ot;
    void *pk;
    void *cur;
} S_8008CEDC_DB;
typedef struct { u8 b[8]; } S8008CEDC_8;
typedef struct { u8 b[0xC]; } S8008CEDC_C;
typedef struct { s32 v[8]; } S8008CEDC_T;
extern s16 g_DrawBuffer;
extern u16 g_FrameCount;
extern char *g_CourseNames[];
extern s16 g_SetupGhost;
extern s16 g_SetupNoRecords;
extern u8 sd_comb_80099B84[0xC];  /* title plate */
extern u8 sd_comb_80099B90[8];    /* title font */
extern u8 sd_comb_80099B98[4];    /* title colour */
extern s32 sd_comb_80099B9C[8];   /* item codes [item][short list] */
extern u8 sd_comb_800A5B08[];
extern void Screen_InitBuffers();
extern u32 Pad_Read(s32 port, u8 *info);
extern void Sound_PlayEffect();
extern void SetDrawOffset();
extern void Rider_SetName();
extern void *Draw_Sprite();
extern void *Draw_TexturePage();
extern void *Draw_Text();
extern void *MenuBackground_Draw();
extern void *CourseRecords_DrawTimes();
extern void *CourseRecords_DrawTricks();
extern void *CourseRecords_DrawTotals();
extern void *AfterRun_Draw();
extern void *BoardPanel_Draw(u_long *ot, void *p, s32 a2, s32 kind, s32 t);

#ifdef NON_MATCHING
/* The after-run menu, with its own draw loop. It first slides in for 28
   frames over the board-stats panel (kind >= 0) or the course's results
   table (kind < 0), then lets the player move with up/down and pick with
   X. Picking the "retry" entry (code 1) resets the run and switches to the
   short list; any other entry ends the menu and returns its code. */
s32 AfterRun_Menu(s32 kind, s32 a1, s32 t, s32 course, s32 *a4) {
    S_8008CEDC_DB db[2];
    u_long ot0[3];
    u_long ot1[3];
    u8 font[8];
    u8 plate[0xC];
    u8 rgb[4];
    s32 codes[8];
    u_short xy[2];
    S_8008CEDC_DB *d;
    u32 *o;
    s32 dx = 0, dy = 0;
    s32 state = 0, next, reset;
    s32 slide = 0x1C;
    s32 item = 0;
    s32 buf = g_DrawBuffer;
    u32 pad = -1, old, hit;
    s32 full;
    s32 k;

    *(S8008CEDC_8 *)font = *(S8008CEDC_8 *)sd_comb_80099B90;
    *(S8008CEDC_C *)plate = *(S8008CEDC_C *)sd_comb_80099B84;
    *(u32 *)rgb = *(u32 *)sd_comb_80099B98;
    *(S8008CEDC_T *)codes = *(S8008CEDC_T *)sd_comb_80099B9C;
    Screen_InitBuffers(db, 0x2000);
    db[0].ot = ot0;
    db[1].ot = ot1;
    Sound_PlayEffect(0xF, 0xC8);
    full = g_SetupNoRecords == 0;
    do {
        next = state;
        reset = -1;
        old = pad;
        pad = Pad_Read(0, NULL);
        hit = pad ^ (old & pad);
        if (state == 0) {
            if (slide < 3) {
                k = slide - 2;
                dx = k * k - 4;
                dy = -dx;
            } else if (slide - 3 < 7) {
                k = slide - 7;
                dx = k * k - 0x10;
                dy = -dx;
            } else {
                k = slide - 10;
                dx = -(k << 8) / 19;
                dy = k * 0xF0 / 19;
            }
            if (slide == 0) {
                next = 1;
                reset = -1;
            }
        } else if (state == 1) {
            dx = 0;
            dy = 0;
            if (hit & 0x40) {
                Sound_PlayEffect(0x12, 0x80);
                if (codes[item * 2 + full] == state) {
                    item = 0;
                    Rider_SetName(sd_comb_800A5B08);
                    full = 0;
                    g_SetupGhost = 1;
                } else {
                    next = -1;
                }
            } else if ((hit & 0x1000) && item > 0) {
                Sound_PlayEffect(0x11, 0x80);
                item--;
            } else if ((hit & 0x4000) && item < full + 2) {
                Sound_PlayEffect(0x11, 0x80);
                item++;
            }
        }
        d = &db[buf];
        d->cur = d->pk;
        ClearOTag(d->ot, 3);
        if (state == 0) {
            if (kind >= 0) {
                o = d->cur;
                d->cur = (u8 *)o + 0xC;
                xy[0] = 0;
                xy[1] = buf == 0 ? 0x100 : 0;
                SetDrawOffset((void *)o, xy);
                addPrim(d->ot, o);
                o = BoardPanel_Draw(d->ot, d->cur, a1, kind, t);
                d->cur = (u8 *)o + 0xC;
                xy[0] = 0xA0;
                xy[1] = buf != 0 ? 0x78 : 0x178;
                SetDrawOffset((void *)o, xy);
                addPrim(d->ot, o);
            } else {
                d->cur = Draw_Sprite(d->ot, d->cur, 0x10, 0x10, plate, 0x80);
                d->cur = Draw_TexturePage(d->ot, d->cur, *(u16 *)(plate + 8));
                d->cur = Draw_Text(d->ot, d->cur, font, 0x733E, 0x80, 0x18, g_CourseNames[course], rgb, 0);
                d->cur = CourseRecords_DrawTimes(d->ot, d->cur, course, 0, 0, 0, a4, 0);
                d->cur = CourseRecords_DrawTricks(d->ot, d->cur, course, 0, 0x30, 0, a4, 0);
                d->cur = CourseRecords_DrawTotals(d->ot, d->cur, course, 0, 0x60, 0, a4, 0);
            }
        }
        d->cur = MenuBackground_Draw(d->ot + 1, d->cur, dx, dy, 0, 0);
        d->cur = AfterRun_Draw(d->ot + 2, d->cur, dx, dy, state != 0 ? codes[item * 2 + full] : -1, a4, full);
        DrawSync(0);
        VSync(0);
        PutDispEnv(&d->disp);
        PutDrawEnv(&d->draw);
        DrawOTag(d->ot);
        buf = (buf + 1) % 2;
        if (slide >= 0) {
            slide--;
        }
        state = next;
        if (reset >= 0) {
            slide = reset;
        }
        t++;
        g_FrameCount++;
    } while (state >= 0);
    DrawSync(0);
    Heap_Free(db[0].pk);
    Heap_Free(db[1].pk);
    g_DrawBuffer = buf;
    return codes[item * 2 + full];
}
#else
INCLUDE_ASM(OVL_ASM_DIR, AfterRun_Menu);
#endif

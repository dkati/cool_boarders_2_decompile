/* for: bp comb free main_sel vs */
typedef struct { u8 b[10]; } S800896C0_R;
extern S800896C0_R g_CourseRecordsFrame;
extern S800896C0_F g_SmallFont; /* font cells */
extern S800896C0_C g_SmallFontColour; /* text colour */
extern u16 g_FrameCount;
extern char *g_CourseNames[10];            /* the titles */
extern void *Draw_Sprite();
extern void *Draw_TexturePage();
extern void *Draw_Text();
extern void Sound_PlayEffect();
extern void *CourseRecords_DrawTables();
extern void *CourseRecords_DrawTimes();
extern void *CourseRecords_DrawTricks();
extern void *CourseRecords_DrawTotals();
extern void *Records_DrawArrows(u32 *ot, void *p, s32 x, s32 y, s32 w);

#ifdef OVL_MAIN_SEL
#define MENU_SOUND 4
#define MENU_MOVE 1
#define MENU_CLUT 0x73FA
#else
#define MENU_SOUND 0x12
#define MENU_MOVE 0x11
#define MENU_CLUT 0x733E
#endif

#ifdef NON_MATCHING
/* The 3-item menu screen (drawn for CourseRecords_Run). st: 0 title,
   1 previous title, 2 state (0 choose, 1 closing, 2 opening, 3 shown;
   -1 = cancelled), 3 cursor, 4 animation timer, 5 cursor delay, 6 style.
   Returns the next free primitive. */
void *CourseRecords_Draw(u_long *ot, void *p, s32 hit, s32 *st, s32 x, s32 y) {
    S800896C0_R frame = g_CourseRecordsFrame;
    S800896C0_F font = g_SmallFont;
    S800896C0_C rgb = g_SmallFontColour;
    s32 delay = -1;
    s32 state = st[2];
    s32 timer = -1;

    switch (state) {
    case 0:
        if (hit == -1) {
            break;
        }
        if (hit & 0x830) {
            state = -1;
        } else if (hit & 0x40) {
            Sound_PlayEffect(MENU_SOUND, 0x80);
            state = 2;
            timer = 0x14;
        } else if (hit & 0x1000) {
            if (st[3] > 0) {
                Sound_PlayEffect(MENU_MOVE, 0x80);
                st[5] = 0;
                st[3]--;
            }
        } else if (hit & 0x4000) {
            if (st[3] < 2) {
                Sound_PlayEffect(MENU_MOVE, 0x80);
                st[5] = 0;
                st[3]++;
            }
        }
        break;
    case 1:
        if (st[4] == 0) {
            state = 0;
        }
        break;
    case 2:
        if (st[4] == 0) {
            state = 3;
        }
        break;
    case 3:
        if (hit & 0x70) {
            Sound_PlayEffect(MENU_SOUND, 0x80);
            state = 1;
            timer = 0x14;
            delay = 0;
        }
        break;
    }
    p = Draw_Sprite(ot, p, x + 0x10, y + 0x10, frame.b, 0x80);
    p = Draw_TexturePage(ot, p, *(u16 *)(frame.b + 8));
    rgb.b[2] = 0x80;
    rgb.b[1] = 0x80;
    rgb.b[0] = 0x80;
    p = Draw_Text(ot, p, font.b, MENU_CLUT, x + 0x80, y + 0x18, g_CourseNames[st[0]], rgb.b, 0x81);
    switch (st[2]) {
    case 0:
        p = CourseRecords_DrawTimes(ot, p, st[0], x, y, 0, FROM32(s32 *, st[6]), 0);
        p = CourseRecords_DrawTricks(ot, p, st[0], x, y + 0x30, 0, FROM32(s32 *, st[6]), 0);
        p = CourseRecords_DrawTotals(ot, p, st[0], x, y + 0x60, 0, FROM32(s32 *, st[6]), 0);
        if (hit != -1 && st[5] == 0) {
            p = Records_DrawArrows((u32 *)ot, p, x + 0x38, y + 0x3C + st[3] * 0x30,
                                0x64 - ((g_FrameCount & 0xF) >> 1));
        }
        break;
    case 1:
        p = CourseRecords_DrawTables(ot, p, st[3], st[0], st[4], FROM32(s32 *, st[6]), x, y);
        break;
    case 2:
        p = CourseRecords_DrawTables(ot, p, st[3], st[0], 0x14 - st[4], FROM32(s32 *, st[6]), x, y);
        break;
    case 3:
        switch (st[3]) {
        case 0:
            p = CourseRecords_DrawTimes(ot, p, st[0], x, y, 0x100, FROM32(s32 *, st[6]), 0);
            break;
        case 1:
            p = CourseRecords_DrawTricks(ot, p, st[0], x, y, 0x100, FROM32(s32 *, st[6]), 0);
            break;
        case 2:
            p = CourseRecords_DrawTotals(ot, p, st[0], x, y, 0x100, FROM32(s32 *, st[6]), 0);
            break;
        }
        break;
    }
    /* (the original also has a never-taken "change title" step here) */
    if (timer >= 0) {
        st[4] = timer;
    }
    if (delay >= 0) {
        st[5] = delay;
    }
    if (st[4] > 0) {
        st[4]--;
    }
    if (st[5] > 0) {
        st[5]--;
    }
    st[2] = state;
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, CourseRecords_Draw);
#endif
#undef MENU_SOUND
#undef MENU_MOVE
#undef MENU_CLUT

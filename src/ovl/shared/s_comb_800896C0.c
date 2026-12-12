/* for: bp comb free main_sel vs */
typedef struct { u8 b[10]; } S800896C0_R;
typedef struct { u8 b[8]; } S800896C0_F;
typedef struct { u8 b[4]; } S800896C0_C;
extern S800896C0_R sd_comb_80099A20; /* the frame sprite */
extern S800896C0_F sd_comb_80099A2C; /* font cells */
extern S800896C0_C sd_comb_80099A34; /* text colour */
extern u16 D_80047DC0;
extern char *D_80047DC4[];            /* the titles */
extern void *func_80012950();
extern void *func_80012B6C();
extern void *func_80012C30();
extern void func_80015B70();
extern void *s_comb_80089C40();
extern void *s_comb_80089EB0();
extern void *s_comb_8008A50C();
extern void *s_comb_8008AB98();
extern void *s_comb_8008B9DC(u32 *ot, void *p, s32 x, s32 y, s32 w);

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
/* The 3-item menu screen (drawn for s_comb_80089504). st: 0 title,
   1 previous title, 2 state (0 choose, 1 closing, 2 opening, 3 shown;
   -1 = cancelled), 3 cursor, 4 animation timer, 5 cursor delay, 6 style.
   Returns the next free primitive. */
void *s_comb_800896C0(u_long *ot, void *p, s32 hit, s32 *st, s32 x, s32 y) {
    S800896C0_R frame = sd_comb_80099A20;
    S800896C0_F font = sd_comb_80099A2C;
    S800896C0_C rgb = sd_comb_80099A34;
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
            func_80015B70(MENU_SOUND, 0x80);
            state = 2;
            timer = 0x14;
        } else if (hit & 0x1000) {
            if (st[3] > 0) {
                func_80015B70(MENU_MOVE, 0x80);
                st[5] = 0;
                st[3]--;
            }
        } else if (hit & 0x4000) {
            if (st[3] < 2) {
                func_80015B70(MENU_MOVE, 0x80);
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
            func_80015B70(MENU_SOUND, 0x80);
            state = 1;
            timer = 0x14;
            delay = 0;
        }
        break;
    }
    p = func_80012950(ot, p, x + 0x10, y + 0x10, frame.b, 0x80);
    p = func_80012B6C(ot, p, *(u16 *)(frame.b + 8));
    rgb.b[2] = 0x80;
    rgb.b[1] = 0x80;
    rgb.b[0] = 0x80;
    p = func_80012C30(ot, p, font.b, MENU_CLUT, x + 0x80, y + 0x18, D_80047DC4[st[0]], rgb.b, 0x81);
    switch (st[2]) {
    case 0:
        p = s_comb_80089EB0(ot, p, st[0], x, y, 0, st[6], 0);
        p = s_comb_8008A50C(ot, p, st[0], x, y + 0x30, 0, st[6], 0);
        p = s_comb_8008AB98(ot, p, st[0], x, y + 0x60, 0, st[6], 0);
        if (hit != -1 && st[5] == 0) {
            p = s_comb_8008B9DC((u32 *)ot, p, x + 0x38, y + 0x3C + st[3] * 0x30,
                                0x64 - ((D_80047DC0 & 0xF) >> 1));
        }
        break;
    case 1:
        p = s_comb_80089C40(ot, p, st[3], st[0], st[4], st[6], x, y);
        break;
    case 2:
        p = s_comb_80089C40(ot, p, st[3], st[0], 0x14 - st[4], st[6], x, y);
        break;
    case 3:
        switch (st[3]) {
        case 0:
            p = s_comb_80089EB0(ot, p, st[0], x, y, 0x100, st[6], 0);
            break;
        case 1:
            p = s_comb_8008A50C(ot, p, st[0], x, y, 0x100, st[6], 0);
            break;
        case 2:
            p = s_comb_8008AB98(ot, p, st[0], x, y, 0x100, st[6], 0);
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
INCLUDE_ASM(OVL_ASM_DIR, s_comb_800896C0);
#endif
#undef MENU_SOUND
#undef MENU_MOVE
#undef MENU_CLUT

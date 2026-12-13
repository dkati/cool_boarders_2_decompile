#include "ovl/shared.h"
#define OVL_ASM_DIR "asm/ovl/bdedit/nonmatchings/bdedit"

/* The board editor: draw a picture for the own board, 256x32 points of 64 colours, kept
   as two halves of 128x32 bytes. The finished picture and its palette stay at the end of
   the memory (0x801F2000, 0x801F1E00), where the races and menus look for them */

typedef struct { s32 x, y; } BdCursor;   /* 16.16 */
typedef u8 BdColour[4];                  /* r, g, b, used */
typedef struct {
    s32 row;                             /* of the menu "new board" */
    s32 style;                           /* free style, all-around, alpine */
    s32 type;
    s32 design;                          /* picture to start from, 0 to 31 */
    s32 unk10, unk14;
    s32 done;
} BdBoard;
typedef struct { u8 u, v; s16 w, h; u16 clut, tpage; } BdCell;
typedef struct {
    DRAWENV draw;
    DISPENV disp;
    u_long *ot;                          /* 0x70 */
    void *prims;                         /* 0x74 */
    void *p;                             /* 0x78 */
} BdBuffer;                              /* 0x7C */

/* areas of the screen */
enum { BD_CANVAS = 1, BD_PALETTE, BD_SLIDERS, BD_PREVIEW, BD_MENU };

#define BD_CLUT ((u16 *)0x801F1E00)
#define BD_PIXELS ((u8 *)0x801F2000)

extern s16 g_DrawBuffer;         /* display buffer */
extern s32 g_SaveVersion;
extern s32 D_8004536C;
extern u16 g_FrameCount;         /* frame counter */
extern char D_80062B88[], D_80062B94[], D_80062BA0[], D_80062BAC[], D_80062BBC[];
extern char D_80062BC8[], D_80062BD0[], D_80062BD8[], D_80062BDC[];
extern s16 D_800631E8;         /* show the mouse's arrow */
extern s16 D_800631EC;         /* frames until a held direction counts again */
extern s32 D_800631F0, D_800631F4; /* last place of the cursor in the picture */
extern s32 D_800631F8;         /* colour */
extern s32 D_800631FC;         /* first column on the screen */
extern s32 D_80063200, D_80063204; /* first corner of a line or box, or -1 */
extern u32 Pad_Read(s32 port, u8 *info);
extern void Sound_LoadFromMemory();   /* sound: load */
extern void Sound_PlayEffect();   /* sound: play */
extern void *Heap_Alloc();
extern s32 Heap_Free(void *ptr);
extern void Screen_InitBuffers();
extern void *Draw_Sprite();
extern void *Draw_TexturePage();
extern void *Number_DrawRight();
extern s32 Card_Format(void);
extern s32 BoardSave_Write(u32 slot, s16 kind, u16 *clut, u8 *pixels);
extern s32 BoardSave_List(s16 *out);
extern s32 BoardSave_Load(s32 slot, u16 *clut, u8 *pixels);
extern s32 Image_LoadFile();
extern s32 GetGraphType();

void func_8005AC10(void);
s32 func_8005B76C(s32 *state, char **text, s32 *timer, s32 up, u8 **img, u16 *clut, BdBoard *b);
s32 func_8005BBAC(s32 *state, char **text, s32 *timer, s32 up, u8 **img, u16 *clut, BdBoard *b);
void *func_8005BE94(u_long *ot, void *p, s32 mode, u8 **img, BdColour *pal, BdCursor *cur, s32 area, u8 *mask,
                    s32 style, s32 flags);
void func_8005C020(u8 **img);
void func_8005C0A8(u8 **img, u8 *mask);
void func_8005C204(u8 **img, u8 *mask);
void func_8005C328(u8 **img, s32 half);
void *func_8005C374(u_long *ot, void *p, s32 mode, BdCursor *cur, u8 **img, BdColour *pal, s32 area, u8 *mask,
                    s32 style, s32 flags);
void *func_8005C7CC(u_long *ot, void *p, s32 on, s32 style, s32 flags);
void func_8005CB9C(BdCursor *cur, s32 held);
void func_8005CD14(s32 mode, BdCursor *cur, s32 held, s32 down, s32 up, u8 **img, u8 *mask);
void func_8005CF38(BdCursor *cur, s32 held);
void func_8005CF8C(BdColour *pal, u16 *clut);
void func_8005D0F0(BdColour *pal, u16 *clut);
void func_8005D194(u16 *clut);
void *func_8005D200(u_long *ot, void *p, s32 x, s32 y, BdColour *pal, s32 on);
void func_8005D764(BdCursor *cur, s32 held, s32 down, s32 up, BdColour *pal);
void func_8005D860(BdCursor *cur);
void func_8005D8C4(u_long *pal);
void func_8005D908(BdCursor *cur, s32 held, BdColour *pal, u16 *clut);
void func_8005DB4C(BdCursor *cur, BdColour *pal);
void func_8005DB84(BdCursor *cur, s32 held, s32 down, s32 up, BdColour *pal, u16 *clut);
void *func_8005DE88(u_long *ot, void *p, s32 mode);
s32 func_8005E010(s32 mode, BdCursor *cur, s32 *flags, char **text, s32 *timer, s32 held, s32 down, s32 up);
void func_8005E224(s32 mode, BdCursor *cur);
void func_8005E244(BdCursor *cur);
s32 func_8005E284(BdCursor *cur, s32 area, BdColour *pal, u16 *clut);
void *func_8005E6A4(u_long *ot, void *p, s32 x, s32 y);
void *func_8005E784(u_long *ot, void *p, BdCursor *cur);
void *func_8005E840(u_long *ot, void *p, BdCursor *cur);
s32 func_8005E90C(BdCursor *cur);
void func_8005E9EC(u8 **img);
void func_8005EA68(u8 **img, BdCursor *cur);
void func_8005EAF0(u8 **img, BdCursor *cur);
void func_8005EB70(u8 **img, BdCursor *cur);
void func_8005EBF8(u8 **img, BdCursor *cur);
void func_8005EC7C(u8 **img, u16 *clut);
void func_8005ECC8(u8 **img, u8 **copy, u16 *clut, u16 *clut_copy);
void func_8005ED3C(u8 **img, u8 **copy, u16 *clut, u16 *clut_copy);
void *func_8005EDD8(u_long *ot, void *p, s32 x, s32 y, s32 w, s32 h, const u8 *c);
void *func_8005EEF8(u_long *ot, void *p, s32 x, s32 y, s32 w, s32 h, const u8 *c, s32 blend);
void *func_8005F058(u_long *ot, void *p, s32 x, s32 y, s32 w, s32 h, const u8 *c, s32 blend);
void *func_8005F238(u_long *ot, void *p, s32 x, s32 y, s32 w, s32 h, const u8 *edge, const u8 *c, s32 blend);
void *func_8005F4AC(u_long *ot, void *p, s32 x, s32 y, s32 w, s32 h, const u8 *edge, const u8 *c, s32 blend);
void func_8005F634(u16 *clut, BdColour *pal, s32 n);
void func_8005F6A4(BdColour *pal, u16 *clut, s32 n);
void *func_8005F77C(u_long *ot, void *p, s32 x, s32 y, s32 value, s32 digits, u8 *c);
void *func_8005F7E8(u_long *ot, void *p);
void func_8005FB54(u8 *mask);
void *func_8005FCFC(u_long *ot, void *p, s32 x, s32 y, char *text, const u8 *c);
s32 func_8005FE98(u8 *mask, s32 x, s32 y);
void func_8005FF08(void);
s32 func_8005FF24(s32 x, s32 y, s32 held, s32 down, u8 **img, s32 *colour, u8 *mask);
s32 func_80060108(s32 x, s32 y, s32 held, s32 down, u8 **img, s32 *colour, u8 *mask);
void func_80060318(u8 **img, s32 x0, s32 y0, s32 x1, s32 y1, s32 colour, u8 *mask);
void func_800603DC(u8 **img, s32 x, s32 y, s32 dx, s32 dy, s32 colour, u8 *mask);
void func_800604F4(u8 **img, s32 x, s32 y, s32 dx, s32 dy, s32 colour, u8 *mask);
void func_80060604(u8 **img, s32 x, s32 y, s32 dx, s32 dy, s32 colour, u8 *mask);
void func_80060714(u8 **img, s32 x, s32 y, s32 dx, s32 dy, s32 colour, u8 *mask);
void *func_80060824(u_long *ot, void *p, s32 first, s32 x, s32 y, s32 shade);
void *func_800609EC(u_long *ot, void *p, s32 first, s32 x, s32 y, s32 dx, s32 dy, s32 shade);
void *func_80060B18(u_long *ot, void *p, s32 first, s32 x, s32 y, s32 dx, s32 dy, s32 shade);
void *func_80060C34(u_long *ot, void *p, s32 first, s32 x, s32 y, s32 dx, s32 dy, s32 shade);
void *func_80060D50(u_long *ot, void *p, s32 first, s32 x, s32 y, s32 dx, s32 dy, s32 shade);
s32 func_80060E6C(s32 x, s32 y, s32 held, s32 down, u8 **img, s32 *colour, u8 *mask);
void func_8006107C(u8 **img, s32 x0, s32 y0, s32 x1, s32 y1, s32 colour, u8 *mask);
void func_80061180(u8 **img, s32 x0, s32 x1, s32 y, s32 colour, u8 *mask);
void func_8006126C(u8 **img, s32 x, s32 y0, s32 y1, s32 colour, u8 *mask);
void *func_8006135C(u_long *ot, void *p, s32 first, s32 x, s32 y, s32 shade);
void *func_800615CC(u_long *ot, void *p, s32 first, s32 x0, s32 x1, s32 y, s32 shade);
void *func_8006169C(u_long *ot, void *p, s32 first, s32 x, s32 y0, s32 y1, s32 shade);
s32 func_8006177C(s32 x, s32 y, s32 held, s32 down, u8 **img, s32 *colour, u8 *mask);
void func_8006198C(u8 **img, s32 x0, s32 y0, s32 x1, s32 y1, s32 colour, u8 *mask);
s32 func_80061AC0(s32 x, s32 y, s32 held, s32 down, u8 **img, s32 *colour, u8 *mask);
void func_80061C98(u8 **img, s32 x, s32 y, s32 colour, u8 *mask);
s32 func_80061DC4(u8 *half, s32 x, s32 y, s32 colour, u8 *mask, u8 *seen, u8 *todo, s32 n, s32 old);
s32 func_80061FA0(u8 *half, u8 *seen, u8 *mask, s32 old, s32 colour, s32 x, s32 y);
void *func_8006207C(u_long *ot, void *p, s32 held, s32 down, s32 up, BdBoard *b, u8 **img, BdColour *pal, u16 *clut);
void *func_8006230C(u_long *ot, void *p, BdBoard *b);
void func_800628F4(BdBoard *b, u8 **img, BdColour *pal, u16 *clut);

#ifdef NON_MATCHING
/* Place of the cursor on the screen, and in the picture from the first column shown */
static s32 _px(const BdCursor *cur) { return cur->x >> 16; }
static s32 _py(const BdCursor *cur) { return cur->y >> 16; }
static s32 _column(const BdCursor *cur) { return (_px(cur) - 0x6A) / 4; }
static s32 _line(const BdCursor *cur) { return (_py(cur) - 0x3F) / 4; }

static void _place(BdCursor *cur, s32 x, s32 y) {
    cur->x = x << 16;
    cur->y = y << 16;
}

static void _back(BdCursor *cur) { /* to the picture */
    D_800631E8 = 0;
    cur->x = D_800631F0;
    cur->y = D_800631F4;
}

static s32 _blink(void) {
    s32 a = (g_FrameCount & 0x1F) - 0x10;

    return (a < 0 ? -a : a) * 8 + 0x60;
}

static s32 _clamp(s32 v, s32 max) {
    return v < 0 ? 0 : v > max ? max : v;
}

/* May a held direction move the cursor in this frame? */
static s32 _repeat(void) {
    if (D_800631EC >= 2) {
        return 0;
    }
    D_800631E8 = 0;
    D_800631EC = D_800631EC == 0 ? 11 : 4;
    return 1;
}

/* A picture with its page */
static void *_cell(u_long *ot, void *p, s32 x, s32 y, const BdCell *c, s32 shade) {
    p = Draw_Sprite(ot, p, x, y, c, shade);
    return Draw_TexturePage(ot, p, c->tpage);
}
#endif

#ifdef NON_MATCHING
/* Returns the next part of the game */
s32 ovl_bdedit_entry(GameState *state) {
    Sound_LoadFromMemory(FROM32(void *, state->unk8), 0x41, 0, -1);
    func_8005AC10();
    /* a secret: leave the editor with these buttons held */
    if (g_SaveVersion != 0 && (Pad_Read(0, NULL) & 0x401F) == 0x401F) {
        D_8004536C = rand() % 2 + 10;
    }
    State_GoMainMenu(state, 1);
    return 3;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, ovl_bdedit_entry);
#endif

#ifdef NON_MATCHING
/* The editor. mode: 0 to 4 the tools (pen, line, box, filled box, paint), 5 load,
   6 save, 7 new board, 8 leave; with 0x80 its question is asked first */
void func_8005AC10(void) {
    char *const names[9] = {D_80062B88, D_80062B94, D_80062BA0, D_80062BAC, D_80062BBC,
                            D_80062BC8, D_80062BD0, D_80062BD8, D_80062BDC};
    BdBuffer buffer[2];
    BdBuffer *b;
    u_long ot[2][3];
    BdCursor cur;
    BdBoard board;
    u8 *img[2], *copy[2];
    u16 *clut, *clut_copy;
    BdColour *pal;
    u8 *masks, *mask;          /* where each style of board has no picture */
    char *text = NULL;
    s32 timer = 0, state = 0, wait = 0;
    s32 flags = 0;             /* 1 no grid, 2 no mask */
    s32 have_copy = 0;
    s32 before = 0;            /* tool to go back to */
    s32 mode = 0;
    s32 buf, area, i;
    s32 held = 0, old, down, up;

    masks = Heap_Alloc(0xC00);
    func_8005FB54(masks);
    Screen_InitBuffers(buffer, 0x20000);
    for (i = 0; i < 2; i++) {
        buffer[i].ot = ot[i];
        buffer[i].draw.dtd = 0;
        img[i] = Heap_Alloc(0x2000);
        copy[i] = Heap_Alloc(0x2000);
    }
    clut = Heap_Alloc(0x200);
    clut_copy = Heap_Alloc(0x200);
    pal = Heap_Alloc(0x400);
    func_8005EC7C(copy, clut_copy);
    board.style = 0;
    board.type = 0;
    if (g_Setup->ownBoardStyle < 0) { /* no board yet */
        mode = 7;
        mask = masks;
        func_8005C020(img);
        func_8005CF8C(pal, clut);
    } else {
        board.style = g_Setup->ownBoardStyle;
        board.type = g_Setup->ownBoardType;
        mask = masks + board.style * 0x400;
        func_8005C0A8(img, mask);
        func_8005D0F0(pal, clut);
    }
    board.row = 0;
    board.design = 0;
    board.unk10 = 0;
    board.unk14 = 0;
    board.done = 0;
    func_8005E244(&cur);
    area = func_8005E90C(&cur);
    func_8005FF08();
    buf = g_DrawBuffer;
    while (mode >= 0) {
        b = &buffer[buf];
        b->p = b->prims;
        ClearOTag(b->ot, 3);
        old = held;
        if ((mode & 0x7F) < 5) {
            held = func_8005E284(&cur, area, pal, clut);
        } else {
            held = Pad_Read(0, NULL);
        }
        down = held & ~old;
        up = old & ~held;
        area = func_8005E90C(&cur);
        if ((mode & 0x7F) < 5 && area == BD_CANVAS && (held & 4)) {
            if (down & 1) {
                flags ^= 1;
            }
            if (down & 8) {
                func_8005E9EC(img);
            }
            if (down & 2) {
                flags ^= 2;
            }
            if (down & 0x8000) {
                func_8005EA68(img, &cur);
            }
            if (down & 0x2000) {
                func_8005EAF0(img, &cur);
            }
            if (down & 0x1000) {
                func_8005EB70(img, &cur);
            }
            if (down & 0x4000) {
                func_8005EBF8(img, &cur);
            }
            if (down & 0x100) {
                have_copy = 1;
                func_8005ECC8(img, copy, clut, clut_copy);
            }
            if ((down & 0x800) && have_copy) {
                func_8005ED3C(img, copy, clut, clut_copy);
                func_8005F6A4(pal, clut, 0x100);
            }
            func_8005C328(img, 0);
            func_8005C328(img, 1);
            func_8005D8C4((u_long *)clut);
            up = 0;
            down = 0;
            held = 0;
        }
        if (mode != 7 && (mode & 0x7F) >= 5) {
            b->p = func_8005FCFC(b->ot, b->p, 0x16, 0xCB, text, NULL);
            b->p = func_8005F7E8(b->ot, b->p);
            b->p = func_8005BE94(b->ot, b->p, mode & 0x7F, img, pal, &cur, area, mask, board.style, flags);
        }
        switch (mode & 0x7F) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            b->p = func_8005E6A4(b->ot, b->p, _px(&cur), _py(&cur));
            if (area == BD_CANVAS) {
                b->p = func_8005E784(b->ot, b->p, &cur);
            } else if (area == BD_MENU) {
                b->p = func_8005E840(b->ot, b->p, &cur);
            }
            switch (area) {
            case BD_CANVAS:
                func_8005CD14(mode, &cur, held, down, up, img, mask);
                break;
            case BD_PALETTE:
                func_8005D764(&cur, held, down, up, pal);
                break;
            case BD_SLIDERS:
                func_8005DB84(&cur, held, down, up, pal, clut);
                break;
            case BD_PREVIEW:
                func_8005CF38(&cur, held);
                break;
            case BD_MENU:
                i = func_8005E010(mode, &cur, &flags, &text, &timer, held, down, up);
                if ((i & 0x7F) == 5) {
                    state = 0;
                    wait = 0;
                }
                if ((i & 0x7F) == 6) {
                    state = 8;
                    wait = 2;
                }
                if (i & 0x80) {
                    before = mode;
                }
                mode = i;
                if (func_8005E90C(&cur) == area) {
                    b->p = func_8005FCFC(b->ot + 1, b->p, 0x16, 0xCB, names[(_py(&cur) - 0x3F) / 15], NULL);
                }
                break;
            }
            area = func_8005E90C(&cur);
            b->p = func_8005F7E8(b->ot, b->p);
            b->p = func_8005BE94(b->ot, b->p, mode & 0x7F, img, pal, &cur, area, mask, board.style, flags);
            break;
        case 5:
            if (wait > 0) {
                wait--;
                break;
            }
            wait = func_8005BBAC(&state, &text, &timer, up, img, clut, &board);
            if (wait < 0) { /* loaded */
                wait = 0;
                have_copy = 0;
                mask = masks + board.style * 0x400;
                func_8005C328(img, 0);
                func_8005C328(img, 1);
                func_8005F6A4(pal, clut, 0x100);
                func_8005D8C4((u_long *)clut);
            }
            if (state < 0) {
                mode = before;
                func_8005FF08();
            }
            break;
        case 6:
            if (wait > 0) {
                wait--;
                break;
            }
            wait = func_8005B76C(&state, &text, &timer, up, img, clut, &board);
            if (state < 0) {
                mode = before;
                func_8005FF08();
            }
            break;
        case 7:
            if (mode & 0x80) {
                if (down & 0x40) {
                    Sound_PlayEffect(1, 0x80);
                    mode = 7;
                    board.row = 0;
                } else if (down & 0x20) {
                    Sound_PlayEffect(3, 0x80);
                    mode = before;
                    text = NULL;
                    func_8005FF08();
                }
                break;
            }
            b->p = func_8006207C(b->ot, b->p, held, down, up, &board, img, pal, clut);
            if (board.done == 1) {
                mode = 0;
                have_copy = 0;
                mask = masks + board.style * 0x400;
                func_8005E244(&cur);
                area = func_8005E90C(&cur);
                func_8005FF08();
            }
            break;
        case 8:
            if (down & 0x40) {
                Sound_PlayEffect(1, 0x80);
                mode = -1;
            } else if (down & 0x20) {
                Sound_PlayEffect(3, 0x80);
                mode = before;
            }
            break;
        }
        DrawSync(0);
        VSync(0);
        PutDispEnv(&b->disp);
        PutDrawEnv(&b->draw);
        DrawOTag(b->ot);
        buf = (buf + 1) % 2;
        g_FrameCount++;
    }
    DrawSync(0);
    func_8005C204(img, mask);
    func_8005D194(clut);
    g_Setup->ownBoardStyle = board.style;
    g_Setup->ownBoardType = board.type;
    Heap_Free(pal);
    Heap_Free(clut_copy);
    Heap_Free(clut);
    for (i = 0; i < 2; i++) {
        Heap_Free(buffer[i].prims);
        Heap_Free(copy[i]);
        Heap_Free(img[i]);
    }
    Heap_Free(masks);
    g_DrawBuffer = buf;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005AC10);
#endif

extern char D_80062C44[];      /* "No Memory Card." */
extern char D_80062C54[];      /* "Memory Card Is Not Formatted." */
extern char D_80062C74[];      /* "Memory Card Error." */
extern char D_80062C88[];      /* "Overwrite Board Data ? (yes/no)" */
extern char D_80062CAC[];      /* "Save Board Data? (yes/no)" */
extern char D_80062CC8[];      /* "Now Saving..." */
extern char D_80062CD8[];      /* "Save Successful." */
extern char D_80062CEC[];      /* "Not Enough Memory Blocks To Save." */
extern char D_80062D10[];      /* "Data Error!!" */
extern char D_80062D20[];      /* "Error!!" */
extern char D_80062D28[];      /* "Format Memory Card?(yes/no)" */
extern char D_80062D48[];      /* "Now Formatting..." */
extern char D_80062D5C[];      /* "Did Not Format." */
extern char D_80062D6C[];      /* "Format Error!" */

#ifdef NON_MATCHING
/* Show a text for some frames, then go to the next state */
static void _show(s32 *state, char **text, s32 *timer, char *s, s32 frames, s32 next) {
    *text = s;
    *timer = frames;
    *state = next;
}

/* Is its time over? A button ends it */
static s32 _shown(s32 *timer, s32 up) {
    if (*timer > 0) {
        --*timer;
    }
    if (up & 0x70) {
        Sound_PlayEffect(3, 0x80);
        *timer = 0;
    }
    return *timer == 0;
}
#endif

#ifdef NON_MATCHING
/* A step of saving. state: 8 look at the card, 0 question, 1 save, 4 show the result,
   5 show "not formatted", 6 question, 7 format; -1 done. Returns frames to wait, so that
   the text can be seen before the card is used */
s32 func_8005B76C(s32 *state, char **text, s32 *timer, s32 up, u8 **img, u16 *clut, BdBoard *b) {
    u8 *pixels;
    s16 info[8];
    s32 i, r;

    switch (*state) {
    case 8:
        r = BoardSave_List(info);
        if (r == -2) {
            _show(state, text, timer, D_80062C54, 240, 5);
        } else if (r == -6) {
            _show(state, text, timer, D_80062C74, 240, 4);
        } else if (r == -1) {
            _show(state, text, timer, D_80062C44, 240, 4);
        } else {
            *text = (r & 1) ? D_80062C88 : D_80062CAC;
            *state = 0;
        }
        break;
    case 0:
        if (up & 0x40) {
            *text = D_80062CC8;
            Sound_PlayEffect(1, 0x80);
            *state = 1;
            return 2;
        }
        if (up & 0x20) {
            *text = NULL;
            Sound_PlayEffect(3, 0x80);
            *state = -1;
        }
        break;
    case 1:
        pixels = Heap_Alloc(0x2000);
        for (i = 0; i < 0x1000; i++) {
            pixels[i] = img[0][i];
            pixels[0x1000 + i] = img[1][i];
        }
        clut[0xFF] = 0;
        r = BoardSave_Write(0, b->style * 4 + b->type, clut, pixels);
        Heap_Free(pixels);
        switch (r) {
        case 0:
            _show(state, text, timer, D_80062CD8, 120, 4);
            break;
        case -1:
            _show(state, text, timer, D_80062C44, 240, 4);
            break;
        case -2:
            _show(state, text, timer, D_80062C54, 240, 5);
            break;
        case -3:
            _show(state, text, timer, D_80062CEC, 240, 4);
            break;
        case -4:
            _show(state, text, timer, D_80062D10, 240, 4);
            break;
        case -6:
            _show(state, text, timer, D_80062D20, 240, 4);
            break;
        }
        break;
    case 4:
        if (_shown(timer, up)) {
            *text = NULL;
            *state = -1;
        }
        break;
    case 5:
        if (_shown(timer, up)) {
            *text = D_80062D28;
            *state = 6;
        }
        break;
    case 6:
        if (up & 0x40) {
            *text = D_80062D48;
            Sound_PlayEffect(1, 0x80);
            *state = 7;
            return 2;
        }
        if (up & 0x20) {
            Sound_PlayEffect(3, 0x80);
            _show(state, text, timer, D_80062D5C, 120, 4);
        }
        break;
    case 7:
        if (Card_Format() < 0) {
            _show(state, text, timer, D_80062D6C, 240, 4);
        } else {
            *text = D_80062CC8;
            *state = 1;
            return 2;
        }
        break;
    }
    return 0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005B76C);
#endif

extern char D_80062DC4[];      /* "Now Loading..." */
extern char D_80062DD4[];      /* "Load Successful." */
extern char D_80062DE8[];      /* "No Data." */

#ifdef NON_MATCHING
/* A step of loading: state 0 question, 2 load, 4 show the error; -1 done. Returns
   frames to wait, or -1 when a board was loaded */
s32 func_8005BBAC(s32 *state, char **text, s32 *timer, s32 up, u8 **img, u16 *clut, BdBoard *b) {
    u8 *pixels;
    u16 *c;
    s32 i, r;

    switch (*state) {
    case 0:
        if (up & 0x40) {
            *text = D_80062DC4;
            Sound_PlayEffect(1, 0x80);
            *state = 2;
            return 2;
        }
        if (up & 0x20) {
            *text = NULL;
            Sound_PlayEffect(3, 0x80);
            *state = -1;
        }
        break;
    case 2:
        pixels = Heap_Alloc(0x2000);
        c = Heap_Alloc(0x200);
        r = BoardSave_Load(0, c, pixels);
        if (r >= 0) {
            for (i = 0; i < 0x1000; i++) {
                img[0][i] = pixels[i];
                img[1][i] = pixels[0x1000 + i];
            }
            for (i = 0; i < 0xFF; i++) {
                clut[i] = i < 0x40 ? c[i] | 0x8000 : c[i];
            }
            clut[0xFF] = 0;
            b->style = r / 4;
            b->type = r % 4;
            _show(state, text, timer, D_80062DD4, 120, -1);
        } else {
            _show(state, text, timer,
                  r == -1 ? D_80062C44 : r == -5 || r == -2 ? D_80062DE8 : r == -4 ? D_80062D10 : D_80062D20,
                  240, 4);
        }
        Heap_Free(c);
        Heap_Free(pixels);
        return r >= 0 ? -1 : 0;
    case 4:
        if (_shown(timer, up)) {
            *text = NULL;
            *state = -1;
        }
        break;
    }
    return 0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005BBAC);
#endif

#ifdef NON_MATCHING
static const u8 _grey[4] = {0x80, 0x80, 0x80, 0};
static const u8 _blue[4] = {0x20, 0x20, 0x60, 0};
#endif

#ifdef NON_MATCHING
/* The whole screen but for the cursor */
void *func_8005BE94(u_long *ot, void *p, s32 mode, u8 **img, BdColour *pal, BdCursor *cur, s32 area, u8 *mask,
                    s32 style, s32 flags) {
    s32 on = 0; /* 1 the palette, 2 to 4 a slider */

    p = func_8005DE88(ot, p, mode);
    p = func_8005C374(ot, p, mode, cur, img, pal, area, mask, style, flags);
    if (area == BD_PALETTE) {
        on = 1;
    } else if (area == BD_SLIDERS) {
        on = (_px(cur) - 0x1A) / 20 + 2;
    }
    p = func_8005D200(ot, p, 0x10, 0x40, pal, on);
    return func_8005F4AC(ot, p, 0x10, 0xC9, 0x11D, 0x10, _grey, _blue, 0);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005BE94);
#endif

#ifdef NON_MATCHING
/* An empty picture: colour 1 above, 2 below */
void func_8005C020(u8 **img) {
    s32 i;

    for (i = 0; i < 0x1000; i++) {
        img[0][i] = 1;
        img[1][i] = 2;
    }
    func_8005C328(img, 0);
    func_8005C328(img, 1);
    D_800631FC = 0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005C020);
#endif

#ifdef NON_MATCHING
/* Is point n of the picture (both halves one after the other) outside the board? */
static s32 _outside(const u8 *mask, s32 n) {
    return (mask[n >> 3] >> (n & 7)) & 1;
}
#endif

#ifdef NON_MATCHING
/* Take the picture of the current board; colour 0 outside of it */
void func_8005C0A8(u8 **img, u8 *mask) {
    s32 i;

    for (i = 0; i < 0x2000; i++) {
        img[i >> 12][i & 0xFFF] = _outside(mask, i) ? 0 : BD_PIXELS[i];
    }
    func_8005C328(img, 0);
    func_8005C328(img, 1);
    D_800631FC = 0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005C0A8);
#endif

#ifdef NON_MATCHING
/* Give the picture to the game; colour 255 outside the board */
void func_8005C204(u8 **img, u8 *mask) {
    s32 i;

    for (i = 0; i < 0x2000; i++) {
        BD_PIXELS[i] = _outside(mask, i) ? 0xFF : img[i >> 12][i & 0xFFF];
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005C204);
#endif

#ifdef NON_MATCHING
/* Load a half of the picture into VRAM */
void func_8005C328(u8 **img, s32 half) {
    RECT r;

    r.x = 0x300;
    r.y = half * 0x20;
    r.w = 0x40;
    r.h = 0x20;
    LoadImage(&r, (u_long *)img[half]);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005C328);
#endif

#ifdef NON_MATCHING
static void *_line_prim(u_long *ot, void *p, s32 x0, s32 y0, s32 x1, s32 y1, s32 r, s32 g, s32 b) {
    LINE_F2 *q = p;

    setlen(q, 3);
    setcode(q, 0x40);
    q->r0 = r;
    q->g0 = g;
    q->b0 = b;
    q->x0 = x0;
    q->y0 = y0;
    q->x1 = x1;
    q->y1 = y1;
    addPrim(ot, q);
    return q + 1;
}

static void *_tile(u_long *ot, void *p, s32 x, s32 y, s32 size, s32 r, s32 g, s32 b) {
    TILE *q = p;

    setlen(q, 3);
    setcode(q, 0x60);
    q->r0 = r;
    q->g0 = g;
    q->b0 = b;
    q->x0 = x;
    q->y0 = y;
    q->w = size;
    q->h = size;
    addPrim(ot, q);
    return q + 1;
}
#endif

#ifdef NON_MATCHING
/* 40 columns of the picture, four times as large, with the line or box under way */
void *func_8005C374(u_long *ot, void *p, s32 mode, BdCursor *cur, u8 **img, BdColour *pal, s32 area, u8 *mask,
                    s32 style, s32 flags) {
    s32 grey = (g_FrameCount & 0x3F) - 0x20;
    s32 i, x, y, c, half;

    grey = (grey < 0 ? -grey : grey) * 2 + 0x30;
    if (!(flags & 1)) { /* grid */
        for (i = 0; i < 41; i++) {
            p = _line_prim(ot, p, 0x6A + i * 4, 0x3F, 0x6A + i * 4, 0xBF, 0x40, 0x40, 0x40);
        }
        for (i = 0; i < 33; i++) {
            p = _line_prim(ot, p, 0x6A, 0x3F + i * 4, 0x10A, 0x3F + i * 4, 0x40, 0x40, 0x40);
        }
    }
    if (area == BD_CANVAS) {
        if (mode == 1) {
            p = func_80060824(ot, p, D_800631FC, _column(cur), _line(cur), _blink());
        } else if (mode == 2 || mode == 3) {
            p = func_8006135C(ot, p, D_800631FC, _column(cur), _line(cur), _blink());
        }
    }
    for (i = 0; i < 40; i++) {
        x = D_800631FC + i;
        half = x >= 0x80;
        x &= 0x7F;
        for (y = 0; y < 32; y++) {
            if (!(flags & 2) && _outside(mask, half * 0x1000 + y * 0x80 + x)) {
                p = _tile(ot, p, 0x6A + i * 4, 0x3F + y * 4, 4, grey, grey, grey);
            } else {
                c = img[half][y * 0x80 + x];
                p = _tile(ot, p, 0x6A + i * 4, 0x3F + y * 4, 4, pal[c][0], pal[c][1], pal[c][2]);
            }
        }
    }
    return func_8005C7CC(ot, p, area == BD_PREVIEW, style, flags);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005C374);
#endif

#ifdef NON_MATCHING
/* The whole picture in its real size, the shape of the board over it and a frame around
   the part that is shown large */
void *func_8005C7CC(u_long *ot, void *p, s32 on, s32 style, s32 flags) {
    static const BdCell shape[3] = {
        {0, 0x20, 0x80, 0x20, 0x7332, 5}, {0x80, 0x20, 0x80, 0x20, 0x7332, 5}, {0, 0x60, 0x80, 0x20, 0x7332, 5},
    };
    BdCell c;
    s32 shade = (g_FrameCount & 0x3F) - 0x20;
    u8 colour[4];
    s32 i;

    shade = (shade < 0 ? -shade : shade) + 0x1C;
    colour[0] = colour[1] = colour[2] = on ? _blink() : 0xC0;
    p = func_8005EDD8(ot, p, D_800631FC + 0x1F, 0x17, 0x29, 0x21, colour);
    for (i = 0; i < 2; i++) {
        if (!(flags & 2)) {
            c = shape[style];
            if (i != 0) {
                c.v += 0x20;
            }
            p = _cell(ot, p, 0x20 + i * 0x80, 0x18, &c, shade);
        }
        c.u = 0;
        c.v = i * 0x20;
        c.w = 0x80;
        c.h = 0x20;
        c.clut = 0x7DF0;
        c.tpage = 0x8C;
        p = _cell(ot, p, 0x20 + i * 0x80, 0x18, &c, 0x80);
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005C7CC);
#endif

#ifdef NON_MATCHING
/* The directions move the cursor in the picture, and the picture under it */
void func_8005CB9C(BdCursor *cur, s32 held) {
    s32 x, y;

    if (!(held & 0xF000)) {
        return;
    }
    if (held & 8) { /* fast */
        D_800631EC = D_800631EC < 2 ? D_800631EC : 1;
    }
    if (!_repeat()) {
        return;
    }
    y = _line(cur);
    if (held & 0x1000) {
        y--;
    }
    if (held & 0x4000) {
        y++;
    }
    x = _column(cur);
    if (held & 0x8000) {
        if (x > 0) {
            x--;
        } else if (D_800631FC > 0) {
            D_800631FC--;
            x = 0;
        }
    }
    if (held & 0x2000) {
        if (x < 0x27) {
            x++;
        } else if (D_800631FC < 0xD8) {
            D_800631FC++;
            x = 0x27;
        }
    }
    _place(cur, _clamp(x, 0x27) * 4 + 0x6D, _clamp(y, 0x1F) * 4 + 0x42);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005CB9C);
#endif

#ifdef NON_MATCHING
/* The cursor is in the picture: use the tool, or go to the palette or the menu */
void func_8005CD14(s32 mode, BdCursor *cur, s32 held, s32 down, s32 up, u8 **img, u8 *mask) {
    s32 x, y, changed = 0;

    if (!(held & 0xF000)) {
        if (up & 0x10) {
            Sound_PlayEffect(2, 0x80);
            func_8005D860(cur);
        } else if (up & 0x80) {
            Sound_PlayEffect(2, 0x80);
            func_8005E224(mode, cur);
        }
    }
    x = _column(cur) + D_800631FC;
    y = _line(cur);
    switch (mode) {
    case 0:
        changed = func_8005FF24(x, y, held, down, img, &D_800631F8, mask);
        break;
    case 1:
        changed = func_80060108(x, y, held, down, img, &D_800631F8, mask);
        break;
    case 2:
        changed = func_80060E6C(x, y, held, down, img, &D_800631F8, mask);
        break;
    case 3:
        changed = func_8006177C(x, y, held, down, img, &D_800631F8, mask);
        break;
    case 4:
        changed = func_80061AC0(x, y, held, down, img, &D_800631F8, mask);
        break;
    }
    if (changed) {
        func_8005C328(img, 0);
        func_8005C328(img, 1);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005CD14);
#endif

#ifdef NON_MATCHING
/* The mouse moves the frame in the small picture */
void func_8005CF38(BdCursor *cur, s32 held) {
    if (held & 0x400000) {
        D_800631FC = _clamp(_px(cur) - 0x34, 0xD8);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005CF38);
#endif

#ifdef NON_MATCHING
/* The first palette: eight colours in eight strengths */
void func_8005CF8C(BdColour *pal, u16 *clut) {
    s32 i, c;

    D_800631F8 = 7;
    for (i = 0; i < 0x100; i++) {
        c = i < 0x40 ? (8 - (i >> 3)) * 0xFF / 8 : 0;
        pal[i][0] = (i & 2) ? c : 0;
        pal[i][1] = (i & 4) ? c : 0;
        pal[i][2] = (i & 1) ? c : 0;
        pal[i][3] = i < 0x40;
    }
    func_8005F634(clut, pal, 0x100);
    func_8005D8C4((u_long *)clut);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005CF8C);
#endif

#ifdef NON_MATCHING
/* Take the palette of the current board */
void func_8005D0F0(BdColour *pal, u16 *clut) {
    s32 i;

    D_800631F8 = 0;
    for (i = 0; i < 0x100; i++) {
        clut[i] = i < 0x40 ? BD_CLUT[i] | 0x8000 : BD_CLUT[i] & 0x7F;
    }
    func_8005F6A4(pal, clut, 0x100);
    func_8005D8C4((u_long *)clut);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005D0F0);
#endif

#ifdef NON_MATCHING
/* Give it to the game */
void func_8005D194(u16 *clut) {
    s32 i;

    for (i = 0; i < 0xFF; i++) {
        BD_CLUT[i] = i < 0x40 ? clut[i] | 0x8000 : clut[i] & 0x7F;
    }
    BD_CLUT[0xFF] = 0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005D194);
#endif

#ifdef NON_MATCHING
/* The 64 colours, and the sliders blue, red, green of the one in use */
void *func_8005D200(u_long *ot, void *p, s32 x, s32 y, BdColour *pal, s32 on) {
    static const u8 dark[4] = {0x20, 0x20, 0x20, 0};
    static const u8 part[3] = {2, 0, 1};
    u8 *now = pal[D_800631F8];
    POLY_G4 *q;
    u8 c[4];
    s32 i, v;

    c[0] = c[1] = c[2] = on == 1 ? _blink() : 0xC0;
    p = func_8005EDD8(ot, p, D_800631F8 % 8 * 8 + 0x18, D_800631F8 / 8 * 8 + 0x44, 7, 7, c);
    for (i = 0; i < 64; i++) {
        p = _tile(ot, p, x + 8 + i % 8 * 8, y + 4 + i / 8 * 8, 8, pal[i][0], pal[i][1], pal[i][2]);
    }
    for (i = 0; i < 3; i++) {
        v = i + 2 == on ? _blink() : 0xFF;
        p = _line_prim(ot, p, 0x1E + i * 20, 0xA7 - (now[part[i]] >> 3), 0x29 + i * 20, 0xA7 - (now[part[i]] >> 3),
                       v, v, v);
        q = p;
        setlen(q, 8);
        setcode(q, 0x38);
        q->x0 = q->x2 = 0x20 + i * 20;
        q->x1 = q->x3 = 0x28 + i * 20;
        q->y0 = q->y1 = 0x88;
        q->y2 = q->y3 = 0xA8;
        q->r0 = q->r1 = i == 1 ? 0xFF : 0;
        q->g0 = q->g1 = i == 2 ? 0xFF : 0;
        q->b0 = q->b1 = i == 0 ? 0xFF : 0;
        q->r2 = q->g2 = q->b2 = 0;
        q->r3 = q->g3 = q->b3 = 0;
        addPrim(ot, q);
        p = q + 1;
    }
    for (i = 0; i < 3; i++) {
        p = func_8005F77C(ot, p, 0x1C + i * 20, 0xAA, now[part[i]] >> 3, 2, NULL);
    }
    p = func_8005EEF8(ot, p, 0x18, 0xB4, 0x40, 8, now, 0);
    return func_8005F238(ot, p, x, y, 0x50, 0x7F, _grey, dark, 0);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005D200);
#endif

#ifdef NON_MATCHING
/* The cursor is in the palette */
void func_8005D764(BdCursor *cur, s32 held, s32 down, s32 up, BdColour *pal) {
    if (down & 0x400000) {
        Sound_PlayEffect(7, 0x80);
        D_800631F8 = (_py(cur) - 0x44) / 8 * 8 + (_px(cur) - 0x18) / 8;
        return;
    }
    if (held & 0xF000) {
        return;
    }
    if ((up & 0x400040) == 0x40) {
        Sound_PlayEffect(7, 0x80);
        _back(cur);
    } else if (up & 0x10) {
        Sound_PlayEffect(2, 0x80);
        func_8005DB4C(cur, pal);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005D764);
#endif

#ifdef NON_MATCHING
/* Cursor to the colour in use */
void func_8005D860(BdCursor *cur) {
    _place(cur, D_800631F8 % 8 * 8 + 0x1C, D_800631F8 / 8 * 8 + 0x48);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005D860);
#endif

#include "ovl/shared/func_8005D8C4__bdedit.c"

#ifdef NON_MATCHING
/* Set a part of the colour in use: slider 0 blue, 1 red, 2 green */
static void _set_part(BdColour *pal, u16 *clut, s32 slider, s32 value) {
    static const u8 part[3] = {2, 0, 1};

    if (slider >= 0 && slider < 3) {
        pal[D_800631F8][part[slider]] = value;
    }
    func_8005F634(&clut[D_800631F8], &pal[D_800631F8], 1);
    func_8005D8C4((u_long *)clut);
}
#endif

#ifdef NON_MATCHING
/* Up and down move a slider */
void func_8005D908(BdCursor *cur, s32 held, BdColour *pal, u16 *clut) {
    s32 n, v;

    if (!(held & 0x5000) || !_repeat()) {
        return;
    }
    n = (_px(cur) - 0x1A) / 20;
    v = pal[D_800631F8][n == 0 ? 2 : n == 1 ? 0 : 1] >> 3;
    if (held & 0x1000) {
        v++;
    }
    if (held & 0x4000) {
        v--;
    }
    v = _clamp(v, 0x1F);
    cur->y = (0xA7 - v) << 16;
    _set_part(pal, clut, n, v * 0xFF / 31);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005D908);
#endif

#ifdef NON_MATCHING
/* Cursor to the first slider */
void func_8005DB4C(BdCursor *cur, BdColour *pal) {
    _place(cur, 0x24, 0xA7 - (pal[D_800631F8][2] >> 3));
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005DB4C);
#endif

#ifdef NON_MATCHING
/* The cursor is on the sliders */
void func_8005DB84(BdCursor *cur, s32 held, s32 down, s32 up, BdColour *pal, u16 *clut) {
    s32 n;

    if (held & 0x400000) {
        _set_part(pal, clut, (_px(cur) - 0x1A) / 20, (0xA7 - _py(cur)) * 0xFF / 31);
    } else if (!(held & 0xF000) && (up & 0x400040) == 0x40) {
        Sound_PlayEffect(7, 0x80);
        _back(cur);
    }
    if (!(held & 0xF000) && (up & 0x10)) {
        Sound_PlayEffect(2, 0x80);
        func_8005D860(cur);
    }
    if (!(held & 0x5000) && (down & 0xA000)) {
        n = (_px(cur) - 0x1A) / 20;
        if (down & 0x8000) {
            n--;
        }
        if (down & 0x2000) {
            n++;
        }
        if (n == _clamp(n, 2)) {
            Sound_PlayEffect(0, 0x80);
        }
        cur->x = (_clamp(n, 2) * 20 + 0x24) << 16;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005DB84);
#endif

#ifdef NON_MATCHING
/* The nine pictures of the menu; the one of mode is lit */
void *func_8005DE88(u_long *ot, void *p, s32 mode) {
    static const u8 uv[9][2] = {{0x00, 0x00}, {0x30, 0x00}, {0x60, 0x00}, {0x90, 0x00}, {0xC0, 0x00},
                                {0x30, 0x10}, {0x60, 0x10}, {0x00, 0xA0}, {0x90, 0x10}};
    BdCell c;
    s32 i;

    c.w = 0x18;
    c.h = 0xF;
    c.clut = 0x7330;
    c.tpage = 5;
    for (i = 0; i < 9; i++) {
        c.u = uv[i][0] + (i == mode ? 0x18 : 0);
        c.v = uv[i][1];
        p = _cell(ot, p, 0x116, 0x3F + i * 15, &c, 0x80);
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005DE88);
#endif

extern char D_80062F24[];      /* "Checking Memory Card." */
extern char D_80062F3C[];      /* "Load Board Data? (yes/no)" */
extern char D_80062F58[];      /* "Edit New Board? (yes/no)" */
extern char D_80062F74[];      /* "Exit? (yes/no)" */

#ifdef NON_MATCHING
/* The cursor is in the menu. Returns the mode, with 0x80 when it has a question */
s32 func_8005E010(s32 mode, BdCursor *cur, s32 *flags, char **text, s32 *timer, s32 held, s32 down, s32 up) {
    char *const question[4] = {D_80062F3C, D_80062F24, D_80062F58, D_80062F74};
    s32 item = (_py(cur) - 0x3F) / 15;
    s32 chosen = -1;

    if ((down & 0x400000) && item < 5) { /* the mouse chooses tools only */
        chosen = item;
    } else if ((up & 0x400040) == 0x40 && !(held & 0xF000)) {
        chosen = item;
        _back(cur);
    } else if ((up & 0x200020) == 0x20 && !(held & 0xF000)) {
        Sound_PlayEffect(3, 0x80);
        _back(cur);
    }
    if (chosen < 0 || chosen >= 9) {
        return mode;
    }
    if (chosen < 5) {
        Sound_PlayEffect(7, 0x80);
        func_8005FF08();
        *text = NULL;
        return chosen;
    }
    Sound_PlayEffect(5, 0x80);
    *text = question[chosen - 5];
    *timer = -1;
    *flags &= ~2;
    return chosen | 0x80;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005E010);
#endif

#ifdef NON_MATCHING
/* Cursor to a tool in the menu */
void func_8005E224(s32 mode, BdCursor *cur) {
    _place(cur, 0x122, mode * 15 + 0x46);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005E224);
#endif

#ifdef NON_MATCHING
/* Cursor to the picture's corner */
void func_8005E244(BdCursor *cur) {
    D_800631E8 = 0;
    D_800631EC = 0;
    _place(cur, 0x6B, 0x40);
    D_800631F0 = cur->x;
    D_800631F4 = cur->y;
    D_800631FC = 0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005E244);
#endif

#ifdef NON_MATCHING
/* Read the pad and, in port 2, the mouse (its buttons are 0x400040 and 0x200020), and
   move the cursor. Returns the held buttons */
s32 func_8005E284(BdCursor *cur, s32 area, BdColour *pal, u16 *clut) {
    u8 mouse[40];
    s32 held = Pad_Read(0, NULL) & 0xFFFF;
    s32 x, y, n;

    mouse[0] = mouse[1] = mouse[3] = mouse[4] = 0;
    Pad_Read(1, mouse);
    if (!(held & 0xF000)) {
        D_800631EC = 0;
    }
    if (mouse[4] == 0x12) {
        if (mouse[3] & 8) {
            held |= 0x400040;
        }
        if (mouse[3] & 4) {
            held |= 0x200020;
        }
    }
    if (mouse[4] == 0x12 && (mouse[0] != 0 || mouse[1] != 0)) {
        D_800631E8 = 1;
        cur->x = _clamp(cur->x + (s8)mouse[0] * 0x10000, 0x13F0000);
        cur->y += (s8)mouse[1] * 0x10000;
        if (cur->y < 0x100000) {
            cur->y = 0x100000;
        }
        if (cur->y > 0xDFFFFF) {
            cur->y = 0xDF0000;
        }
        D_800631EC = 0;
    } else {
        switch (area) {
        case BD_CANVAS:
            if (!(held & 4)) {
                func_8005CB9C(cur, held);
            }
            break;
        case BD_PALETTE:
            if ((held & 0xF000) && _repeat()) {
                x = D_800631F8 % 8 - ((held & 0x8000) != 0) + ((held & 0x2000) != 0);
                y = D_800631F8 / 8 - ((held & 0x1000) != 0) + ((held & 0x4000) != 0);
                x = _clamp(x, 7);
                y = _clamp(y, 7);
                _place(cur, x * 8 + 0x1D, y * 8 + 0x49);
                D_800631F8 = y * 8 + x;
            }
            break;
        case BD_SLIDERS:
            func_8005D908(cur, held, pal, clut);
            break;
        case BD_MENU:
            if ((held & 0x5000) && _repeat()) {
                n = (_py(cur) - 0x3F) / 15 - ((held & 0x1000) != 0) + ((held & 0x4000) != 0);
                if (n == _clamp(n, 8)) {
                    Sound_PlayEffect(0, 0x80);
                }
                _place(cur, 0x122, _clamp(n, 8) * 15 + 0x46);
            }
            break;
        default:
            if (held & 0xF000) {
                _back(cur);
            }
            break;
        }
    }
    if (D_800631EC > 0) {
        D_800631EC--;
    }
    return held;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005E284);
#endif

#ifdef NON_MATCHING
/* The mouse's arrow */
void *func_8005E6A4(u_long *ot, void *p, s32 x, s32 y) {
    POLY_G4 *q = p;

    if (D_800631E8 == 0) {
        return p;
    }
    setlen(q, 8);
    setcode(q, 0x38);
    q->x0 = x + 0x10;
    q->y0 = y + 0xA;
    q->x1 = x;
    q->y1 = y;
    q->x2 = x + 0xA;
    q->y2 = y + 0xA;
    q->x3 = x + 0xA;
    q->y3 = y + 0x10;
    q->r0 = q->g0 = q->b0 = 0x40;
    q->r1 = q->g1 = q->b1 = 0xFF;
    q->r2 = q->g2 = q->b2 = 0xC0;
    q->r3 = q->g3 = q->b3 = 0x40;
    addPrim(ot, q);
    return q + 1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005E6A4);
#endif

#ifdef NON_MATCHING
/* A frame around the point under the cursor */
void *func_8005E784(u_long *ot, void *p, BdCursor *cur) {
    u8 c[4];

    D_800631F0 = cur->x;
    D_800631F4 = cur->y;
    c[0] = c[1] = c[2] = _blink();
    return func_8005EDD8(ot, p, _column(cur) * 4 + 0x6A, _line(cur) * 4 + 0x3F, 4, 4, c);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005E784);
#endif

#ifdef NON_MATCHING
/* The same in the menu */
void *func_8005E840(u_long *ot, void *p, BdCursor *cur) {
    u8 c[4];

    c[0] = c[1] = c[2] = _blink();
    return func_8005EDD8(ot, p, (_px(cur) - 0x116) / 24 * 24 + 0x115, (_py(cur) - 0x3F) / 15 * 15 + 0x3E, 0x19,
                         0x10, c);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005E840);
#endif

#ifdef NON_MATCHING
/* Where is the cursor? */
s32 func_8005E90C(BdCursor *cur) {
    static const struct { s16 x0, x1, y0, y1; } area[5] = {
        {0x6A, 0x10A, 0x3F, 0xBF},  /* BD_CANVAS */
        {0x18, 0x58, 0x44, 0x84},
        {0x1A, 0x56, 0x88, 0xA8},
        {0x20, 0x120, 0x18, 0x38},
        {0x116, 0x12E, 0x3F, 0xC6}, /* BD_MENU */
    };
    s32 i;

    for (i = 0; i < 5; i++) {
        if (_px(cur) >= area[i].x0 && _px(cur) < area[i].x1 && _py(cur) >= area[i].y0 && _py(cur) < area[i].y1) {
            return i + 1;
        }
    }
    return -1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005E90C);
#endif

#ifdef NON_MATCHING
/* Turn the picture upside down */
void func_8005E9EC(u8 **img) {
    s32 x, y;
    u8 t;

    for (y = 0; y < 32; y++) {
        for (x = 0; x < 0x80; x++) {
            t = img[0][y * 0x80 + x];
            img[0][y * 0x80 + x] = img[1][(31 - y) * 0x80 + x];
            img[1][(31 - y) * 0x80 + x] = t;
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005E9EC);
#endif

#ifdef NON_MATCHING
/* The half with the cursor */
static u8 *_half(u8 **img, BdCursor *cur) {
    return img[D_800631FC + _column(cur) >= 0x80];
}
#endif

#ifdef NON_MATCHING
/* Move a half by one point: left */
void func_8005EA68(u8 **img, BdCursor *cur) {
    u8 *h = _half(img, cur);
    s32 x, y;

    for (y = 0; y < 32; y++, h += 0x80) { /* (the first column is copied, not moved around) */
        for (x = 0; x < 0x7F; x++) {
            h[x] = h[x + 1];
        }
        h[0x7F] = h[0];
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005EA68);
#endif

#ifdef NON_MATCHING
/* right */
void func_8005EAF0(u8 **img, BdCursor *cur) {
    u8 *h = _half(img, cur);
    s32 x, y;

    for (y = 0; y < 32; y++, h += 0x80) {
        for (x = 0x7F; x > 0; x--) {
            h[x] = h[x - 1];
        }
        h[0] = h[0x7F];
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005EAF0);
#endif

#ifdef NON_MATCHING
/* up */
void func_8005EB70(u8 **img, BdCursor *cur) {
    u8 *h = _half(img, cur);
    s32 x, y;

    for (x = 0; x < 0x80; x++, h++) {
        for (y = 0; y < 31; y++) {
            h[y * 0x80] = h[(y + 1) * 0x80];
        }
        h[31 * 0x80] = h[0];
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005EB70);
#endif

#ifdef NON_MATCHING
/* down */
void func_8005EBF8(u8 **img, BdCursor *cur) {
    u8 *h = _half(img, cur);
    s32 x, y;

    for (x = 0; x < 0x80; x++, h++) {
        for (y = 31; y > 0; y--) {
            h[y * 0x80] = h[(y - 1) * 0x80];
        }
        h[0] = h[31 * 0x80];
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005EBF8);
#endif

#ifdef NON_MATCHING
/* Empty the copy */
void func_8005EC7C(u8 **img, u16 *clut) {
    s32 i;

    for (i = 0; i < 0x2000; i++) {
        img[0][i] = 0;
        img[1][i] = 0;
    }
    for (i = 0; i < 0x100; i++) {
        clut[i] = 0;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005EC7C);
#endif

#ifdef NON_MATCHING
/* Copy the picture and its palette */
void func_8005ECC8(u8 **img, u8 **copy, u16 *clut, u16 *clut_copy) {
    s32 i;

    for (i = 0; i < 0x2000; i++) {
        copy[0][i] = img[0][i];
        copy[1][i] = img[1][i];
    }
    for (i = 0; i < 0x100; i++) {
        clut_copy[i] = clut[i];
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005ECC8);
#endif

#ifdef NON_MATCHING
/* Change them for the copy */
void func_8005ED3C(u8 **img, u8 **copy, u16 *clut, u16 *clut_copy) {
    s32 i, t;

    for (i = 0; i < 0x2000; i++) {
        t = copy[0][i];
        copy[0][i] = img[0][i];
        img[0][i] = t;
        t = copy[1][i];
        copy[1][i] = img[1][i];
        img[1][i] = t;
    }
    for (i = 0; i < 0x100; i++) {
        t = clut_copy[i];
        clut_copy[i] = clut[i];
        clut[i] = t;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005ED3C);
#endif

#ifdef NON_MATCHING
typedef struct {
    u_long tag;
    u8 r0, g0, b0, code;
    s16 x0, y0, x1, y1, x2, y2;
    u_long pad;
} BdLine3; /* LINE_F3 */

static void *_corner(u_long *ot, void *p, s32 x0, s32 y0, s32 x1, s32 y1, s32 x2, s32 y2, const u8 *c) {
    BdLine3 *q = p;

    setlen(q, 5);
    setcode(q, 0x48);
    q->pad = 0x55555555;
    q->r0 = c[0];
    q->g0 = c[1];
    q->b0 = c[2];
    q->x0 = x0;
    q->y0 = y0;
    q->x1 = x1;
    q->y1 = y1;
    q->x2 = x2;
    q->y2 = y2;
    addPrim(ot, q);
    return q + 1;
}

/* After a half-transparent shape: the way it is mixed */
static void *_blend(u_long *ot, void *p, s32 blend) {
    DR_TPAGE *d = p;

    if (!(blend & 0x80)) {
        return p;
    }
    setlen(d, 1);
    d->code[0] = 0xE1000000 | ((blend & 3) << 5);
    addPrim(ot, d);
    return d + 1;
}
#endif

#ifdef NON_MATCHING
/* A frame */
void *func_8005EDD8(u_long *ot, void *p, s32 x, s32 y, s32 w, s32 h, const u8 *c) {
    p = _corner(ot, p, x, y, x + w, y, x + w, y + h, c);
    return _corner(ot, p, x, y, x, y + h, x + w, y + h, c);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005EDD8);
#endif

#ifdef NON_MATCHING
/* A filled box. blend: 0x80 + way */
void *func_8005EEF8(u_long *ot, void *p, s32 x, s32 y, s32 w, s32 h, const u8 *c, s32 blend) {
    TILE *q = p;

    setlen(q, 3);
    setcode(q, (blend & 0x80) ? 0x62 : 0x60);
    q->r0 = c[0];
    q->g0 = c[1];
    q->b0 = c[2];
    q->x0 = x;
    q->y0 = y;
    q->w = w;
    q->h = h;
    addPrim(ot, q);
    return _blend(ot, q + 1, blend);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005EEF8);
#endif

#ifdef NON_MATCHING
/* A box that is darker at two corners */
void *func_8005F058(u_long *ot, void *p, s32 x, s32 y, s32 w, s32 h, const u8 *c, s32 blend) {
    POLY_G4 *q = p;

    setlen(q, 8);
    setcode(q, (blend & 0x80) ? 0x3A : 0x38);
    q->x0 = q->x2 = x;
    q->x1 = q->x3 = x + w;
    q->y0 = q->y1 = y;
    q->y2 = q->y3 = y + h;
    q->r0 = q->r3 = c[0];
    q->g0 = q->g3 = c[1];
    q->b0 = q->b3 = c[2];
    q->r1 = q->r2 = c[0] * 2 / 3;
    q->g1 = q->g2 = c[1] * 2 / 3;
    q->b1 = q->b2 = c[2] * 2 / 3;
    addPrim(ot, q);
    return _blend(ot, q + 1, blend);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005F058);
#endif

#ifdef NON_MATCHING
/* A box with a frame */
void *func_8005F238(u_long *ot, void *p, s32 x, s32 y, s32 w, s32 h, const u8 *edge, const u8 *c, s32 blend) {
    p = func_8005EDD8(ot, p, x - 1, y - 1, w + 1, h + 1, edge);
    return func_8005EEF8(ot, p, x, y, w, h, c, blend);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005F238);
#endif

#ifdef NON_MATCHING
void *func_8005F4AC(u_long *ot, void *p, s32 x, s32 y, s32 w, s32 h, const u8 *edge, const u8 *c, s32 blend) {
    p = func_8005EDD8(ot, p, x - 1, y - 1, w + 1, h + 1, edge);
    return func_8005F058(ot, p, x, y, w, h, c, blend);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005F4AC);
#endif

#ifdef NON_MATCHING
/* Colours for VRAM */
void func_8005F634(u16 *clut, BdColour *pal, s32 n) {
    s32 i;

    for (i = 0; i < n; i++) {
        clut[i] = (pal[i][3] ? 0x8000 : 0) | (pal[i][2] >> 3) << 10 | (pal[i][1] >> 3) << 5 | pal[i][0] >> 3;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005F634);
#endif

#ifdef NON_MATCHING
/* and back */
void func_8005F6A4(BdColour *pal, u16 *clut, s32 n) {
    s32 i;

    for (i = 0; i < n; i++) {
        pal[i][0] = (clut[i] & 0x1F) * 0xFF / 31;
        pal[i][1] = ((clut[i] >> 5) & 0x1F) * 0xFF / 31;
        pal[i][2] = ((clut[i] >> 10) & 0x1F) * 0xFF / 31;
        pal[i][3] = clut[i] >> 15;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005F6A4);
#endif

#ifdef NON_MATCHING
/* A number */
void *func_8005F77C(u_long *ot, void *p, s32 x, s32 y, s32 value, s32 digits, u8 *c) {
    RECT font;

    font.x = 0x160;
    font.y = 0x68;
    font.w = 8;
    font.h = 8;
    return Number_DrawRight(ot, p, &font, 0x7333, x, y, value, digits, c);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005F77C);
#endif

#ifdef NON_MATCHING
/* The small words on the screen */
void *func_8005F7E8(u_long *ot, void *p) {
    static const BdCell word[5] = {
        {0xD8, 0x18, 0x10, 8, 0x7331, 5}, {0x50, 0xA0, 0x20, 8, 0x7331, 5}, {0xF0, 0x00, 0x10, 8, 0x7331, 5},
        {0xE8, 0x18, 0x18, 8, 0x7331, 5}, {0xE0, 0x10, 0x20, 8, 0x7331, 5},
    };
    static const BdCell upright[2] = {{0xC0, 0x10, 0x10, 8, 0x7331, 5}, {0xD0, 0x10, 0x10, 8, 0x7331, 5}};
    static const s16 at[5][2] = {{0x6E, 0x37}, {0x14, 0x37}, {0x58, 0xF}, {0xD4, 0xF}, {0x14, 0xC0}};
    static const s16 upright_at[2][2] = {{0x17, 0x30}, {0x11E, 0x30}};
    const BdCell *c;
    POLY_FT4 *q;
    s32 i;

    for (i = 0; i < 5; i++) {
        p = _cell(ot, p, at[i][0], at[i][1], &word[i], 0x80);
    }
    for (i = 0; i < 2; i++) { /* from below to above */
        c = &upright[i];
        q = p;
        setlen(q, 9);
        setcode(q, 0x2C);
        q->x0 = q->x1 = upright_at[i][0];
        q->x2 = q->x3 = upright_at[i][0] + c->h;
        q->y0 = q->y2 = upright_at[i][1];
        q->y1 = q->y3 = upright_at[i][1] - c->w;
        q->u0 = q->u2 = c->u - 1;
        q->u1 = q->u3 = c->u + c->w - 1;
        q->v0 = q->v1 = c->v;
        q->v2 = q->v3 = c->v + c->h;
        q->clut = c->clut;
        q->tpage = c->tpage;
        q->r0 = q->g0 = q->b0 = 0x80;
        addPrim(ot, q);
        p = q + 1;
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005F7E8);
#endif

extern char D_800630C8[];      /* "\\EDIT\\EDIT.FBD;1" */
extern char D_800630DC[];      /* "\\EDIT\\DESIGN.FBD;1" */

#ifdef NON_MATCHING
/* Load the pictures of the editor. The shapes of the three styles become masks: a bit
   for every point outside the board, 0x400 bytes each */
void func_8005FB54(u8 *mask) {
    static const s16 at[3][2] = {{0x140, 0x20}, {0x160, 0x20}, {0x140, 0x60}};
    u16 shape[0x20 * 0x40];
    RECT r;
    s32 i, k;

    Image_LoadFile(D_800630C8);
    Image_LoadFile(D_800630DC);
    for (i = 0; i < 3; i++) {
        r.x = at[i][0];
        r.y = at[i][1];
        r.w = 0x20;
        r.h = 0x40;
        StoreImage(&r, (u_long *)shape);
        DrawSync(0);
        for (k = 0; k < 0x400; k++) {
            mask[k] = 0;
        }
        for (k = 0; k < 0x2000; k++) {
            if ((shape[k >> 2] >> ((k & 3) * 4)) & 0xF) {
                mask[k >> 3] |= 1 << (k & 7);
            }
        }
        mask += 0x400;
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005FB54);
#endif

#ifdef NON_MATCHING
/* A text. The characters 1 and 2 are the pictures of the buttons for yes and no */
void *func_8005FCFC(u_long *ot, void *p, s32 x, s32 y, char *text, const u8 *c) {
    SPRT *q = p;
    u8 *s = (u8 *)text;
    s32 n;

    if (text == NULL) {
        return p;
    }
    for (; *s != 0; s++, q++) {
        setlen(q, 4);
        setcode(q, 0x64);
        q->x0 = x;
        q->r0 = q->g0 = q->b0 = 0x80;
        if (*s >= 0x20) {
            n = *s - 0x20;
            q->y0 = y;
            q->w = 8;
            q->h = 0xC;
            q->u0 = n % 16 * 8;
            q->v0 = n / 16 * 12 + 0xB0;
            q->clut = 0x7334;
            if (c != NULL) {
                q->r0 = c[0];
                q->g0 = c[1];
                q->b0 = c[2];
            }
            x += 8;
        } else {
            q->y0 = y - 2;
            q->w = 0x10;
            q->h = 0x10;
            q->u0 = *s == 2 ? 0x30 : 0x40;
            q->v0 = 0xA0;
            q->clut = *s == 2 ? 0x7335 : 0x7336;
            x += 0x10;
        }
        addPrim(ot, q);
    }
    return Draw_TexturePage(ot, q, 5);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005FCFC);
#endif

#ifdef NON_MATCHING
/* Is (x, y) a point of the board? */
s32 func_8005FE98(u8 *mask, s32 x, s32 y) {
    if ((u32)x >= 0x100 || (u32)y >= 0x20) {
        return 0;
    }
    return !_outside(mask, (x >> 7) * 0x1000 + y * 0x80 + (x & 0x7F));
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005FE98);
#endif

#ifdef NON_MATCHING
/* No line or box under way */
void func_8005FF08(void) {
    D_80063200 = -1;
    D_80063204 = -1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005FF08);
#endif

#ifdef NON_MATCHING
static void _set(u8 **img, s32 x, s32 y, s32 colour, u8 *mask) {
    if (func_8005FE98(mask, x, y)) {
        img[x >> 7][y * 0x80 + (x & 0x7F)] = colour;
    }
}

/* Take the colour under the cursor. Returns 0 outside the board */
static s32 _pick(u8 **img, s32 x, s32 y, s32 *colour, u8 *mask) {
    if (!func_8005FE98(mask, x, y)) {
        return 0;
    }
    Sound_PlayEffect(4, 0x80);
    *colour = img[x >> 7][y * 0x80 + (x & 0x7F)];
    return 1;
}

/* A tool with two corners: the first press keeps one, the second draws. The other
   button forgets it, or takes a colour */
static s32 _two_points(s32 x, s32 y, s32 held, s32 down, u8 **img, s32 *colour, u8 *mask,
                       void (*draw)(u8 **, s32, s32, s32, s32, s32, u8 *)) {
    s32 drawn = 0;

    if (!(held & 0x20) && (down & 0x40)) {
        if (D_80063200 < 0 || D_80063204 < 0) {
            D_80063200 = x;
            D_80063204 = y;
        } else {
            draw(img, D_80063200, D_80063204, x, y, *colour, mask);
            func_8005FF08();
            drawn = 1;
        }
    }
    if (!(held & 0x40) && (down & 0x20)) {
        if ((D_80063200 >= 0 && D_80063204 >= 0) || !_pick(img, x, y, colour, mask)) {
            func_8005FF08();
        }
    }
    return drawn;
}
#endif

#ifdef NON_MATCHING
/* The tools. All return 1 when the picture has changed. The pen: */
s32 func_8005FF24(s32 x, s32 y, s32 held, s32 down, u8 **img, s32 *colour, u8 *mask) {
    s32 drawn = 0;

    if ((held & 0x60) == 0x40 && func_8005FE98(mask, x, y)) {
        _set(img, x, y, *colour, mask);
        drawn = 1;
    }
    if (!(held & 0x40) && (down & 0x20)) {
        _pick(img, x, y, colour, mask);
    }
    return drawn;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005FF24);
#endif

#ifdef NON_MATCHING
/* Line */
s32 func_80060108(s32 x, s32 y, s32 held, s32 down, u8 **img, s32 *colour, u8 *mask) {
    return _two_points(x, y, held, down, img, colour, mask, func_80060318);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80060108);
#endif

#ifdef NON_MATCHING
void func_80060318(u8 **img, s32 x0, s32 y0, s32 x1, s32 y1, s32 colour, u8 *mask) {
    s32 x = x1 < x0 ? x1 : x0;
    s32 y = x1 < x0 ? y1 : y0;
    s32 dx = x1 < x0 ? x0 - x1 : x1 - x0;
    s32 dy = x1 < x0 ? y0 - y1 : y1 - y0;

    if (dx < -dy) {
        func_800603DC(img, x, y, dx, dy, colour, mask);
    } else if (dx < dy) {
        func_800604F4(img, x, y, dx, dy, colour, mask);
    } else if (dy <= 0) {
        func_80060604(img, x, y, dx, dy, colour, mask);
    } else {
        func_80060714(img, x, y, dx, dy, colour, mask);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80060318);
#endif

#ifdef NON_MATCHING
/* steep, up */
void func_800603DC(u8 **img, s32 x, s32 y, s32 dx, s32 dy, s32 colour, u8 *mask) {
    s32 n = -dy;
    s32 e = n / 2;
    s32 i;

    for (i = 0; i <= n; i++, y--) {
        _set(img, x, y, colour, mask);
        e += dx;
        if (e >= n) {
            e -= n;
            x++;
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_800603DC);
#endif

#ifdef NON_MATCHING
/* steep, down */
void func_800604F4(u8 **img, s32 x, s32 y, s32 dx, s32 dy, s32 colour, u8 *mask) {
    s32 e = dy / 2;
    s32 i;

    for (i = 0; i <= dy; i++, y++) {
        _set(img, x, y, colour, mask);
        e += dx;
        if (e >= dy) {
            e -= dy;
            x++;
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_800604F4);
#endif

#ifdef NON_MATCHING
/* flat, up */
void func_80060604(u8 **img, s32 x, s32 y, s32 dx, s32 dy, s32 colour, u8 *mask) {
    s32 e = dx / 2;
    s32 i;

    for (i = 0; i <= dx; i++, x++) {
        _set(img, x, y, colour, mask);
        e -= dy;
        if (e >= dx) {
            e -= dx;
            y--;
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80060604);
#endif

#ifdef NON_MATCHING
/* flat, down */
void func_80060714(u8 **img, s32 x, s32 y, s32 dx, s32 dy, s32 colour, u8 *mask) {
    s32 e = dx / 2;
    s32 i;

    for (i = 0; i <= dx; i++, x++) {
        _set(img, x, y, colour, mask);
        e += dy;
        if (e >= dx) {
            e -= dx;
            y++;
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80060714);
#endif

#ifdef NON_MATCHING
/* A point in the large picture, if its column is shown */
static void *_dot(u_long *ot, void *p, s32 first, s32 x, s32 y, s32 shade) {
    if (x < first || x >= first + 40) {
        return p;
    }
    return _tile(ot, p, (x - first) * 4 + 0x6A, y * 4 + 0x3F, 4, shade, shade, shade);
}
#endif

#ifdef NON_MATCHING
/* Show the line from the first corner to the cursor, column x of the screen */
void *func_80060824(u_long *ot, void *p, s32 first, s32 x, s32 y, s32 shade) {
    s32 x0 = D_80063200, y0 = D_80063204;
    s32 dx, dy;

    if (x0 < 0 || y0 < 0) {
        return p;
    }
    x += first;
    p = _line_prim(ot, p, x0 + 0x20, y0 + 0x18, x + 0x20, y + 0x18, shade, shade, shade);
    if (x < x0) {
        dx = x0 - x;
        dy = y0 - y;
        x0 = x;
        y0 = y;
    } else {
        dx = x - x0;
        dy = y - y0;
    }
    if (dx < -dy) {
        return func_800609EC(ot, p, first, x0, y0, dx, dy, shade);
    }
    if (dx < dy) {
        return func_80060B18(ot, p, first, x0, y0, dx, dy, shade);
    }
    if (dy <= 0) {
        return func_80060C34(ot, p, first, x0, y0, dx, dy, shade);
    }
    return func_80060D50(ot, p, first, x0, y0, dx, dy, shade);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80060824);
#endif

#ifdef NON_MATCHING
/* steep, up */
void *func_800609EC(u_long *ot, void *p, s32 first, s32 x, s32 y, s32 dx, s32 dy, s32 shade) {
    s32 n = -dy;
    s32 e = n / 2;
    s32 i;

    for (i = 0; i <= n; i++, y--) {
        p = _dot(ot, p, first, x, y, shade);
        e += dx;
        if (e >= n) {
            e -= n;
            x++;
        }
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_800609EC);
#endif

#ifdef NON_MATCHING
/* steep, down */
void *func_80060B18(u_long *ot, void *p, s32 first, s32 x, s32 y, s32 dx, s32 dy, s32 shade) {
    s32 n = dy;
    s32 e = n / 2;
    s32 i;

    for (i = 0; i <= n; i++, y++) {
        p = _dot(ot, p, first, x, y, shade);
        e += dx;
        if (e >= n) {
            e -= n;
            x++;
        }
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80060B18);
#endif

#ifdef NON_MATCHING
/* flat, up */
void *func_80060C34(u_long *ot, void *p, s32 first, s32 x, s32 y, s32 dx, s32 dy, s32 shade) {
    s32 n = dx;
    s32 e = n / 2;
    s32 i;

    for (i = 0; i <= n; i++, x++) {
        p = _dot(ot, p, first, x, y, shade);
        e -= dy;
        if (e >= n) {
            e -= n;
            y--;
        }
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80060C34);
#endif

#ifdef NON_MATCHING
/* flat, down */
void *func_80060D50(u_long *ot, void *p, s32 first, s32 x, s32 y, s32 dx, s32 dy, s32 shade) {
    s32 n = dx;
    s32 e = n / 2;
    s32 i;

    for (i = 0; i <= n; i++, x++) {
        p = _dot(ot, p, first, x, y, shade);
        e += dy;
        if (e >= n) {
            e -= n;
            y++;
        }
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80060D50);
#endif

#ifdef NON_MATCHING
/* Box */
s32 func_80060E6C(s32 x, s32 y, s32 held, s32 down, u8 **img, s32 *colour, u8 *mask) {
    return _two_points(x, y, held, down, img, colour, mask, func_8006107C);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80060E6C);
#endif

#ifdef NON_MATCHING
static s32 _min(s32 a, s32 b) { return a < b ? a : b; }
static s32 _max(s32 a, s32 b) { return a > b ? a : b; }
#endif

#ifdef NON_MATCHING
void func_8006107C(u8 **img, s32 x0, s32 y0, s32 x1, s32 y1, s32 colour, u8 *mask) {
    s32 l = _min(x0, x1), r = _max(x0, x1);
    s32 t = _min(y0, y1), b = _max(y0, y1);

    func_80061180(img, l, r, t, colour, mask);
    func_80061180(img, l, r, b, colour, mask);
    func_8006126C(img, l, t, b, colour, mask);
    func_8006126C(img, r, t, b, colour, mask);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8006107C);
#endif

#ifdef NON_MATCHING
void func_80061180(u8 **img, s32 x0, s32 x1, s32 y, s32 colour, u8 *mask) {
    for (; x0 <= x1; x0++) {
        _set(img, x0, y, colour, mask);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80061180);
#endif

#ifdef NON_MATCHING
void func_8006126C(u8 **img, s32 x, s32 y0, s32 y1, s32 colour, u8 *mask) {
    for (; y0 <= y1; y0++) {
        _set(img, x, y0, colour, mask);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8006126C);
#endif

#ifdef NON_MATCHING
/* Show the box from the first corner to the cursor */
void *func_8006135C(u_long *ot, void *p, s32 first, s32 x, s32 y, s32 shade) {
    s32 x0 = D_80063200, y0 = D_80063204;
    s32 l, r, t, b;
    u8 c[4];

    if (x0 < 0 || y0 < 0) {
        return p;
    }
    x += first;
    c[0] = c[1] = c[2] = shade;
    p = _corner(ot, p, x0 + 0x20, y0 + 0x18, x0 + 0x20, y + 0x18, x + 0x20, y + 0x18, c);
    p = _corner(ot, p, x0 + 0x20, y0 + 0x18, x + 0x20, y0 + 0x18, x + 0x20, y + 0x18, c);
    l = _min(x0, x);
    r = _max(x0, x);
    t = _min(y0, y);
    b = _max(y0, y);
    p = func_800615CC(ot, p, first, l, r, t, shade);
    p = func_800615CC(ot, p, first, l, r, b, shade);
    p = func_8006169C(ot, p, first, l, t, b, shade);
    return func_8006169C(ot, p, first, r, t, b, shade);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8006135C);
#endif

#ifdef NON_MATCHING
void *func_800615CC(u_long *ot, void *p, s32 first, s32 x0, s32 x1, s32 y, s32 shade) {
    for (; x0 <= x1; x0++) {
        p = _dot(ot, p, first, x0, y, shade);
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_800615CC);
#endif

#ifdef NON_MATCHING
void *func_8006169C(u_long *ot, void *p, s32 first, s32 x, s32 y0, s32 y1, s32 shade) {
    for (; y0 <= y1; y0++) {
        p = _dot(ot, p, first, x, y0, shade);
    }
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8006169C);
#endif

#ifdef NON_MATCHING
/* Filled box */
s32 func_8006177C(s32 x, s32 y, s32 held, s32 down, u8 **img, s32 *colour, u8 *mask) {
    return _two_points(x, y, held, down, img, colour, mask, func_8006198C);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8006177C);
#endif

#ifdef NON_MATCHING
void func_8006198C(u8 **img, s32 x0, s32 y0, s32 x1, s32 y1, s32 colour, u8 *mask) {
    s32 x;

    for (x = _min(x0, x1); x <= _max(x0, x1); x++) {
        func_8006126C(img, x, _min(y0, y1), _max(y0, y1), colour, mask);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8006198C);
#endif

#ifdef NON_MATCHING
/* Paint */
s32 func_80061AC0(s32 x, s32 y, s32 held, s32 down, u8 **img, s32 *colour, u8 *mask) {
    if ((down & 0x40) && !(held & 0x20) && func_8005FE98(mask, x, y)) {
        func_80061C98(img, x, y, *colour, mask);
    }
    if (!(held & 0x40) && (down & 0x20)) {
        _pick(img, x, y, colour, mask);
    }
    return 1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80061AC0);
#endif

#ifdef NON_MATCHING
/* Paint all points around (x, y) that have its colour. It stays in its half (and looks
   at the first half's mask, as in the original) */
void func_80061C98(u8 **img, s32 x, s32 y, s32 colour, u8 *mask) {
    u8 *half = img[x >> 7];
    u8 *seen, *todo;
    s32 old, n, i;

    x &= 0x7F;
    old = half[y * 0x80 + x];
    if (old == colour) {
        return;
    }
    seen = Heap_Alloc(0x200);
    for (i = 0; i < 0x200; i++) {
        seen[i] = 0;
    }
    todo = Heap_Alloc(0x802);
    todo[0] = x;
    todo[1] = y;
    n = 1;
    do {
        n--;
        n = func_80061DC4(half, todo[n * 2], todo[n * 2 + 1], colour, mask, seen, todo, n, old);
    } while (n > 0);
    Heap_Free(todo);
    Heap_Free(seen);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80061C98);
#endif

#ifdef NON_MATCHING
/* Paint the line with (x, y), keep the starts of the lines above and below it in todo.
   Returns how many are kept */
s32 func_80061DC4(u8 *half, s32 x, s32 y, s32 colour, u8 *mask, u8 *seen, u8 *todo, s32 n, s32 old) {
    s32 above = 0, below = 0;
    s32 now;

    while (x > 0 && func_80061FA0(half, seen, mask, old, colour, x - 1, y)) {
        x--;
    }
    do {
        if (y > 0) {
            now = func_80061FA0(half, seen, mask, old, colour, x, y - 1);
            if (now && !above && n < 0x400) {
                todo[n * 2] = x;
                todo[n * 2 + 1] = y - 1;
                n++;
            }
            above = now;
        }
        if (y < 31) {
            now = func_80061FA0(half, seen, mask, old, colour, x, y + 1);
            if (now && !below && n < 0x400) {
                todo[n * 2] = x;
                todo[n * 2 + 1] = y + 1;
                n++;
            }
            below = now;
        }
        half[y * 0x80 + x] = colour;
        x++;
    } while (x < 0x80 && func_80061FA0(half, seen, mask, old, colour, x, y));
    return n;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80061DC4);
#endif

#ifdef NON_MATCHING
/* Is it a point to paint? (nothing is ever marked in seen) */
s32 func_80061FA0(u8 *half, u8 *seen, u8 *mask, s32 old, s32 colour, s32 x, s32 y) {
    return half[y * 0x80 + x] == old && func_8005FE98(mask, x, y) && !((seen[y * 0x10 + (x >> 3)] >> (x & 7)) & 1);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_80061FA0);
#endif

#ifdef NON_MATCHING
/* Left and right change v; returns the new value */
static s32 _choose(s32 v, s32 max, s32 down) {
    if ((down & 0x8000) && v > 0) {
        Sound_PlayEffect(0, 0x80);
        v--;
    }
    if ((down & 0x2000) && v < max) {
        Sound_PlayEffect(0, 0x80);
        v++;
    }
    return v;
}
#endif

#ifdef NON_MATCHING
/* The menu for a new board: style, type, picture to start from, start */
void *func_8006207C(u_long *ot, void *p, s32 held, s32 down, s32 up, BdBoard *b, u8 **img, BdColour *pal,
                    u16 *clut) {
    b->done = 0;
    if ((down & 0x1000) && b->row > 0) {
        Sound_PlayEffect(0, 0x80);
        b->row--;
    } else if ((down & 0x4000) && b->row < 3) {
        Sound_PlayEffect(0, 0x80);
        b->row++;
    } else {
        switch (b->row) {
        case 0:
            b->style = _choose(b->style, 2, down);
            break;
        case 1:
            b->type = _choose(b->type, 2, down);
            break;
        case 2:
            b->design = _choose(b->design, 31, down);
            break;
        default:
            if (up & 0x40) {
                Sound_PlayEffect(1, 0x80);
                func_800628F4(b, img, pal, clut);
                b->done = 1;
            }
            break;
        }
    }
    return func_8006230C(ot, p, b);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8006207C);
#endif

extern char D_80063130[], D_8006313C[], D_80063148[], D_8006315C[]; /* names of the rows */
extern char D_80063198[];      /* "SELECT NEW BOARD" */
extern char D_800631AC[], D_800631B8[], D_800631C4[]; /* styles */
extern char D_800631CC[], D_800631D4[], D_800631DC[]; /* types */
extern char D_800631E4[];      /* "No." */

#ifdef NON_MATCHING
void *func_8006230C(u_long *ot, void *p, BdBoard *b) {
    static const u8 plain[4] = {0x40, 0x40, 0x20, 0x20};
    static const u8 lit[4] = {0x80, 0x80, 0x40, 0x20};
    static const u8 title[4] = {0x60, 0x40, 0xA0, 0x20};
    static const s16 at[4][2] = {{0x74, 0x2A}, {0x78, 0x4E}, {0x40, 0x72}, {0x74, 0xC8}};
    static const s16 at_style[3] = {0x14, 0x78, 0xEC};
    static const s16 at_type[3] = {0x24, 0x88, 0xEC};
    static const BdCell shape[3] = {
        {0, 0x20, 0x80, 0x40, 0x7332, 5}, {0x80, 0x20, 0x80, 0x40, 0x7332, 5}, {0, 0x60, 0x80, 0x40, 0x7332, 5},
    };
    char *const rows[4] = {D_80063130, D_8006313C, D_80063148, D_8006315C};
    char *const styles[3] = {D_800631AC, D_800631B8, D_800631C4};
    char *const types[3] = {D_800631CC, D_800631D4, D_800631DC};
    /* a word: 0 not chosen, 1 chosen, 2 chosen and in the row of the cursor */
    u8 shade[3][4] = {{0x38, 0x38, 0x38, 0x20}, {0x80, 0x80, 0x80, 0x20}, {0x80, 0x80, 0x80, 0x20}};
    BdCell c;
    RECT font;
    s32 i, a, x, y;

    p = func_8005FCFC(ot, p, 0x60, 0x18, D_80063198, title);
    for (i = 0; i < 4; i++) {
        p = func_8005FCFC(ot, p, at[i][0], at[i][1], rows[i], i == b->row ? lit : plain);
    }
    a = (g_FrameCount & 0x1F) - 0x10;
    shade[2][0] = shade[2][1] = shade[2][2] = (a < 0 ? -a : a) * 6 + 0x60;
    for (i = 0; i < 3; i++) {
        p = func_8005FCFC(ot, p, at_style[i], 0x38, styles[i], shade[(b->style == i) << (b->row == 0)]);
    }
    for (i = 0; i < 3; i++) {
        p = func_8005FCFC(ot, p, at_type[i], 0x5C, types[i], shade[(b->type == i) << (b->row == 1)]);
    }
    i = b->row == 2 ? 2 : 0;
    p = func_8005FCFC(ot, p, 0xD8, 0x72, D_800631E4, shade[i]);
    font.x = 0x140;
    font.y = 0xBC;
    font.w = 8;
    font.h = 0xC;
    p = Number_DrawRight(ot, p, &font, 0x7334, 0xF0, 0x72, b->design, 2, shade[i]);
    /* the picture in the shape of the board */
    a = (g_FrameCount & 0x3F) - 0x20;
    p = _cell(ot, p, 0x60, 0x80, &shape[b->style], (a < 0 ? -a : a) + 0x1C);
    x = b->design % 4 * 0x40 + 0x200;
    y = b->design / 4 * 0x40;
    c.u = 0;
    c.v = y % 0x100;
    c.w = 0x80;
    c.h = 0x40;
    c.clut = (b->design + 0x1D7) << 6 | 0x30;
    c.tpage = (y & 0x100) >> 4 | 0x80 | (x & 0x3FF) >> 6;
    return _cell(ot, p, 0x60, 0x80, &c, 0x80);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8006230C);
#endif

#ifdef NON_MATCHING
/* Make the new board: its picture, 32 colours from that and 32 others */
void func_800628F4(BdBoard *b, u8 **img, BdColour *pal, u16 *clut) {
    RECT r;
    s32 i, c;

    r.x = b->design % 4 * 0x40 + 0x200;
    r.y = b->design / 4 * 0x40;
    r.w = 0x40;
    r.h = 0x40;
    MoveImage(&r, 0x300, 0);
    r.x = 0x300;
    r.y = b->design + 0x1D7;
    r.w = 0x100;
    r.h = 1;
    StoreImage(&r, (u_long *)clut);
    for (i = 0; i < 2; i++) {
        r.x = 0x300;
        r.y = i * 0x20;
        r.w = 0x40;
        r.h = 0x20;
        StoreImage(&r, (u_long *)img[i]);
    }
    DrawSync(0);
    func_8005F6A4(pal, clut, 0x20);
    for (i = 0; i < 0x20; i++) {
        c = ((0x1F - i) / 8 + 1) * 0xFF / 4;
        pal[0x20 + i][0] = (i & 2) ? c : 0;
        pal[0x20 + i][1] = (i & 4) ? c : 0;
        pal[0x20 + i][2] = (i & 1) ? c : 0;
        pal[0x20 + i][3] = 1;
    }
    for (i = 0x40; i < 0x100; i++) {
        pal[i][0] = pal[i][1] = pal[i][2] = pal[i][3] = 0;
    }
    func_8005F634(clut, pal, 0x100);
    func_8005D8C4((u_long *)clut);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_800628F4);
#endif

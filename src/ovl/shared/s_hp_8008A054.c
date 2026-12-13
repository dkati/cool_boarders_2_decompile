/* for: hp omt tm */
typedef struct {
    DRAWENV draw;
    DISPENV disp;
    u_long *ot;
    void *pk;
    void *cur;
} S8008A054_DB;
typedef struct { s32 v[3]; } S8008A054_N;
extern s16 D_8004534C;
extern u16 D_80047DC0;
extern void func_80012868();
extern u32 func_8001B320(s32 port, u8 *info);
extern s32 func_8001F378(void *ptr);
extern void Sound_PlayEffect();
extern void *func_8001DE20();
extern void *s_hp_8008A470();
#if defined(OVL_TM)
#define LAST_ITEM 1
extern TexCell sd_comb_80099B90;    /* title */
extern void *s_tm_800883D0(u_long *ot, void *p, s32 x, s32 y, s32 sel, s32 glow);
#elif defined(OVL_OMT)
#define LAST_ITEM 2
typedef struct { u8 b[8]; } S8008A054_F;
typedef struct { u8 b[4]; } S8008A054_C;
extern char *D_80047DC4[];          /* course names */
extern u8 sd_comb_80099B84[0xC];    /* title */
extern u8 sd_comb_80099B90[8];      /* font */
extern u8 sd_comb_80099B98[4];      /* colour */
extern S8008A054_N sd_hp_800931F8;
extern void *func_80012C30();
extern void *s_omt_800862C4();
#else
#define LAST_ITEM 2
extern TexCell sd_comb_80099B90;    /* title */
extern S8008A054_N sd_hp_800931F8;
extern void *s_hp_800885D8();
#endif
extern void *func_80012950();
extern void *func_80012B6C();

#ifdef NON_MATCHING
/* The menu after a run in HP, OMT and TM, with its own draw loop: slides in
   over the ranking for 28 frames, then up/down move and X picks. Returns the
   code of the picked item. TM fills the grade's bar meanwhile. */
#if defined(OVL_TM)
s32 s_hp_8008A054(s32 rank, s32 grade, s32 made, s32 missed, s32 time) {
#elif defined(OVL_OMT)
s32 s_hp_8008A054(s32 who, s32 rank, s32 v, u8 *name0, u8 *name1) {
#else
s32 s_hp_8008A054(s32 rank, s32 v, u8 *name0, u8 *name1) {
#endif
    S8008A054_DB db[2];
    u_long ot0[3];
    u_long ot1[3];
    S8008A054_DB *d;
    s32 dx = 0, dy = 0;
    s32 state = 0, next;
    s32 slide = 0x1C;
    s32 item = 0;
    s32 pad = -1, old, hit;
    s32 buf, k;
#if defined(OVL_TM)
    TexCell title = sd_comb_80099B90;
    s32 codes[2];
    s32 fill = 0, limit;

    codes[0] = 0;
    codes[1] = 3;
#elif defined(OVL_OMT)
    S8008A054_F font = *(S8008A054_F *)sd_comb_80099B90;
    TexCell title = *(TexCell *)sd_comb_80099B84;
    S8008A054_C rgb = *(S8008A054_C *)sd_comb_80099B98;
    S8008A054_N codes = sd_hp_800931F8;
#else
    TexCell title = sd_comb_80099B90;
    S8008A054_N codes = sd_hp_800931F8;
#endif

    func_80012868(db, 0x2000);
    db[0].ot = ot0;
    db[1].ot = ot1;
    Sound_PlayEffect(0xF, 0xC8);
#ifdef OVL_TM
    limit = grade == 0 ? 0xFF : 0xFF - (grade - 1) * 0xFF / 10;
#endif
    buf = D_8004534C;
    do {
        next = state;
        old = pad;
        pad = func_8001B320(0, 0);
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
            }
        } else if (state == 1) {
            dx = 0;
            dy = 0;
            k = 0;
            if (hit & 0x40) {
                Sound_PlayEffect(0x12, 0x80);
                next = -1;
            } else if ((hit & 0x1000) && item > 0) {
                Sound_PlayEffect(0x11, 0x80);
                item--;
                k = 1;
            } else if ((hit & 0x4000) && item < LAST_ITEM) {
                Sound_PlayEffect(0x11, 0x80);
                item++;
                k = 1;
            }
#ifdef OVL_TM
            if (k == 0 && fill < limit) {
                fill++;
            }
#endif
        }
        d = &db[buf];
        d->cur = d->pk;
        ClearOTag(d->ot, 3);
        if (state == 0) {
            d->cur = func_80012950(d->ot, d->cur, 0x10, 0x10, &title, 0x80);
            d->cur = func_80012B6C(d->ot, d->cur, title.tpage);
#if defined(OVL_TM)
            d->cur = s_tm_800883D0(d->ot, d->cur, 0, 0, rank, 0);
#elif defined(OVL_OMT)
            d->cur = func_80012C30(d->ot, d->cur, &font, 0x733E, 0x80, 0x18, D_80047DC4[who], &rgb, 0);
            d->cur = s_omt_800862C4(d->ot, d->cur, who - 10, 0, 0, rank, 0);
#else
            d->cur = s_hp_800885D8(d->ot, d->cur, 0, 0, rank, 0);
#endif
        }
        d->cur = func_8001DE20(d->ot + 1, d->cur, dx, dy, 0, 0);
#ifdef OVL_TM
        d->cur = s_hp_8008A470(d->ot + 2, d->cur, dx, dy, state != 0 ? item : -1, rank, grade, made, missed, time,
                               fill);
#else
        d->cur = s_hp_8008A470(d->ot + 2, d->cur, dx, dy, state != 0 ? item : -1, rank, v, name0, name1);
#endif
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
        D_80047DC0++;
    } while (state >= 0);
    DrawSync(0);
    func_8001F378(db[0].pk);
    func_8001F378(db[1].pk);
    D_8004534C = buf;
#ifdef OVL_TM
    return codes[item];
#else
    return codes.v[item];
#endif
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_hp_8008A054);
#endif
#undef LAST_ITEM

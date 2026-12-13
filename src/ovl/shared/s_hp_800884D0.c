/* for: hp main_sel mode_sel tm */
#if defined(OVL_MAIN_SEL)
#define RANK_TITLE sd_main_sel_8007AB08
#elif defined(OVL_MODE_SEL)
#define RANK_TITLE D_80070368
#else
#define RANK_TITLE sd_hp_800930C8
#endif
#if defined(OVL_TM) || defined(OVL_MODE_SEL)
#define RANK_TABLE s_tm_800883D0
#else
#define RANK_TABLE s_hp_800885D8
#endif
extern TexCell RANK_TITLE;
extern void *RANK_TABLE();
extern void *func_80012950();
extern void *func_80012B6C();
#if defined(OVL_HP) || defined(OVL_TM)
extern void Sound_PlayEffect();
#endif

#ifdef NON_MATCHING
/* The ranking screen: title and table at (x, y); a button (keys, -1: none)
   sets the state to -1. Returns the next free primitive. */
void *s_hp_800884D0(u_long *ot, void *p, s32 keys, s32 *st, s32 x, s32 y) {
    TexCell title = RANK_TITLE;
    s32 state = st[0];

    if (keys != -1 && (keys & 0x870)) {
#if defined(OVL_HP) || defined(OVL_TM)
        Sound_PlayEffect(0x12, 0x80);
#endif
        state = -1;
    }
    p = func_80012950(ot, p, x + 0x10, y + 0x10, &title, 0x80);
    p = func_80012B6C(ot, p, title.tpage);
    p = RANK_TABLE(ot, p, x, y, st[1], 0);
    st[0] = state;
    return p;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_hp_800884D0);
#endif
#undef RANK_TITLE
#undef RANK_TABLE

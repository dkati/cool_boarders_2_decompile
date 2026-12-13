/* The entry of a race overlay; RACE_ENTRY is its name. */
#if defined(OVL_SBC1) || defined(OVL_SBC2)
#define RACE_OPENING /* the opening mode (0) has a block of its own */
#define RACE_CHAMP S8005FBB0
#else
#define RACE_CHAMP void /* not used there */
#endif
#if defined(OVL_FREE) || defined(OVL_HP) || defined(OVL_OMT) || defined(OVL_TM) || defined(OVL_SBC2)
#define RACE_SAVES   /* the memory card is checked at the end */
#endif
#if defined(OVL_COMB) || defined(OVL_VS)
#define RACE_NAMES sd_comb_800A5D50
#else
#define RACE_NAMES sd_bp_8009FC88
#endif
#if OVL_RIDER == 0
#define RACE_RUN sd_comb_800A5D4C
#else
#define RACE_RUN sd_bp_8009FC84
#endif

extern u8 *sd_comb_800A5B1C;
extern s16 *RACE_NAMES;
extern RACE_CHAMP *sd_sbc1_80090BFC; /* the championship */
extern s32 *sd_bp_8009FA40;         /* best split times of the course */
extern ShRace *sd_comb_800A5D5C;
extern ShBlock3BF4 *RACE_RUN;       /* the saved run to race against */
extern s32 D_80047D14;              /* save data changed */
extern s16 g_RandomTunes[];            /* music of each course */
extern void SpuSetKey();
extern s32 DrawSync();
extern void func_8001BF08();
extern void func_80012770();
extern void Sound_PlayEffectOn();
extern s32 func_8001EC78();
extern s32 func_8001C67C();
extern s32 func_8001C208();
extern s32 s_bp_80061FB0();
#ifdef RACE_SAVES
extern void func_8001827C();
#endif
#ifdef RACE_OPENING
extern u8 s_comb_80091424(u8 *h);
#endif
#ifdef OVL_SBC2
extern s32 func_8001C3C4();
extern s16 D_8009B7D4[];
#endif

/* Set the pointers into the setup block, run the race with its music and load
   the files of what comes next, by the mode and by how the race ended (2 next
   race, 3, 4 stop, 5 nothing to load, else back to the title).
   Returns the overlay to run next. */
s32 RACE_ENTRY(GameState *state) {
    u32 *head = 0;
    s32 demo = 0;
    s32 end, ret;
    s16 keep;

    func_8001BF08();
    sd_comb_800A5B1C = (u8 *)&D_800570C8.unk2C;
    RACE_NAMES = &D_800570C8.unk46;
    sd_comb_800A5D5C = (ShRace *)&D_800570C8;
    sd_sbc1_80090BFC = (RACE_CHAMP *)&D_800570C8.stage;
    sd_bp_8009FA40 = (s32 *)&D_800570C8.course[D_800570C8.unk14];
#if defined(OVL_SBC2)
    if (D_800570C8.stage == 0) {
        D_80047D14 = 0;
    }
#elif defined(RACE_SAVES)
    D_80047D14 = 0;
#endif
    SpuSetKey(0, 0x800000);
    if (D_800570C8.mode == 0) {
#ifdef RACE_OPENING
        head = (u32 *)state->unkC[4];
        s_comb_80091424((u8 *)head);
#endif
        state->unk8 = 0;
    }
    func_80012770(320, 240);
    RACE_RUN = (ShBlock3BF4 *)state->unk4;
#ifdef OVL_FREE
    if (state->unkC[8] == 1 || state->unkC[8] < 0) {
        demo = state->unkC[8];
    }
#endif

    /* the race runs with the music number in unk16 */
    keep = D_800570C8.unk16;
    switch (D_800570C8.mode) {
    case 0:
    case 5:
        D_800570C8.unk16 = 14;
        break;
    case 1:
        D_800570C8.unk16 = g_RandomTunes[D_800570C8.unk14];
        break;
    case 2:
    case 3:
    case 4: /* chosen in the menu, 10 = none */
        D_800570C8.unk16 = keep != 10 ? g_RandomTunes[keep] : 0;
        break;
    case 7:
        D_800570C8.unk16 = 15;
        break;
    case 8:
        D_800570C8.unk16 = 20;
        break;
    default:
        D_800570C8.unk16 = 0;
        break;
    }
#ifdef OVL_FREE
    if (state->unkC[8] < 0) {
        D_800570C8.unk16 = g_RandomTunes[D_800570C8.unk14];
    }
#endif
    end = s_bp_80061FB0(state, demo);
    D_800570C8.unk16 = keep;
#ifdef OVL_FREE
    if (demo == 1 || demo < 0) {
        D_800570C8.sel[0].v[0] = 0;
        D_800570C8.sel[0].v[1] = 0;
        D_800570C8.sel[0].v[4] = 0;
        D_800570C8.unk14 = 0;
    }
#endif

    if (end < 2 || end > 5) {
        func_8001BF08();
        func_8001C130(state, 1);
    } else if (end == 5) {
#ifdef OVL_SBC2
        func_8001C3C4(state, D_8009B7D4);
        return 6;
#endif
    } else if (D_800570C8.mode == 0) {
        D_800570C8.mode = 1;
        Sound_PlayEffectOn(0xDC9, 0x800000, 12, 0xC0);
        if (head != 0) { /* the original always does this, also without a block */
            func_8001EC78(head[3]);
            DrawSync(0);
            func_8001EC78(head[4]);
            DrawSync(0);
        }
        s_comb_8005AEA4((u32 *)state);
        return func_8001C67C(state, 2);
    } else if (D_800570C8.mode == 1) {
        Sound_PlayEffectOn(0xDC9, 0x800000, 12, 0xC0);
        D_800570C8.mode = 0;
        D_800570C8.stage++;
        if (end == 2) {
            s_comb_8005AEA4((u32 *)state);
            ret = func_8001C67C(state, 1);
            state->unk8 = 0;
            return ret;
        }
        func_8001C208(state, end == 4);
        return 6;
    } else {
        func_8001C208(state, 0);
    }
#ifdef RACE_SAVES
    func_8001827C();
#endif
    return 3;
}
#undef RACE_OPENING
#undef RACE_CHAMP
#undef RACE_SAVES
#undef RACE_NAMES
#undef RACE_RUN

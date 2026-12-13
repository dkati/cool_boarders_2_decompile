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
extern s32 g_SaveNeeded;              /* save data changed */
extern s16 g_RandomTunes[];            /* music of each course */
extern void SpuSetKey();
extern s32 DrawSync();
extern void Link_Close();
extern void Screen_SetSize();
extern void Sound_PlayEffectOn();
extern s32 func_8001EC78();
extern s32 State_GoRace();
extern s32 State_GoRaceMenu();
extern s32 s_bp_80061FB0();
#ifdef RACE_SAVES
extern void func_8001827C();
#endif
#ifdef RACE_OPENING
extern u8 s_comb_80091424(u8 *h);
#endif
#ifdef OVL_SBC2
extern s32 State_GoEnding();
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

    Link_Close();
    sd_comb_800A5B1C = (u8 *)&g_SetupBlock.unk2C;
    RACE_NAMES = &g_SetupBlock.unk46;
    sd_comb_800A5D5C = (ShRace *)&g_SetupBlock;
    sd_sbc1_80090BFC = (RACE_CHAMP *)&g_SetupBlock.stage;
    sd_bp_8009FA40 = (s32 *)&g_SetupBlock.courseRec[g_SetupBlock.course];
#if defined(OVL_SBC2)
    if (g_SetupBlock.stage == 0) {
        g_SaveNeeded = 0;
    }
#elif defined(RACE_SAVES)
    g_SaveNeeded = 0;
#endif
    SpuSetKey(0, 0x800000);
    if (g_SetupBlock.mode == 0) {
#ifdef RACE_OPENING
        head = (u32 *)state->unkC[4];
        s_comb_80091424((u8 *)head);
#endif
        state->unk8 = 0;
    }
    Screen_SetSize(320, 240);
    RACE_RUN = (ShBlock3BF4 *)state->unk4;
#ifdef OVL_FREE
    if (state->unkC[8] == 1 || state->unkC[8] < 0) {
        demo = state->unkC[8];
    }
#endif

    /* the race runs with its own music number */
    keep = g_SetupBlock.music;
    switch (g_SetupBlock.mode) {
    case 0:
    case 5:
        g_SetupBlock.music = 14;
        break;
    case 1:
        g_SetupBlock.music = g_RandomTunes[g_SetupBlock.course];
        break;
    case 2:
    case 3:
    case 4: /* chosen in the menu, 10 = none */
        g_SetupBlock.music = keep != 10 ? g_RandomTunes[keep] : 0;
        break;
    case 7:
        g_SetupBlock.music = 15;
        break;
    case 8:
        g_SetupBlock.music = 20;
        break;
    default:
        g_SetupBlock.music = 0;
        break;
    }
#ifdef OVL_FREE
    if (state->unkC[8] < 0) {
        g_SetupBlock.music = g_RandomTunes[g_SetupBlock.course];
    }
#endif
    end = s_bp_80061FB0(state, demo);
    g_SetupBlock.music = keep;
#ifdef OVL_FREE
    if (demo == 1 || demo < 0) {
        g_SetupBlock.sel[0].v[0] = 0;
        g_SetupBlock.sel[0].v[1] = 0;
        g_SetupBlock.sel[0].v[4] = 0;
        g_SetupBlock.course = 0;
    }
#endif

    if (end < 2 || end > 5) {
        Link_Close();
        State_GoMainMenu(state, 1);
    } else if (end == 5) {
#ifdef OVL_SBC2
        State_GoEnding(state, D_8009B7D4);
        return 6;
#endif
    } else if (g_SetupBlock.mode == 0) {
        g_SetupBlock.mode = 1;
        Sound_PlayEffectOn(0xDC9, 0x800000, 12, 0xC0);
        if (head != 0) { /* the original always does this, also without a block */
            func_8001EC78(head[3]);
            DrawSync(0);
            func_8001EC78(head[4]);
            DrawSync(0);
        }
        s_comb_8005AEA4((u32 *)state);
        return State_GoRace(state, 2);
    } else if (g_SetupBlock.mode == 1) {
        Sound_PlayEffectOn(0xDC9, 0x800000, 12, 0xC0);
        g_SetupBlock.mode = 0;
        g_SetupBlock.stage++;
        if (end == 2) {
            s_comb_8005AEA4((u32 *)state);
            ret = State_GoRace(state, 1);
            state->unk8 = 0;
            return ret;
        }
        State_GoRaceMenu(state, end == 4);
        return 6;
    } else {
        State_GoRaceMenu(state, 0);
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

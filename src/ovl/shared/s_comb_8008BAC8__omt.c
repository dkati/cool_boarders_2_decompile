/* for: hp omt */
typedef struct {
    u32 value;
    u8 name[4];
    u8 board;
    u8 kind;
    u8 pad[2];
} S8008BAC8_HE;                /* one ranking entry (12 bytes) */
extern s32 D_80047D14;         /* save data changed */
extern s32 func_8001DAD4();
extern s32 func_8001E968(char *name, void **out, s32 high);
extern s32 func_8001F378(void *ptr);
extern void func_80015E18();
extern void func_80017074();
extern void func_8001728C();
extern void s_comb_8008C29C();
extern s32 s_hp_8008A054();
#ifdef OVL_HP
extern u8 D_80057F1C[];        /* the ranking, best trick and its name */
extern u16 D_80057100;         /* unlocked extras */
extern char D_800931D8[];      /* name-entry screen file */
extern void s_hp_8008836C();
#define NAME_FILE D_800931D8
#else
extern u8 D_800579D4[];        /* 0x68 bytes per course */
extern char D_80093538[];
extern s32 s_omt_80085F24();
#define NAME_FILE D_80093538
#endif

#ifdef NON_MATCHING
/* HP and OMT: end of a run. Put the score into the ranking (OMT has one per
   course), ask for the name if it got a place, then show the menu and return
   its choice. The two lines of the best trick's name are kept for a new best
   trick (HP) or a new first place (OMT). HP: 0x178 points unlock an extra.
   HP never writes the new best trick's points back, as in the original. */
#ifdef OVL_HP
s32 s_comb_8008BAC8(s32 board, s32 kind, u32 v, u32 trick, u8 *name0, u8 *name1) {
    u8 *rec = (u8 *)&D_80057F1C;
    u8 *keep = rec + 0x28;
#else
s32 s_comb_8008BAC8(s32 who, s32 board, s32 kind, u32 v, u8 *name0, u8 *name1) {
    u8 *rec = D_800579D4 + who * 0x68;
    u8 *keep = rec + 0x24;
#endif
    u8 *names[2];
    void *file;
    S8008BAC8_HE *e;
    s32 rank, i, j, live;

    names[0] = name0;
    names[1] = name1;
    rank = func_8001DAD4(rec, v);
#ifdef OVL_HP
    if (*(u32 *)(rec + 0x24) < trick) {
#else
    if (rank == 0) {
#endif
        for (i = 0; i < 2; i++) {
            live = 1;
            for (j = 0; j < 0x22; j++) {
                if (live) {
                    keep[i * 0x22 + j] = names[i][j];
                    if (names[i][j] == 0) {
                        live = 0;
                    }
                } else {
                    keep[i * 0x22 + j] = 0;
                }
            }
        }
#ifdef OVL_HP
        D_80047D14 = 1;
#endif
    }
    if (rank >= 0) {
        D_80047D14 = 1;
        e = (S8008BAC8_HE *)rec;
        for (i = 2; i > rank; i--) {
            e[i] = e[i - 1];
        }
        e += rank;
        e->value = v;
        *(u32 *)e->name = 0x40404040;
        e->board = board;
        e->kind = kind;
        func_8001E968(NAME_FILE, &file, 0);
        func_80017074(0x12, 2);
#ifdef OVL_HP
        func_80015E18(0x20000, 0x3B);
        s_comb_8008C29C(file, e->name, rank);
#else
        func_80015E18(0x20000, 0x2E);
        s_comb_8008C29C(file, e->name, who, rank);
#endif
        func_8001F378(file);
    } else {
        func_80017074(0x12, 2);
#ifdef OVL_HP
        s_hp_8008836C(-1);
#else
        s_omt_80085F24(who, -1);
#endif
    }
#ifdef OVL_HP
    if (v >= 0x178 && !(D_80057100 & 0x20)) {
        D_80057100 |= 0x20;
        D_80047D14 = 1;
    }
    i = s_hp_8008A054(rank, v, name0, name1);
#else
    i = s_hp_8008A054(who, rank, v, name0, name1);
#endif
    func_8001728C();
    return i;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8008BAC8);
#endif
#undef NAME_FILE

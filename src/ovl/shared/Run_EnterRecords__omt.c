/* for: hp omt */
typedef struct {
    u32 value;
    u8 name[4];
    u8 board;
    u8 kind;
    u8 pad[2];
} S8008BAC8_HE;                /* one ranking entry (12 bytes) */
extern s32 g_SaveNeeded;         /* save data changed */
extern s32 Records_FindPointsPlace();
extern s32 File_Load(char *name, void **out, s32 high);
extern s32 Heap_Free(void *ptr);
extern void Sound_PlayPhraseOn();
extern void Music_Play();
extern void Music_Stop();
extern void RunName_Enter();
extern s32 AfterRun_Menu2();
#ifdef OVL_HP
extern u8 g_HalfPipeRecords[];        /* the ranking, best trick and its name */
extern u16 g_SetupRidersOpen;         /* unlocked extras */
extern char g_PipeNameEntryFile[];
extern void Ranking_Run();
#define NAME_FILE g_PipeNameEntryFile
#else
extern u8 g_BigAirRecordsByCourse[];        /* 0x68 bytes per course */
extern char g_BigAirNameEntryFile[];
extern s32 BigAirRecords_Run();
#define NAME_FILE g_BigAirNameEntryFile
#endif

#ifdef NON_MATCHING
/* HP and OMT: end of a run. Put the score into the ranking (OMT has one per
   course), ask for the name if it got a place, then show the menu and return
   its choice. The two lines of the best trick's name are kept for a new best
   trick (HP) or a new first place (OMT). HP: 0x178 points unlock an extra.
   HP never writes the new best trick's points back, as in the original. */
#ifdef OVL_HP
s32 Run_EnterRecords(s32 board, s32 kind, u32 v, u32 trick, u8 *name0, u8 *name1) {
    u8 *rec = (u8 *)&g_HalfPipeRecords;
    u8 *keep = rec + 0x28;
#else
s32 Run_EnterRecords(s32 who, s32 board, s32 kind, u32 v, u8 *name0, u8 *name1) {
    u8 *rec = g_BigAirRecordsByCourse + who * 0x68;
    u8 *keep = rec + 0x24;
#endif
    u8 *names[2];
    void *file;
    S8008BAC8_HE *e;
    s32 rank, i, j, live;

    names[0] = name0;
    names[1] = name1;
    rank = Records_FindPointsPlace(rec, v);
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
        g_SaveNeeded = 1;
#endif
    }
    if (rank >= 0) {
        g_SaveNeeded = 1;
        e = (S8008BAC8_HE *)rec;
        for (i = 2; i > rank; i--) {
            e[i] = e[i - 1];
        }
        e += rank;
        e->value = v;
        *(u32 *)e->name = 0x40404040;
        e->board = board;
        e->kind = kind;
        File_Load(NAME_FILE, &file, 0);
        Music_Play(0x12, 2);
#ifdef OVL_HP
        Sound_PlayPhraseOn(0x20000, 0x3B);
        RunName_Enter(file, e->name, rank);
#else
        Sound_PlayPhraseOn(0x20000, 0x2E);
        RunName_Enter(file, e->name, who, rank);
#endif
        Heap_Free(file);
    } else {
        Music_Play(0x12, 2);
#ifdef OVL_HP
        Ranking_Run(-1);
#else
        BigAirRecords_Run(who, -1);
#endif
    }
#ifdef OVL_HP
    if (v >= 0x178 && !(g_SetupRidersOpen & 0x20)) {
        g_SetupRidersOpen |= 0x20;
        g_SaveNeeded = 1;
    }
    i = AfterRun_Menu2(rank, v, name0, name1);
#else
    i = AfterRun_Menu2(who, rank, v, name0, name1);
#endif
    Music_Stop();
    return i;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Run_EnterRecords);
#endif
#undef NAME_FILE

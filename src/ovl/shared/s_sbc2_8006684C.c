typedef struct {
    s16 v[4];
} S8006684C_A;
typedef struct {
    s16 v[16];
} S8006684C_B;
extern S8006684C_A sd_sbc2_8008D7D0;
extern S8006684C_B sd_sbc2_8008D7D8;
extern void RaceSound_LoadFiles();
extern void SoundQueue_Clear();

/* Set up from the course's entry in two small tables */
void s_sbc2_8006684C(void) {
    S8006684C_A a = sd_sbc2_8008D7D0;
    S8006684C_B b = sd_sbc2_8008D7D8;

    RaceSound_LoadFiles(b.v[sd_comb_800A5D5C->unk14], a.v[sd_comb_800A5D5C->unk0]);
    SoundQueue_Clear();
}

typedef struct {
    u8 unk0;
    u8 pad1[0x21];
    u8 unk22;
    u8 pad23[0x21];
} S8005FBB0_S; /* 0x44 */
typedef struct {
    s16 unk0;
    s16 unk2[2];
    S8005FBB0_S s[2];
    s16 unk8E;
    s32 unk90;
    s16 unk94[10];
} S8005FBB0_E; /* 0xA8 */
typedef struct {
    s32 unk0, unk4;
    s32 pad8;
    S8005FBB0_E e[8];
} S8005FBB0;
extern S8005FBB0 *sd_sbc1_80090BFC;

/* Clear the 8 entries of the table at sd_sbc1_80090BFC */
void s_sbc1_8005FBB0(void) {
    s32 i;
    s32 j;

    sd_sbc1_80090BFC->unk0 = 0;
    sd_sbc1_80090BFC->unk4 = 0;
    for (i = 0; i < 8; i++) {
        sd_sbc1_80090BFC->e[i].unk0 = 0;
        for (j = 0; j < 2; j++) {
            sd_sbc1_80090BFC->e[i].unk2[j] = -1;
            sd_sbc1_80090BFC->e[i].s[j].unk0 = 0;
            sd_sbc1_80090BFC->e[i].s[j].unk22 = 0;
        }
        sd_sbc1_80090BFC->e[i].unk8E = 0;
        sd_sbc1_80090BFC->e[i].unk90 = 0;
        for (j = 9; j >= 0; j--) {
            sd_sbc1_80090BFC->e[i].unk94[j] = -1;
        }
    }
}

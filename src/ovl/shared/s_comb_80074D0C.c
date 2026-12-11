typedef struct {
    u8 b[0x2B8];
} S80074D0C_A;
typedef struct {
    u8 b[0xC];
} S80074D0C_B;
extern S80074D0C_A sd_comb_8009A910[];
extern S80074D0C_B sd_comb_8009C440[];
extern S80074D0C_A *sd_comb_800A4CB0;
extern S80074D0C_B *sd_comb_800A5AE0;

void s_comb_80074D0C(s32 i) {
    sd_comb_800A4CB0 = &sd_comb_8009A910[i];
    sd_comb_800A5AE0 = &sd_comb_8009C440[i];
}

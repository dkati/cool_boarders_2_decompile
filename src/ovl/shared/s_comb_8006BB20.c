typedef struct {
    s32 unk0;
    u8 *unk4;
} S8006BB20;
extern s32 D_80058ACC;
extern s32 s_comb_8007AC70(u8 *, s32, s32, s32);

void s_comb_8006BB20(S8006BB20 *a, s32 arg1, s32 arg2) {
    D_80058ACC = s_comb_8007AC70(a->unk4 + 0xC, D_80058ACC, arg1, arg2);
}

extern u32 *s_comb_8007B3A8(u8 *, u32 *, s32 *, s32);

void s_comb_8006BC98(S8006BB20 *a, s32 *arg1, s32 arg2) {
    D_80058ACC = s_comb_8007B3A8(a->unk4 + 0xC, D_80058ACC, arg1, arg2);
}

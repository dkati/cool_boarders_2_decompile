/* Same as s_comb_80061A64 (a second copy in the original) */
void s_comb_80061AB0(S80061A64_A *a, s32 *v) {
    S80061A64_B *b = a->unk6D8;

    b->unk4C = v[0] - a->unk2C;
    b->unk50 = v[1] - a->unk30 - a->unk6D8->unk84;
    {
        s32 z = v[2] - a->unk34;
        b->unk7C = 0;
        b->unk34 = 0;
        b->unk54 = z;
    }
}

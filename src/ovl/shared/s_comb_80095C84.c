/* Add entry i's primitive to the OT entry */
void s_comb_80095C84(u32 *ot, s32 i) {
    *(ShPrim3 *)D_80058ACC = sd_comb_800A5B38[i].prim;
    addPrim(ot, D_80058ACC);
    D_80058ACC += 3;
}

/* Add entry i's primitive to the OT entry */
void s_comb_80095C84(u32 *ot, s32 i) {
    *(ShPrim3 *)g_NextPrim = sd_comb_800A5B38[i].prim;
    addPrim(ot, g_NextPrim);
    g_NextPrim += 3;
}

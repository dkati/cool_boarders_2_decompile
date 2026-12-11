/* Copy a 3-word primitive into the packet buffer and add it to the OT entry */
void s_comb_80096D78(u32 *ot, ShPrim3 *prim) {
    *(ShPrim3 *)D_80058ACC = *prim;
    addPrim(ot, D_80058ACC);
    D_80058ACC += 3;
}

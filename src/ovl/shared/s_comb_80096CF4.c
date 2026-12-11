/* Copy a 5-word primitive into the packet buffer and add it to the OT entry */
void s_comb_80096CF4(u32 *ot, ShPrim5 *prim) {
    *(ShPrim5 *)D_80058ACC = *prim;
    addPrim(ot, D_80058ACC);
    D_80058ACC += 5;
}

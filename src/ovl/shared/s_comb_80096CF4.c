/* Copy a 5-word primitive into the packet buffer and add it to the OT entry */
void s_comb_80096CF4(u32 *ot, ShPrim5 *prim) {
    *(ShPrim5 *)g_NextPrim = *prim;
    addPrim(ot, g_NextPrim);
    g_NextPrim += 5;
}

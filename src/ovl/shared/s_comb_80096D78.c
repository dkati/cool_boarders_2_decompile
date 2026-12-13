/* Copy a 3-word primitive into the packet buffer and add it to the OT entry */
void s_comb_80096D78(u32 *ot, ShPrim3 *prim) {
    *(ShPrim3 *)g_NextPrim = *prim;
    addPrim(ot, g_NextPrim);
    g_NextPrim += 3;
}

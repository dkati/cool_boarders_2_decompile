/* Copy a 3-word primitive into the packet buffer and add it to the OT entry */
void Draw_AddMode(u32 *ot, ShPrim3 *prim) {
    *(ShPrim3 *)g_NextPrim = *prim;
    addPrim(ot, g_NextPrim);
    g_NextPrim += 3;
}

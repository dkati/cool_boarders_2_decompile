/* Copy a 5-word primitive into the packet buffer and add it to the OT entry */
void Draw_AddSprite(u32 *ot, ShPrim5 *prim) {
    *(ShPrim5 *)g_NextPrim = *prim;
    addPrim(ot, g_NextPrim);
    g_NextPrim += 5;
}

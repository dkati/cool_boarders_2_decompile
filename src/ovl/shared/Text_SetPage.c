/* Add entry i's primitive to the OT entry */
void Text_SetPage(u32 *ot, s32 i) {
    *(ShPrim3 *)g_NextPrim = g_Fonts[i].prim;
    addPrim(ot, g_NextPrim);
    g_NextPrim += 3;
}

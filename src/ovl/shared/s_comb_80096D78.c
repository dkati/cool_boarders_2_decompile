typedef struct {
    u32 w[3];
} Prim3;

/* Copy a 3-word primitive into the packet buffer and add it to the OT entry */
void s_comb_80096D78(u32 *ot, Prim3 *prim) {
    *(Prim3 *)D_80058ACC = *prim;
    addPrim(ot, D_80058ACC);
    D_80058ACC += 3;
}

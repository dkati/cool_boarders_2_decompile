
/* Rotate v0 into v1 by the angle g_WorldTurn (matrix cached) */
void s_comb_80096580(SVECTOR *v0, SVECTOR *v1) {
    if (g_MatrixTurn.vx != g_WorldTurn.vx || g_MatrixTurn.vy != g_WorldTurn.vy ||
        g_MatrixTurn.vz != g_WorldTurn.vz) {
        g_MatrixTurn = g_WorldTurn;
        g_WorldMatrix = g_IdentityMatrix;
        RotMatrix(&g_WorldTurn, &g_WorldMatrix);
    }
    PushMatrix();
    ApplyMatrixSV(&g_WorldMatrix, v0, v1);
    PopMatrix();
}

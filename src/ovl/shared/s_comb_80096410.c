/* Rotate v0 into v1 by the inverse world rotation (matrix cached) */
void s_comb_80096410(SVECTOR *v0, SVECTOR *v1) {
    if (g_MatrixTurn.vx != g_WorldTurn.vx || g_MatrixTurn.vy != g_WorldTurn.vy ||
        g_MatrixTurn.vz != g_WorldTurn.vz) {
        g_WorldInverse = g_IdentityMatrix;
        g_MatrixTurn.vx = -g_WorldTurn.vx;
        g_MatrixTurn.vy = -g_WorldTurn.vy;
        g_MatrixTurn.vz = -g_WorldTurn.vz;
        RotMatrix(&g_MatrixTurn, &g_WorldInverse);
        g_MatrixTurn = g_WorldTurn;
    }
    PushMatrix();
    ApplyMatrixSV(&g_WorldInverse, v0, v1);
    PopMatrix();
}

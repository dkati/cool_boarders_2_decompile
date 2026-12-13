/* Set the world rotation (each angle wrapped to -2048..2047) */
void s_comb_800966A8(SVECTOR *r) {
    g_WorldTurn.vx = 0;
    g_WorldTurn.vy = 0;
    g_WorldTurn.vz = 0;
    g_MatrixTurn = g_WorldTurn;
    g_WorldMatrix = g_IdentityMatrix;
    g_WorldInverse = g_IdentityMatrix;
    g_WorldTurn = *r;
    g_WorldTurn.vx = (g_WorldTurn.vx << 20) >> 20;
    g_WorldTurn.vy = (g_WorldTurn.vy << 20) >> 20;
    g_WorldTurn.vz = (g_WorldTurn.vz << 20) >> 20;
}

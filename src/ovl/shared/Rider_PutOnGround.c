extern s32 Ground_Find();

#ifdef NON_MATCHING
/* Put the object on the ground near triangle idx, moved by (dx, dy, dz).
   -1 if ground was found, else 0. */
s32 Rider_PutOnGround(Rider *o, s32 idx, s32 dx, s32 dy, s32 dz) {
    CoursePiece *t = &g_CoursePieces[idx];
    RiderStep q;
    VECTOR v;
    VECTOR p;
    s32 r = 0;
    s32 res;

    memset(&v, 0, sizeof(v));
    v.vx = t->pos[0] + (s16)dx;
    v.vy = t->pos[1] + (s16)dy;
    v.vz = t->pos[2] + (s16)dz;
    p = v;
    q.pos[1] = 0x800;
    q.piece = -1;
    q.keys = 0;
    q.pos[0] = 0;
    q.pos[2] = 0;
    q.air = 2;
    q.height = 0;
    q.slope = 0;
    q.unk54 = 0;
    q.unk50 = 0;
    res = Ground_Find(&p, idx, &q, 0);
    if (q.piece >= 0) {
        o->now = q;
        o->now.piece = o->now.piece;
        o->piece = &g_CoursePieces[o->now.piece];
        *(u16 *)&o->pieceTurn[0] = o->piece->next[0];
        *(u16 *)&o->pieceTurn[1] = o->piece->next[1];
        *(u16 *)&o->pieceTurn[2] = o->piece->next[2];
        o->piecePos[0] = o->piece->pos[0];
        o->piecePos[1] = o->piece->pos[1];
        r = -1;
        o->piecePos[2] = o->piece->pos[2];
        o->now.pos[1] = res;
        o->now.air = 0;
    }
    return r;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_PutOnGround);
#endif

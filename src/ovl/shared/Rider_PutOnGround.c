typedef struct {
    s32 unk0, unk4, unk8;
    u16 unkC, unkE, unk10;
} S80069ACC_T; /* 0x38, ground triangle */
extern u8 *g_CoursePieces;
extern s32 Ground_Find();

#ifdef NON_MATCHING
/* Put the object on the ground near triangle idx, moved by (dx, dy, dz).
   -1 if ground was found, else 0. */
s32 Rider_PutOnGround(Rider *o, s32 idx, s32 dx, s32 dy, s32 dz) {
    S80069ACC_T *t = (S80069ACC_T *)(g_CoursePieces + idx * 0x38);
    RiderStep q;
    VECTOR v;
    VECTOR p;
    s32 r = 0;
    s32 res;

    memset(&v, 0, sizeof(v));
    v.vx = t->unk0 + (s16)dx;
    v.vy = t->unk4 + (s16)dy;
    v.vz = t->unk8 + (s16)dz;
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
        o->piece = (g_CoursePieces + o->now.piece * 0x38);
        *(u16 *)&o->pieceTurn[0] = ((S80069ACC_T *)o->piece)->unkC;
        *(u16 *)&o->pieceTurn[1] = ((S80069ACC_T *)o->piece)->unkE;
        *(u16 *)&o->pieceTurn[2] = ((S80069ACC_T *)o->piece)->unk10;
        o->piecePos[0] = ((S80069ACC_T *)o->piece)->unk0;
        o->piecePos[1] = ((S80069ACC_T *)o->piece)->unk4;
        r = -1;
        o->piecePos[2] = ((S80069ACC_T *)o->piece)->unk8;
        o->now.pos[1] = res;
        o->now.air = 0;
    }
    return r;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_PutOnGround);
#endif

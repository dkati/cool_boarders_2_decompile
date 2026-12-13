typedef struct {
    s32 unk0, unk4, unk8;
    u16 unkC, unkE, unk10;
} S8006FAAC_T; /* 0x38 */
extern u8 *g_CoursePieces;
extern s32 Ground_Find();

#ifdef NON_MATCHING
/* Find what lies under the object. -1 if found, else 0. */
s32 Rider_FindGround(Rider *o) {
    RiderStep q;
    s32 r;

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
    Ground_Find(o->last.pos, o->last.piece, &q, 0);
    if (q.piece >= 0) {
        o->now.piece = q.piece;
        o->piece = (g_CoursePieces + q.piece * 0x38);
        *(u16 *)&o->pieceTurn[0] = ((S8006FAAC_T *)o->piece)->unkC;
        *(u16 *)&o->pieceTurn[1] = ((S8006FAAC_T *)o->piece)->unkE;
        *(u16 *)&o->pieceTurn[2] = ((S8006FAAC_T *)o->piece)->unk10;
        o->piecePos[0] = ((S8006FAAC_T *)o->piece)->unk0;
        o->piecePos[1] = ((S8006FAAC_T *)o->piece)->unk4;
        o->piecePos[2] = ((S8006FAAC_T *)o->piece)->unk8;
        r = -1;
    } else {
        r = 0;
    }
    return r;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_FindGround);
#endif

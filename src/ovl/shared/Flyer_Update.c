extern s32 g_DepthShift;
extern s32 g_ScratchUsed;
extern void Flyer_Draw();

/* The object that flies past on courses 3 and 4: it starts when the rider
   reaches a certain piece */
void Flyer_Update(ShWidget *w, Rider *rider) {
    s32 n = 0;
    s32 t = -1;
    s32 f = 0;
    s32 k = g_DepthShift + 3;
    u8 *pos = (u8 *)rider->now.pos;
    s32 at = rider->now.piece;

    switch (g_Race->course) {
    case 3:
        if (at >= 0x63 && at < 0x6F) {
            t = 0;
        } else {
            n = 8;
            if (at < 0x94) {
                break;
            }
            t = 1;
        }
        f = -1;
        n = 8;
        break;
    case 4:
        if (at == 0x53) {
            t = 0;
            f = -1;
            n = 0x30;
        }
        break;
    }
    if (g_Race->mode == 1 || g_Race->mode == 2) {
        if (t >= 0) {
            w->unk4 += n * 4;
            Flyer_Draw(w, t, (f << 16) >> 31, *(s16 *)&g_Mirrored, pos, k,
                            (u8 *)0x1F800000 + g_ScratchUsed * 4);
            w->unk4 -= n * 4;
        }
    }
}

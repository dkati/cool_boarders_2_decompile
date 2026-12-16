#ifdef NON_MATCHING
/* Draw picture t centred on (x, y), scaled (4096 = 1) and turned by ang */
void *Draw_TurnedCell(u32 *ot, POLY_FT4 *p, s32 x, s32 y, TexCell *t, s32 scale, s32 ang) {
    s32 l = (s16)-t->w / 2, r = (t->w + 1) / 2;
    s32 u = (s16)-t->h / 2, d = (t->h + 1) / 2;
    s32 s, c;

    setPolyFT4(p);
    if (ang != 0) {
        s = rsin(ang);
        c = rcos(ang);
        p->x0 = (((c * l - s * u) >> 12) * scale >> 12) + x;
        p->y0 = (((s * l + c * u) >> 12) * scale >> 12) + y;
        p->x1 = (((c * r - s * u) >> 12) * scale >> 12) + x;
        p->y1 = (((s * r + c * u) >> 12) * scale >> 12) + y;
        p->x2 = (((c * l - s * d) >> 12) * scale >> 12) + x;
        p->y2 = (((s * l + c * d) >> 12) * scale >> 12) + y;
        p->x3 = (((c * r - s * d) >> 12) * scale >> 12) + x;
        p->y3 = (((s * r + c * d) >> 12) * scale >> 12) + y;
    } else {
        p->x0 = p->x2 = (l * scale >> 12) + x;
        p->x1 = p->x3 = (r * scale >> 12) + x;
        p->y0 = p->y1 = (u * scale >> 12) + y;
        p->y2 = p->y3 = (d * scale >> 12) + y;
    }
    p->u0 = p->u2 = t->u;
    p->u1 = p->u3 = t->u + t->w;
    p->v0 = p->v1 = t->v;
    p->v2 = p->v3 = t->v + t->h;
    if (scale > 0x1000) {
        p->u1--;
        p->u3--;
        p->v2--;
        p->v3--;
    }
#ifdef PORT
    if (t->v + t->h > 0xFF) { /* to the bottom of the page: one byte, 256 would be 0 (the trick contest's words,
                                 trick_contest.h; no picture of the game's own goes there) */
        p->v2 = p->v3 = 0xFF;
    }
#endif
    p->r0 = p->g0 = p->b0 = 0x80;
    p->tpage = t->tpage;
    p->clut = t->clut;
    addPrim(ot, p);
    return p + 1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Draw_TurnedCell);
#endif

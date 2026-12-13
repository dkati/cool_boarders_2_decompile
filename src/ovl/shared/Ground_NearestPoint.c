extern s32 g_CoursePieces;

#ifdef NON_MATCHING
/* The point of q's triangle's plane that is nearest to q's place */
void Ground_NearestPoint(u8 *q, VECTOR *out) {
    s32 *part = (s32 *)(g_CoursePieces + *(s16 *)(q + 0x14) * 0x38);
    s32 *p = (s32 *)(q + 4);
    SVECTOR *v = (SVECTOR *)(q + 0x1C);
    s32 *n = (s32 *)(q + 0x3C);
    u32 len = (s16)n[0] * (s16)n[0] + (s16)n[1] * (s16)n[1] + (s16)n[2] * (s16)n[2];
    s32 d = n[0] * (v->vx - (p[0] - part[0])) + n[1] * (v->vy - (p[1] - part[1]))
            + n[2] * (v->vz - (p[2] - part[2]));
    s32 sh = 0;

    /* fewer digits, so that the products below fit */
    if (len >= 0x10) {
        sh = (d < 0 ? -d : d) > 0x1000 && len > 0x1000 ? 8 : 4;
    }
    d >>= sh;
    len >>= sh;
    out->vx = p[0] + n[0] * d / (s32)len;
    out->vy = p[1] + n[1] * d / (s32)len;
    out->vz = p[2] + n[2] * d / (s32)len;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Ground_NearestPoint);
#endif

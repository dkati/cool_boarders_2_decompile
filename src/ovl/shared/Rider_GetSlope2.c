/* for: bp hp omt sbc1 sbc2 tm */

#ifdef NON_MATCHING
/* Average slope ahead and to the side over the last 16 frames, packed as
   two 12-bit angles (ahead in the upper half) */
s32 Rider_GetSlope2(Rider *p) {
    s32 i = p->frames % 16;
    u8 *q;
    s32 ang;
    s32 *h1;
    s32 *h2;
    s16 s1;
    s16 s2;
    s32 sum1;
    s32 sum2;
    s32 j;

    if (p->slide.slope == 0) {
        q = &p->now;
    } else {
        q = &p->slide;
    }
    ang = p->turn.vy << 20 >> 20;
    h1 = (s32 *)((u8 *)p->camera + 0x88);
    h2 = (s32 *)((u8 *)p->camera + 0xC8);
    s1 = Ground_SlopeTowards((struct S800702F4 *)q, ang);
    s2 = Ground_SlopeTowards((struct S800702F4 *)q, (ang - 0x400) << 20 >> 20);
    if (*(s16 *)(q + 0x16) == 0) {
        h1[i] = s1;
        h2[i] = s2;
    } else {
        h2[i] = 0;
    }
    sum1 = 0;
    sum2 = 0;
    for (j = 0; j < 16; j++) {
        sum1 += h1[j];
        sum2 += h2[j];
    }
    return (((sum1 / 16) << 20) >> 4) | (((sum2 / 16) << 20 >> 20) & 0xFFFF);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_GetSlope2);
#endif

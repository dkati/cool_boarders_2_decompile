extern s16 sd_comb_800993D4[2][4][3]; /* corners of two kinds of side */
extern s16 sd_comb_80099404[2][4][3]; /* their normals */

#ifdef NON_MATCHING
/* Swap two vectors, turning their x round */
static void s_comb_8007FAB8_swap(SVECTOR *a, SVECTOR *b) {
    s16 x = -a->vx, y = a->vy, z = a->vz;

    a->vx = -b->vx;
    a->vy = b->vy;
    a->vz = b->vz;
    b->vx = x;
    b->vy = y;
    b->vz = z;
}

/* Set up the sign drawn by s_comb_8007F2D4, mirrored if asked to */
void s_comb_8007FAB8(s16 mirror) {
    S8007F2D4 *q;
    s32 i, j;
    s16 *s;

    sd_comb_800A4DF0[0].speed = 4;
    sd_comb_800A4DF0[1].speed = 4;
    sd_comb_800A4DF0[2].speed = 2;
    sd_comb_800A4DF0[3].speed = 2;
    for (i = 0, q = sd_comb_800A4DF0; i < 4; i++, q++) {
        q->scroll = 0x80;
        for (j = 0; j < 4; j++) {
            s = sd_comb_800993D4[i % 2][j];
            q->v[j].vx = s[0];
            q->v[j].vy = s[1];
            q->v[j].vz = s[2];
            s = sd_comb_80099404[i % 2][j];
            q->n[j].vx = s[0];
            q->n[j].vy = s[1];
            q->n[j].vz = s[2];
        }
        if (mirror != 0) {
            s_comb_8007FAB8_swap(&q->v[0], &q->v[1]);
            s_comb_8007FAB8_swap(&q->v[2], &q->v[3]);
            s_comb_8007FAB8_swap(&q->n[0], &q->n[1]);
            s_comb_8007FAB8_swap(&q->n[2], &q->n[3]);
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, s_comb_8007FAB8);
#endif

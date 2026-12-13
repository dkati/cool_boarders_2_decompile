/* for: comb free vs */
typedef struct {
    s32 v[4];
} S80075070_V;
extern void Camera_SetView();
extern void Rider_Cry();

#ifdef OVL_VS
#define FALL_SOUND 0xE
#else
#define FALL_SOUND 0x1C
#endif

#ifdef NON_MATCHING
/* The rider falls: remember where (v) and when (t) */
void Rider_LeaveCourse(Rider *p, s32 t, S80075070_V *v) {
    Camera *s = p->camera;
    u8 snd = p->sound;
    s8 quiet = p->who;
    u8 ch = p->start->who;

    if (s->view != 3) {
        if (s->lastView == 1 || s->lastView == 5) {
            s->view = 3;
        } else {
            Camera_SetView(p, 3);
            s->piece = p->now.piece;
        }
        p->gonePiece = p->now.piece;
        *(S80075070_V *)p->gonePos = *v;
        p->velocity[0] >>= 1;
        p->tilt = 0;
        p->outLeft = t;
        p->unk7C2 = 0;
        p->velocity[2] >>= 1;
        if (p->countFalls != 0) {
            p->record.falls++;
        }
        if (quiet == 0 && snd != 0) {
            Rider_Cry(FALL_SOUND, ch);
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_LeaveCourse);
#endif
#undef FALL_SOUND

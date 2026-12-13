/* for: comb free vs */
typedef struct {
    s16 unk0, unk2;
    u8 pad4[0x1A0];
    s32 unk1A4;
} S80075070_S;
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
    S80075070_S *s = (S80075070_S *)p->camera;
    u8 snd = p->sound;
    s8 quiet = *((s8 *)&p->who);
    u8 ch = ((u8 *)p->start)[3];

    if (s->unk0 != 3) {
        if (s->unk2 == 1 || s->unk2 == 5) {
            s->unk0 = 3;
        } else {
            Camera_SetView(p, 3);
            s->unk1A4 = p->now.piece;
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

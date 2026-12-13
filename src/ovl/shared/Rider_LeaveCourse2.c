/* for: bp hp omt sbc1 sbc2 tm */
typedef struct {
    s16 unk0, unk2;
    u8 pad4[0x1A0];
    s32 unk1A4;
} S800739F0_S;
typedef struct {
    s32 v[4];
} S800739F0_V;
extern void Camera_SetView();
extern void Rider_Cry2();
extern void Rider_Cry();
#ifdef OVL_BP
#define FALL_SOUND(ch) Rider_Cry(0x1C, ch)
#elif defined(OVL_HP)
#define FALL_SOUND(ch) Rider_Cry(-9, ch)
#elif defined(OVL_SBC2)
#define FALL_SOUND(ch) Rider_Cry2(0x26, ch)
#else
#define FALL_SOUND(ch) Rider_Cry2(-7, ch)
#endif

#ifdef NON_MATCHING
/* The rider falls: remember where (v) and when (t) */
void Rider_LeaveCourse2(Rider *p, s32 t, S800739F0_V *v) {
    S800739F0_S *s = (S800739F0_S *)p->camera;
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
        *(S800739F0_V *)p->gonePos = *v;
        p->velocity[0] >>= 1;
        p->tilt = 0;
        p->outLeft = t;
        p->unk7C2 = 0;
        p->velocity[2] >>= 1;
        if (p->countFalls != 0) {
            p->record.falls++;
        }
        if (quiet == 0 && snd != 0) {
            FALL_SOUND(ch);
        }
    }
}
#undef FALL_SOUND
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_LeaveCourse2);
#endif

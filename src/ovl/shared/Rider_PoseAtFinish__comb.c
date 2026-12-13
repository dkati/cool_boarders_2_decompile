/* for: comb vs */
extern void Rider_SetPose();
extern void Rider_UpdateBoardSound();
extern void Rider_Cry(s32 id, s32 who);
extern void Race_MeasureSpeeds();
extern void Race_StartFrame();
extern void Race_DrawFrame();
extern u32 RacePads_Read(void);
extern s32 RacePads_Swap(u32 pad);
extern s32 Rider_Move();
extern void Speaker_Say();
extern void Sound_PlayEffectOn();
extern void Sound_SetVoiceVolume();
extern int rand();

#ifdef NON_MATCHING
/* After the finish of a race of two: each rider rides on for 30 frames on the ground, then poses as
   his place deserves, until the panel of the match is through (START ends it early) */
s32 Rider_PoseAtFinish(Rider *r, Rider *r2) {
    EndPose pose[RIDERS];
    s32 left[RIDERS];      /* frames he still rides */
    s32 volume = 0x80;
    s32 effect = 0xD;
    s32 time = 0;
    s32 tune, i;
    u32 pad[2], before[2];

    for (i = 0; i < RIDERS; i++) {
        Rider *o = g_Riders[i];
        s32 place = o->start->place;

        o->countFalls = 0;
        o->bigWord = 0;
        pose[i].anim[0] = place == 1 ? 0x5A : 0x5E;
        pose[i].anim[1] = pose[i].anim[0] + 1;
        pose[i].which = 0;
        pose[i].step = 1;
        pose[i].base = 0;
        o->bigWordKind = place == 1 ? 9 : 10;
        if (i == 0) {
            rand(); /* keeps the row of random numbers as it was */
            if (place != 1 && place != 2) {
                effect = 0xE;
            }
        }
        o->velocity[0] /= 2;
        o->velocity[2] /= 2;
        left[i] = 30;
    }
    rand();
#ifdef OVL_VS
    tune = 7;
#else
    tune = 0x15;
    if (r->place > r2->place) {
        rand();
        tune = 0x17;
    }
#endif
    if (r->place == r2->place) {
#ifdef OVL_VS
        tune = 8;
#else
        tune = 0x16;
#endif
        r->bigWordKind = 11;
        r2->bigWordKind = 11;
    }
    Sound_PlayEffectOn(0x5CE, 0x100000, effect, volume);
    Speaker_Say(tune);
    r->crouched = 0;
    r->jumping = 0;
    pad[0] = 0;
    pad[1] = 0;

    for (;; time++) {
        Race_StartFrame();
        before[0] = pad[0];
        before[1] = pad[1];
        pad[0] = RacePads_Read();
        pad[1] = RacePads_Swap(pad[0]);
        for (i = 0; i < RIDERS; i++) {
            Rider *o = g_Riders[i];
            EndPose *p = &pose[i];

            if (left[i] != 0) {
                u32 keys = g_Buttons[6];

                if (o->now.air == 0) {
                    left[i]--;
                    keys |= g_Buttons[2];
                }
                pad[i] = keys;
                o->now.keys = keys;
                Rider_Move(o, 0, 0);
            } else {
                if (o->figure.pose == p->anim[0] && o->figure.framesLeft == -1) {
                    p->which = 1;
                    p->step = 2;
                }
                Rider_SetPose(o, p->anim[p->which], p->step, 0);
            }
        }
        Race_MeasureSpeeds(2, -1);
        Rider_UpdateBoardSound(r, r->moved);
        Race_DrawFrame(5, 5, -1);
        if ((((pad[0] ^ before[0]) & pad[0]) | ((pad[1] ^ before[1]) & pad[1])) & g_Buttons[15]) {
            if (left[0] == 0 && left[1] == 0 && time < 180) {
                time = 180;
            }
        }
        if (time == 180) {
            r->resultSign = 0;
        }
        if (r->resultSign == -2) {
            break;
        }
        volume--;
        Sound_SetVoiceVolume(0x100000, volume > 0 ? volume : 0);
    }
    SpuSetKey(0, 0x100000);
    return -1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_PoseAtFinish);
#endif

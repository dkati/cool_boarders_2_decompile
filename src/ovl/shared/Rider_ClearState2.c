/* for: bp hp omt sbc1 sbc2 tm */

#ifdef NON_MATCHING
/* Reset the rider's state at the start (facing back if back is set) */
void Rider_ClearState2(Rider *p, s32 back) {
    s32 i;
    s32 j;

    p->turn.vx = 0;
    if (back) {
        p->turn.vy = 0x800;
    } else {
        p->turn.vy = 0;
    }
    p->width = 0x1CC;
    p->backwards = 0xF;
    p->turn.vz = 0;
    p->tilt = 0;
    p->tiltRoll = 0;
    p->tiltYaw = 0;
    p->push[0] = 0;
    p->push[1] = 0;
    p->push[2] = 0;
    p->velocity[0] = 0;
    p->velocity[1] = 0;
    p->velocity[2] = 0;
    p->speed = 0;
    p->fallSpeed = 0;
    p->moved = 0;
    p->spinAngle = 0;
    p->flipAngle = 0;
    p->fallKind = 0;
    p->fall = 0;
    p->lastFall = 0;
    p->flip = 0;
    p->spin = 0;
    p->flips = 0;
    p->halfTurns = 0;
    p->crouched = 0;
    p->trickHeld = 0;
    p->wobble = 0;
    p->wobbleFrom = 0;
    p->spinLeft = -1;
    p->flipLeft = -1;
    p->postWait = 0;
    p->waiting = 1;
    p->pushOff = -1;
    p->bonus = 0;
    p->lastHit = 0;
    p->hit = 0;
    p->slideWait = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            p->winds[i][j].timer = 0;
            p->winds[i][j].dir = 0;
            p->winds[i][j].state = 0;
            p->winds[i][j].boosted = 0;
        }
    }
    p->jumping = 0;
    p->jumpMade = -1;
    p->roll = 0;
    p->leanSide = 0;
    p->rail = 0;
    p->lastRail = 0;
    p->railYaw = 0;
    p->railTilt = 0;
    p->railSide = 0;
    p->railPose = 0;
    *(u8 *)&p->railTable = 0;
    *(u8 *)&p->railPart = 0;
    p->sliding = 0;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Rider_ClearState2);
#endif

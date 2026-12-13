/* An empty jump */
void Trick_Clear(ShTrick *s) {
    s->grabs[0] = 0;
    s->grabs[1] = 0;
    s->hold = 0;
    s->landing = 0;
    s->backside = 0;
    s->alleyoop = 0;
    s->toFakie = 0;
    s->spin = 0;
    s->flip = 0;
    s->both = 0;
    s->length = 0;
    s->total = 0;
    s->takeoff = 0;
    s->grab1 = -1;
    s->grab2 = -1;
    s->halfTurns = 0;
    s->flips = 0;
    s->lip = 0;
    s->woundUp = 0;
    s->made = -1;
    s->fromX = 0;
    s->fromZ = 0;
    s->fakie = 0;
}

/* for: bp comb free hp omt sbc1 sbc2 tm vs */
/* All the points of a jump together */
s32 Trick_AddUp(ShTrick *s) {
    return s->speed + s->fakie + s->backside + s->grabs[0] + s->grabs[1] + s->hold + s->landing +
#ifdef OVL_HP
           s->alleyoop +
#endif
           s->spin + s->flip + s->both + s->length;
}

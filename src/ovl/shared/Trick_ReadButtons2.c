/* for: bp hp omt sbc1 sbc2 tm */
extern s16 g_GrabPairs2[]; /* pairs: finished trick, trick that may still run */

#include "ovl/shared/new_grabs.inc"
#ifdef NON_MATCHING
/* Trick button combos: step each of the 13 command entries (0x48 bytes
   at commands: timer, window, step, length, state, trick id, key list)
   on the newly pressed keys. A finished command returns its trick id and
   resets every other entry not allowed to follow it. */
s16 Trick_ReadButtons2(Rider *r) {
    s32 keep[8];
    s32 cur = r->now.keys;
    s32 pressed;
    s32 done = -(r->now.air == 0);
    s16 hit = 0;
    s32 i, k, n, key, shoulder;
    RiderCommand *e;
#ifdef PORT
    RiderCommand *more = NewGrabs_Commands(r);
    s32 all = more != NULL ? GAME_GRABS + PORT_GRABS : GAME_GRABS;
#endif

    for (i = 3; i >= 0; i--) {
        keep[i] = -1;
    }
    if (done == 0) {
        pressed = (cur ^ r->last.keys) & cur;
#ifdef PORT /* the new grabs come after the game's: one of them wins over the shorter Shifty */
        for (i = 0; i < all; i++) {
            e = i < GAME_GRABS ? &r->commands[i] : &more[i - GAME_GRABS];
#else
        for (i = 0; i < 13; i++) {
            e = &r->commands[i];
#endif
        again:
            key = (u32)e->keys[e->step];
            if (e->step < e->count && (pressed & key)) {
                e->done = 0;
                if (e->step == e->count - 1) {
                    done = -1;
                    n = 1;
                    hit = e->trick;
                    e->complete = -1;
                    keep[0] = hit;
                    for (k = 0; k < 5; k++) {
                        if (hit == g_GrabPairs2[k * 2]) {
                            n++;
                            keep[n - 1] = g_GrabPairs2[k * 2 + 1];
                        }
                    }
                    for (; n < 4; n++) {
                        keep[n] = -1;
                    }
                } else {
                    e->step++;
                    shoulder = g_Buttons[12] | g_Buttons[11] | g_Buttons[13] | g_Buttons[14];
                    if (!(key & shoulder) && ((u32)e->keys[e->step] & shoulder)) {
                        goto again;
                    }
                }
            } else if (e->complete == -1) {
                if ((key & cur) == key) {
                    hit = e->trick;
                    e->done = 0;
                } else {
                    e->done = e->frames + 1;
                }
            } else {
                e->done++;
            }
            if (e->frames < e->done) {
                e->done = 0;
                e->step = 0;
                e->complete = 0;
            }
        }
        if (done == 0) {
            return hit;
        }
    }
#ifdef PORT
    for (i = 0; i < all; i++) {
        e = i < GAME_GRABS ? &r->commands[i] : &more[i - GAME_GRABS];
#else
    for (i = 0; i < 13; i++) {
        e = &r->commands[i];
#endif
        for (k = 0; k < 4; k++) {
            if (e->trick == keep[k]) {
                break;
            }
        }
        if (k >= 4) {
            e->done = 0;
            e->step = 0;
            e->complete = 0;
        }
    }
    return hit;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Trick_ReadButtons2);
#endif

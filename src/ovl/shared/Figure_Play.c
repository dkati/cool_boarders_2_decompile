extern void *Anim_PlayFrame();
extern void *Anim_PlayFrameBack();

#ifdef NON_MATCHING
/* Step the pose animation o. anim picks it (its key lists,
   lengths and first frames); mode 1 plays on, 2 plays in a loop, 3
   plays backwards. `to` > 0 runs ahead to that frame, < 0 plays the rest
   of the frames up to the next one. framesLeft becomes anim while it is
   running, -1 once it is over. */
void Figure_Play(Figure *o, s32 anim, s32 mode, s32 to) {
#ifdef PORT /* the new grabs, after the game's movements (port/new_grabs.c) */
    s32 *made = anim >= PORT_GRAB_MOVE ? port_grab_move(o->lists, anim) : NULL;
    s32 at = anim < PORT_GRAB_MOVE ? anim : 0;
    s32 first = made != NULL ? FROM32(s32 *, made[2])[1] : o->start[at];
    s32 n = made != NULL ? made[1] : o->count[at];
    s32 *keys = made != NULL ? made + 2 : o->lists[at];
#else
    s32 first = o->start[anim];
    s32 n = o->count[anim];
    s32 *keys = o->lists[anim];
#endif
    s32 i = o->frame - first;
    s32 busy = 0;
    s32 end;
    void *k;

    if (anim > 0 && mode != 0) {
        if (anim != o->pose) {
            i = mode == 3 ? n : 0;
        }
        end = i + 1;
        if (mode == 1 || mode == 2) {
            if (mode == 2 && (i < 0 || i >= n)) {
                i = 0;
            }
            if (i >= 0 && i < n) {
                k = FROM32(void *, keys[i]);
                if (to == 0) {
                    end = i + 1;
                }
                if (to > 0) {
                    if (end < to) {
                        end = to;
                    }
                } else if (end > n) {
                    end = n;
                }
                while (i < end) {
                    k = Anim_PlayFrame(i + first, k, o, o->partNumbers, o->model, 2);
                    i++;
                }
            }
            busy = i >= 0 && i < n ? -1 : -2;
        } else if (mode == 3) {
            i--;
            if (i >= 0 && i < n) {
                Anim_PlayFrameBack(i + first, FROM32(void *, keys[i]), o, o->partNumbers, o->model, 2);
            }
            busy = i >= 2 && i < n ? -1 : -2;
        }
        o->frame = i + first;
    }
    o->root->coord.t[1] = o->rootHeight;
    o->play = mode == 0 ? 1 : mode;
    o->framesLeft = busy == -1 ? anim : -1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Figure_Play);
#endif

extern void *Anim_PlayFrame();
extern void *Anim_PlayFrameBack();

#ifdef NON_MATCHING
/* Step the pose animation o. anim picks it (0x1C: key lists, 0x1B4:
   lengths, 0x348: first frames); mode 1 plays on, 2 plays in a loop, 3
   plays backwards. `to` > 0 runs ahead to that frame, < 0 plays the rest
   of the frames up to the next one. 0x4DC becomes anim while it is
   running, -1 once it is over. */
void Figure_Play(u8 *o, s32 anim, s32 mode, s32 to) {
    u8 *a = o + anim * 4;
    s32 first = *(s32 *)(a + 0x348);
    s32 n = *(s32 *)(a + 0x1B4);
    void **keys = *(void ***)(a + 0x1C);
    s32 i = *(s32 *)(o + 0x4E4) - first;
    s32 busy = 0;
    s32 end;
    void *k;

    if (anim > 0 && mode != 0) {
        if (anim != *(s32 *)(o + 0x4E0)) {
            i = mode == 3 ? n : 0;
        }
        end = i + 1;
        if (mode == 1 || mode == 2) {
            if (mode == 2 && (i < 0 || i >= n)) {
                i = 0;
            }
            if (i >= 0 && i < n) {
                k = keys[i];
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
                    k = Anim_PlayFrame(i + first, k, o, *(s32 **)(o + 0x1B0), *(void **)(o + 0xC), 2);
                    i++;
                }
            }
            busy = i >= 0 && i < n ? -1 : -2;
        } else if (mode == 3) {
            i--;
            if (i >= 0 && i < n) {
                Anim_PlayFrameBack(i + first, keys[i], o, *(s32 **)(o + 0x1B0), *(void **)(o + 0xC), 2);
            }
            busy = i >= 2 && i < n ? -1 : -2;
        }
        *(s32 *)(o + 0x4E4) = i + first;
    }
    *(s32 *)(*(u8 **)(o + 0x4F0) + 0x1C) = *(s16 *)(o + 0x4EC);
    *(s32 *)(o + 0x4E8) = mode == 0 ? 1 : mode;
    *(s32 *)(o + 0x4DC) = busy == -1 ? anim : -1;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Figure_Play);
#endif

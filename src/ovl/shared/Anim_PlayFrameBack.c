typedef struct {
    u16 unk0;
    u16 count;
    u32 time;
} S80097B98;
extern void *Anim_DoKeyBack();

/* Once time has reached the header's time, run the callee on each of its
   entries in turn (each call returns the next entry) */
void *Anim_PlayFrameBack(u32 time, S80097B98 *h, void *list, s32 *ids, void *model, s32 mode) {
    u32 n = h->count;
    void *p = h;
    u32 i;

    if (time >= h->time) {
        p = (u8 *)h + 8;
        for (i = 0; i < n; i++) {
            p = Anim_DoKeyBack(p, list, ids, model, mode);
        }
    }
    return p;
}

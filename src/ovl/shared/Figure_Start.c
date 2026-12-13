extern void *Anim_PlayFrame();
extern void *Figure_TakeRoot();

void Figure_Start(S80065428 *o, void *pos, s32 k, s32 a3, s32 a4) {
    s32 n = o->count[k];
    s32 t = o->start[k];
    void *p = *o->lists[k];
    s32 i;
    S80065428_E *e;

    for (i = 0; i < n; i++) {
        p = Anim_PlayFrame(i + t, p, o, o->partNumbers, o->model, 0);
    }
    e = Figure_TakeRoot(o, pos, a3, a4);
    o->root = e;
    o->rootTurned = e->unk1C;
}

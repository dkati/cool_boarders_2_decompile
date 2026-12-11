typedef struct {
    u16 unk0;
    u16 count;
    u32 time;
} S8009711C;
extern void *s_comb_800971C0();

/* Once time has reached the header's time, run the callee on each of its
   entries in turn (each call returns the next entry) */
void *s_comb_8009711C(u32 time, S8009711C *h, s32 a2, s32 a3, s32 a4, s32 a5) {
    u32 n = h->count;
    void *p = h;
    u32 i;

    if (time >= h->time) {
        p = (u8 *)h + 8;
        for (i = 0; i < n; i++) {
            p = s_comb_800971C0(p, a2, a3, a4, a5);
        }
    }
    return p;
}

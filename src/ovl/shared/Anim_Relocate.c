typedef struct {
    u8 unused0;
    u8 state; /* 2: offsets not yet turned into pointers */
    u8 pad2[2];
    s32 count;
    s32 ptr[1];
} AnimFile;

#ifdef NON_MATCHING
/* Turn the offsets into pointers, once. -1 if it did. */
s32 Anim_Relocate(AnimFile *h) {
    s32 done = 0;
    s32 n = h->count;
    s32 *p;

    if (h->state == 2) {
        p = h->ptr;
        while (n != 0) {
            n--;
            *p += TO32(h);
            p++;
        }
        done = -1;
        h->state = -h->state;
    }
    return done;
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Anim_Relocate);
#endif

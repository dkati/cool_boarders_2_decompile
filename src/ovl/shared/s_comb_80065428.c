typedef struct {
    u8 pad0[0x1C];
    s32 unk1C;
} S80065428_E;
typedef struct {
    u8 pad0[0xC];
    s32 unkC;
    u8 pad10[0xC];
    void **lists[101];  /* 0x1C */
    s32 unk1B0;
    s32 count[101];     /* 0x1B4 */
    s32 start[101];     /* 0x348 */
    u8 pad4DC[0x10];
    s16 unk4EC;
    s16 pad4EE;
    S80065428_E *unk4F0;
} S80065428;
extern void *s_comb_8009711C();
extern S80065428_E *s_comb_800654F0();

void s_comb_80065428(S80065428 *o, s32 a1, s32 k, s32 a3, s32 a4) {
    s32 n = o->count[k];
    s32 t = o->start[k];
    void *p = *o->lists[k];
    s32 i;
    S80065428_E *e;

    for (i = 0; i < n; i++) {
        p = s_comb_8009711C(i + t, p, o, o->unk1B0, o->unkC, 0);
    }
    e = s_comb_800654F0(o, a1, a3, a4);
    o->unk4F0 = e;
    o->unk4EC = e->unk1C;
}

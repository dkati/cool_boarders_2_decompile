typedef struct {
    u8 pad0[0x88];
    s32 a[16]; /* 0x88 */
    s32 b[16]; /* 0xC8 */
} S8006A874_B;
typedef struct {
    u8 pad0[0x6D8];
    S8006A874_B *unk6D8;
} S8006A874_A;

void s_comb_8006A874(S8006A874_A *obj) {
    S8006A874_B *p = obj->unk6D8;
    s32 *b = p->b;
    s32 *a = p->a;
    s32 i;

    for (i = 0; i < 16; i++) {
        *a = 0;
        *b = 0;
        b++;
        a++;
    }
}

/* for: bp hp omt sbc1 sbc2 tm */
typedef struct {
    u8 pad0[4];
    s32 *unk4;
    u8 pad8[0x10];
} S8005E6C0_E; /* 0x18 */
typedef struct {
    u8 pad0[0x188];
    s32 unk188;
    u8 pad18C[0x58];
    S8005E6C0_E *list; /* 0x1E4 */
    s32 count;
    u8 pad1EC[RO(0xC60) - 0x1EC];
    s32 unkC58;
} S8005E6C0;

void s_bp_8005E6C0(S8005E6C0 *p) {
    S8005E6C0_E *e = p->list;
    s32 n = p->count;
    s32 i;

    p->unk188 = 0;
    p->unkC58 = 0;
    for (i = 0; i < n; i++) {
        *e->unk4 = 0;
        e++;
    }
}

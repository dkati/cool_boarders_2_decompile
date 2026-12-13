typedef struct {
    u8 pad0[4];
    s32 *unk4;
    u8 pad8[0x10];
} S8005ED84_E; /* 0x18 */
typedef struct {
    u8 pad0[0x188];
    s32 coordFlag;
    u8 pad18C[0x58];
    S8005ED84_E *list; /* 0x1E4 */
    s32 count;
    u8 pad1EC[0xa74];
    s32 boardFlag;
} S8005ED84;

void Rider_RefreshParts(S8005ED84 *p) {
    S8005ED84_E *e = p->list;
    s32 n = p->count;
    s32 i;

    p->coordFlag = 0;
    p->boardFlag = 0;
    for (i = 0; i < n; i++) {
        *e->unk4 = 0;
        e++;
    }
}

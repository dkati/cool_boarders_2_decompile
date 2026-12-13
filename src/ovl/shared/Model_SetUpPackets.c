#ifdef NON_MATCHING
/* Turn a TMD model's packets on: write the primitive code into both ready
   made packets of every primitive, textures darkened by their colour or
   not (bit 4 of the group's kind). m[2] = packets, m[3] = list: count,
   then the offset of each group {count : 16, kind : 16}. */
void Model_SetUpPackets(u32 *m) {
    /* kind: code, where the code of the second packet is, record size */
    static const u8 tbl[16][3] = {
        { 0x24, 0x27, 0x58 }, { 0x2C, 0x2F, 0x70 }, { 0x34, 0x2F, 0x68 }, { 0x3C, 0x3B, 0x88 },
        { 0x20, 0x1B, 0x40 }, { 0x28, 0x1F, 0x50 }, { 0x30, 0x23, 0x50 }, { 0x38, 0x2B, 0x68 },
        { 0x24, 0x27, 0x4C }, { 0x2C, 0x2F, 0x60 }, { 0x34, 0x2F, 0x5C }, { 0x3C, 0x3B, 0x78 },
        { 0x20, 0x1B, 0x34 }, { 0x28, 0x1F, 0x40 }, { 0x30, 0x23, 0x44 }, { 0x38, 0x2B, 0x58 },
    };
    u32 *list = FROM32(u32 *, m[3]);
    s32 n = *list++;
    s32 i;
    u32 *grp;
    const u8 *k;
    u8 *rec;
    u8 code;

    while (n-- != 0) {
        grp = FROM32(u32 *, m[2] + *list++);
        k = tbl[(*grp >> 16) & 0xF];
        code = k[0] | ((*grp >> 20) & 1 ? 0 : 1);
        rec = (u8 *)(grp + 1);
        for (i = *grp & 0xFFFF; i > 0; i--) {
            rec[7] = code;
            rec[k[1]] = code;
            rec += k[2];
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Model_SetUpPackets);
#endif

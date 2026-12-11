typedef struct {
    u8 pad0[0x6D8];
    u8 *unk6D8; /* camera block: GsRVIEW2 at 0xC, GsCOORDINATE2 at 0x34 */
} S80064094;
extern s32 sd_comb_800A5EF8;
extern void s_comb_80060940();

void s_comb_80064094(S80064094 *obj) {
    u8 *cam = obj->unk6D8;

    sd_comb_800A5EF8 = 0;
    GsInitCoordinate2(NULL, cam + 0x34);
    s_comb_80060940(obj, 0);
    GsSetRefView2(cam + 0xC);
}

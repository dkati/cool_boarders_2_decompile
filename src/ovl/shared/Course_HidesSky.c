/* 0 if the sky cannot be seen from piece `id` of course `kind`, else -1 */
s32 Course_HidesSky(s32 kind, s32 id) {
    s32 r = -1;

    switch (kind) {
    case 0:
        if (id >= 0x71 && id < 0x82) {
            r = 0;
        }
        break;
    case 7:
        if (id >= 0x30 && id < 0x35) {
            r = 0;
        }
        break;
    case 8:
        if (id >= 0x64 && id < 0x6A) {
            r = 0;
        }
        break;
    case 9:
        if ((id >= 4 && id < 0x34) || (id >= 0x39 && id < 0x49) || (id >= 0x50 && id < 0xC3)) {
            r = 0;
        }
        break;
    }
    return r;
}

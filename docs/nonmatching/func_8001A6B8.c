/* Near-match draft (step 61). Logic is right; the only difference is that buf and
   out sit in swapped saved registers (original: buf s2, out s3). */

/* Load ghost data from card file `slot` into out; 1 on success */
s32 func_8001A6B8(s32 slot, u8 *out) {
    CardName name;
    s32 events[8];
    u8 *buf;
    u8 *src;
    s32 fd;
    s32 r;
    s32 result;
    u32 i;
    s32 k;
    u8 *magic;
    u8 *data;
    u8 *save;
    u8 *body;

    name = D_80010A00;
    buf = func_8001F1A0(0x3F00);
    func_800178CC(events);
    name.s[22] = slot + '1';
    if (func_80017B64(events) >= 0) {
        r = func_80017CFC(events);
        if (r == 0) {
            fd = open(name.s, 1);
            if (fd >= 0) {
                lseek(fd, 0x100, 0);
                if (read(fd, buf, 0x3F00) != 0x3F00) {
                    result = -6;
                } else {
                    save = buf;
                    magic = D_80010A18;
                    data = buf;
                    body = save + *(s32 *)(save + 0xC);
                    for (k = 0; k < 8; k++) {
                        if (data[k] != magic[k]) {
                            r = -1;
                            goto checked;
                        }
                    }
                    if (func_800181D4(save + 0xC, 0xC) != *(u32 *)(save + 8)) {
                        r = -2;
                    } else if (func_800181D4(body, *(u32 *)(save + 0x10)) != *(u32 *)(save + 0x14)) {
                        r = -1;
                    } else {
                        r = 0;
                    }
                checked:
                    result = -4;
                    if (r == 0) {
                        data = buf;
                        src = data + *(s32 *)(data + 0xC);
                        for (i = 0; i < *(u32 *)(data + 0x10); i++) {
                            *out++ = *src++;
                        }
                        result = 1;
                    }
                }
                close(fd);
            } else {
                result = -6;
            }
        } else {
            result = -6;
            if (r == 1) {
                result = -2;
            }
        }
    } else {
        result = -1;
    }
    func_80017A00(events);
    return result;
}

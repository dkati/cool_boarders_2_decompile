#ifdef NON_MATCHING
/* Carry out one animation key: {id : 16, kind : 4, flags : 4, words : 8}
   and its data. list holds the parts of the figure. Kind 0 changes the
   part's attribute, 1 its turn (flag 2), size (4) and place (8), given
   whole or (flag 1) as steps back; 2 swaps its model; 3 hangs it on
   another part (not in mode 2); 8 adds (flags 0) or removes it (1).
   Returns the next key. */
void *Anim_DoKeyBack(u32 *key, void *list, s32 *ids, void *model, s32 mode) {
    u32 w = *key;
    s32 *s = (s32 *)(key + 1);
    s32 id = w & 0xFFFF, flags = (w >> 20) & 0xF;
    u32 *part = (u32 *)Parts_Find(list, id);
    u32 none[6];
    S80097C3C_P dummy;
    MATRIX mdummy;
    MATRIX *m = &mdummy;
    S80097C3C_P *p = &dummy;
    u32 *e = none;
    u8 *co;

    if (part != NULL) {
        e = part;
        co = FROM32(u8 *, part[1]);
        p = FROM32(S80097C3C_P *, *(s32 *)(co + 0x44));
        m = (MATRIX *)(co + 4);
        *(s32 *)co = 0;
    }
    switch ((w >> 16) & 0xF) {
    case 0:
        e[0] = (e[0] & s[0]) | s[1];
        break;
    case 1:
        Anim_MovePart(p, m, s, flags, -1);
        break;
    case 2:
        Parts_Swap(list, ids, id, *(u16 *)s);
        break;
    case 3:
        if (mode != 2 && part != NULL) { /* the original has no NULL check */
            co = FROM32(u8 *, part[1]);
            if (s[0] == 0 || s[0] == 0xFFFF) {
                *(u32 *)(co + 0x48) = 0;
            } else {
                *(u32 *)(co + 0x48) = ((u32 *)Parts_Find(list, s[0]))[1];
            }
        }
        break;
    case 8:
        if (flags == 0) {
            if (part == NULL) {
                Parts_Take(list, id);
            }
        } else if (flags == 1) {
            if (part != NULL) {
                Parts_Release(list, id);
            }
        }
        break;
    }
    return key + (w >> 24);
}
#else
INCLUDE_ASM(OVL_ASM_DIR, Anim_DoKeyBack);
#endif

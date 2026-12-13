/* How recompiled code calls a function of native.txt: FROM_PS1(NAME) is ovr_NAME(), which takes the
 * arguments out of the PS1's registers and stack. port/build.sh writes the list. */
#pragma once
#include "runtime.h"

typedef u32 (*Native)(uptr, uptr, uptr, uptr, uptr, uptr, uptr, uptr, uptr, uptr, uptr, uptr, uptr, uptr, uptr, uptr);

static inline void call_native(CPU *c, Native f)
{
    uptr a[16];
    for (int i = 0; i < 16; i++)
        a[i] = i < 4 ? c->r[4 + i] : MEM_LW(c->r[29] + 4 * i);
    c->r[2] = f(a[0], a[1], a[2], a[3], a[4], a[5], a[6], a[7], a[8], a[9], a[10], a[11], a[12], a[13], a[14], a[15]);
}

#define FROM_PS1(name) \
    void pc_##name(void); \
    void ovr_##name(CPU *c) { call_native(c, (Native)(void *)pc_##name); }

#include "common.h"
#include "psyq.h"

/* One entry per disc file, filled by File_InitTable (see docs/overlays.md) */
typedef struct {
    u32 pos;     /* CdlLOC, copied as one word */
    u32 size;
} FileEntry;

extern FileEntry g_FileTable[];

/* Shared state passed from main() to every overlay entry */
typedef struct {
    s32 mode;    /* overlay/mode to run next (see docs/overlays.md) */
    s32 unk4;
    s32 unk8;
    s32 unkC[13];
} GameState;

/* 12-byte record searched by func_8001DA98 / func_8001DAD4 (3 entries) */
typedef struct {
    u32 unk0;
    s32 unk4;
    s32 unk8;
} Unk12;

/* Image with a 256-colour palette and 8-bit pixels (func_8001ADC8) */
typedef struct {
    u8 unk0[0x10];
    u16 clut[256];
    u8 pixels[0x2000];
} Image8;

/* Header written at the start of the heap (func_8001F150) */
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 size;
    s32 unkC;
} HeapBlock;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Unk16;

/* 8-byte record, 16 of them at D_80058C48 (func_80016804) */
typedef struct {
    s32 unk0;
    u8 unk4;
    u8 unk5;
    u8 pad6[2];
} Unk8;

/* 0x22-byte record, 2 of them at D_80058F00 (func_8001B64C) */
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 pad3[0x1F];
} Unk22;

extern void func_80018808(void);
extern s32 func_80013C70(void);
extern void func_8001B320(s32, s32);
extern void func_8001F378(s32);
extern void func_8003D714(s32, s32, s32);
extern s32 File_Read(s32 index, void *dest, void *arg2, s32 arg3);

/* Globals (names to come as their purpose becomes clear) */
extern u16 D_800478D0;
extern s16 D_80047D10;
extern s32 D_80047D14;
extern s32 D_80047D18[];
extern s32 D_8005802C;
extern s16 D_80058B14;
extern s16 D_80058B16;
extern CdlLOC D_80050570[];
extern s32 D_80047CF4;
extern volatile u16 D_80050568; /* changed by an interrupt callback */
extern s32 D_80058B0C;
extern Unk8 D_80058C48[16];
extern Unk22 D_80058F00[2];
extern s32 D_8005A7AC;
extern s32 D_8005AB2C;
extern s32 D_80050680;
extern s32 D_80050688;
extern s32 D_8005068C;
extern s16 D_80057FB8;
extern s32 D_80058000;
extern Unk16 D_80058004[2];
extern s32 D_80058C14;
extern s32 D_80058C40;
extern char D_80058D10[256];
extern s32 D_80058F7C;
extern s32 D_8005A7C0;
extern s32 D_8005AB1C;
extern s32 D_8005AB54;
extern s32 D_8005AB5C;
extern s32 D_80058B10;
extern u8 D_80058CC8[64];
extern s32 D_8005A7B8;

INCLUDE_ASM("asm/nonmatchings/game", main);

INCLUDE_ASM("asm/nonmatchings/game", func_8001228C);

INCLUDE_ASM("asm/nonmatchings/game", func_80012378);

INCLUDE_ASM("asm/nonmatchings/game", Overlay_Load);

INCLUDE_ASM("asm/nonmatchings/game", func_80012508);

INCLUDE_ASM("asm/nonmatchings/game", func_8001263C);

INCLUDE_ASM("asm/nonmatchings/game", func_80012770);

INCLUDE_ASM("asm/nonmatchings/game", func_80012868);

INCLUDE_ASM("asm/nonmatchings/game", func_80012950);

INCLUDE_ASM("asm/nonmatchings/game", func_800129E8);

INCLUDE_ASM("asm/nonmatchings/game", func_80012AE8);

INCLUDE_ASM("asm/nonmatchings/game", func_80012B6C);

INCLUDE_ASM("asm/nonmatchings/game", func_80012C30);

INCLUDE_ASM("asm/nonmatchings/game", func_80012EA0);

INCLUDE_ASM("asm/nonmatchings/game", func_800130F0);

INCLUDE_ASM("asm/nonmatchings/game", func_80013340);

INCLUDE_ASM("asm/nonmatchings/game", func_80013654);

INCLUDE_ASM("asm/nonmatchings/game", func_800138D0);

INCLUDE_ASM("asm/nonmatchings/game", func_800139C4);

INCLUDE_ASM("asm/nonmatchings/game", func_80013A20);

/* Look up every file name once and remember where it is on the disc.
   Entry 0 (INIT.BIN) is filled by main() before INIT runs. */
void File_InitTable(char **names, s32 count) {
    CdlFILE file;
    s32 i;

    for (i = 1; i < count; i++) {
        CdSearchFile(&file, names[i]);
        g_FileTable[i].pos = *(u32 *)&file.pos;
        g_FileTable[i].size = file.size;
    }
}

/* Seek to the start of file `index` in g_FileTable */
void func_80013B30(s32 index) {
    CdControlF(CdlSeekL, (u_char *)&g_FileTable[index]);
}

INCLUDE_ASM("asm/nonmatchings/game", File_Read);

/* Retry until the drive accepts double speed, whole-sector mode */
void func_80013C24(void) {
    u_char mode;

    do {
        mode = CdlModeSpeed | CdlModeSize1;
    } while (CdControl(CdlSetmode, &mode, 0) != 1);
}

INCLUDE_ASM("asm/nonmatchings/game", func_80013C70);

INCLUDE_ASM("asm/nonmatchings/game", func_80013FB8);

INCLUDE_ASM("asm/nonmatchings/game", func_800140A0);

INCLUDE_ASM("asm/nonmatchings/game", LoadingScreen_Show);

/* Default loading screen: wait frames until func_80013C70 runs out */
void func_80014388(void) {
    s32 remaining;

    for (;;) {
        remaining = func_80013C70() - 1;
        func_8001B320(0, 0);
        if (remaining < 0) {
            break;
        }
        rand();
        VSync(0);
    }
}

INCLUDE_ASM("asm/nonmatchings/game", func_800143E0);

INCLUDE_ASM("asm/nonmatchings/game", func_8001507C);

INCLUDE_ASM("asm/nonmatchings/game", func_8001514C);

INCLUDE_ASM("asm/nonmatchings/game", func_80015508);

INCLUDE_ASM("asm/nonmatchings/game", func_8001579C);

INCLUDE_ASM("asm/nonmatchings/game", func_80015814);

INCLUDE_ASM("asm/nonmatchings/game", func_80015948);

INCLUDE_ASM("asm/nonmatchings/game", func_80015B70);

INCLUDE_ASM("asm/nonmatchings/game", func_80015C8C);

INCLUDE_ASM("asm/nonmatchings/game", func_80015D84);

INCLUDE_ASM("asm/nonmatchings/game", func_80015E18);

INCLUDE_ASM("asm/nonmatchings/game", func_80015EC8);

/* Take a lock/flag: fails (-1) if already set */
s32 func_80015F68(void) {
    if (D_800478D0 != 0) {
        return -1;
    }
    D_800478D0 = 1;
    return 0;
}

/* Release the flag: fails (-1) if it wasn't set */
s32 func_80015F98(void) {
    if (D_800478D0 == 0) {
        return -1;
    }
    D_800478D0 = 0;
    return 0;
}

void func_80015FC8(void) {
    u_char mode;

    SpuSetKey(SpuOff, 0xFFFFFF);
    mode = CdlModeSpeed | CdlModeSize1;
    CdControl(CdlSetmode, &mode, 0);
    D_80050568 = 0;
}

INCLUDE_ASM("asm/nonmatchings/game", func_80016010);

s16 func_80016220(void) {
    if (D_80050568 == 0 && D_80047CF4 != 0) {
        func_8001F378(D_80047CF4);
        D_80047CF4 = 0;
    }
    return D_80050568;
}

INCLUDE_ASM("asm/nonmatchings/game", func_80016278);

INCLUDE_ASM("asm/nonmatchings/game", func_80016354);

void func_800166A4(void) {
    s32 i;
    u8 *p;
    u8 value;

    value = 0xFF;
    D_80058B10 = 0;
    D_8005A7B8 = 0;
    for (i = 63, p = &D_80058CC8[63]; i >= 0; i--) {
        *p-- = value;
    }
}

/* Push a byte into the 64-slot ring buffer (0xFF = empty slot) */
s32 func_800166DC(u8 value) {
    u8 *slot;

    slot = &D_80058CC8[D_8005A7B8];
    if (*slot != 0xFF) {
        return -1;
    }
    *slot = value;
    D_8005A7B8 = (D_8005A7B8 + 1) % 64;
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/game", func_80016748);

void func_80016804(void) {
    s32 i;

    D_8005A7AC = 0;
    D_80058B0C = 0;
    for (i = 0; i < 16; i++) {
        D_80058C48[i].unk0 = 0xFF;
        D_80058C48[i].unk4 = 0xFF;
        D_80058C48[i].unk5 = 0;
    }
    D_8005AB2C = 0;
}

INCLUDE_ASM("asm/nonmatchings/game", func_80016860);

INCLUDE_ASM("asm/nonmatchings/game", func_80016928);

INCLUDE_ASM("asm/nonmatchings/game", func_80016A24);

INCLUDE_ASM("asm/nonmatchings/game", func_80016AEC);

INCLUDE_ASM("asm/nonmatchings/game", func_80016EE4);

void func_80017044(s32 index) {
    CdControlF(CdlSeekP, (u_char *)&D_80050570[index]);
}

INCLUDE_ASM("asm/nonmatchings/game", func_80017074);

void func_8001728C(void) {
    CdControlF(CdlPause, 0);
    D_80050680 = 0;
}

INCLUDE_ASM("asm/nonmatchings/game", func_800172B8);

INCLUDE_ASM("asm/nonmatchings/game", func_800173C0);

void func_8001742C(s32 arg0) {
    if (D_80050680 == 1 || D_80050680 == 2) {
        D_80050688 = arg0;
        D_80050680 = 3;
        D_8005068C = D_80057FB8;
    }
}

INCLUDE_ASM("asm/nonmatchings/game", func_80017470);

void func_8001787C(void) {
    InitCARD(1);
    StartCARD();
    _bu_init();
}

void func_800178AC(void) {
    StopCARD();
}

INCLUDE_ASM("asm/nonmatchings/game", func_800178CC);

void func_80017A00(s32 *events) {
    s32 i;

    EnterCriticalSection();
    for (i = 0; i < 8; i++) {
        CloseEvent(events[i]);
    }
    ExitCriticalSection();
}

/* Wait until one of 4 events fires; returns its index */
s32 func_80017A58(s32 *events) {
    s32 i;

    for (;;) {
        for (i = 0; i < 4; i++) {
            if (TestEvent(events[i]) != 0) {
                return i;
            }
        }
    }
}

/* Index of the first of 4 events that has fired, or -1 */
s32 func_80017AC0(s32 *events) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (TestEvent(events[i]) != 0) {
            return i;
        }
    }
    return -1;
}

void func_80017B18(s32 *events) {
    s32 i;

    for (i = 0; i < 4; i++) {
        TestEvent(events[i]);
    }
}

INCLUDE_ASM("asm/nonmatchings/game", func_80017B64);

INCLUDE_ASM("asm/nonmatchings/game", func_80017CFC);

INCLUDE_ASM("asm/nonmatchings/game", func_80017DE8);

INCLUDE_ASM("asm/nonmatchings/game", func_80018044);

INCLUDE_ASM("asm/nonmatchings/game", func_80018150);

/* Checksum of a block of data (probably for memory card saves) */
u32 func_800181D4(u8 *data, u32 size) {
    u32 sum;
    u32 i;

    sum = 0x6B383658;
    for (i = 0; i < size; i++) {
        s32 c = *data++;

        sum ^= (c << (i & 31)) | (c << ((32 - i) & 31));
    }
    return sum;
}

void func_80018230(void) {
    D_80047D10 = 1;
    D_80047D14 = 0;
    func_80018808();
}

void func_80018264(void) {
    D_80047D10 = 0;
    D_80047D14 = 0;
}

INCLUDE_ASM("asm/nonmatchings/game", func_8001827C);

INCLUDE_ASM("asm/nonmatchings/game", func_80018604);

INCLUDE_ASM("asm/nonmatchings/game", func_80018678);

INCLUDE_ASM("asm/nonmatchings/game", func_80018768);

INCLUDE_ASM("asm/nonmatchings/game", func_80018808);

INCLUDE_ASM("asm/nonmatchings/game", func_80018968);

INCLUDE_ASM("asm/nonmatchings/game", func_80018CC0);

INCLUDE_ASM("asm/nonmatchings/game", func_80018F44);

INCLUDE_ASM("asm/nonmatchings/game", func_80019058);

INCLUDE_ASM("asm/nonmatchings/game", func_80019154);

INCLUDE_ASM("asm/nonmatchings/game", func_80019428);

INCLUDE_ASM("asm/nonmatchings/game", func_80019530);

INCLUDE_ASM("asm/nonmatchings/game", func_800195F8);

INCLUDE_ASM("asm/nonmatchings/game", func_80019748);

INCLUDE_ASM("asm/nonmatchings/game", func_80019920);

void func_8001A3DC(u8 *dst, u8 *src, u32 size) {
    u32 i;

    for (i = 0; i < size; i++) {
        *dst++ = *src++;
    }
}

INCLUDE_ASM("asm/nonmatchings/game", func_8001A410);

INCLUDE_ASM("asm/nonmatchings/game", func_8001A4D4);

INCLUDE_ASM("asm/nonmatchings/game", func_8001A608);

INCLUDE_ASM("asm/nonmatchings/game", func_8001A6B8);

INCLUDE_ASM("asm/nonmatchings/game", func_8001A900);

INCLUDE_ASM("asm/nonmatchings/game", func_8001AAD0);

void func_8001ADC8(Image8 *dst, u16 *clut, u8 *pixels) {
    s32 i;

    for (i = 0; i < 256; i++) {
        dst->clut[i] = clut[i];
    }
    for (i = 0; i < 0x2000; i++) {
        dst->pixels[i] = pixels[i];
    }
}

INCLUDE_ASM("asm/nonmatchings/game", func_8001AE14);

INCLUDE_ASM("asm/nonmatchings/game", func_8001AEE0);

INCLUDE_ASM("asm/nonmatchings/game", func_8001AFD0);

INCLUDE_ASM("asm/nonmatchings/game", func_8001B1AC);

INCLUDE_ASM("asm/nonmatchings/game", func_8001B228);

INCLUDE_ASM("asm/nonmatchings/game", func_8001B320);

void func_8001B59C(void) {
    D_80047D18[0] = 0;
    D_80047D18[1] = 0;
}

s32 func_8001B5B4(s32 index, s32 value) {
    s32 old = D_80047D18[index];

    D_80047D18[index] = value;
    return old;
}

INCLUDE_ASM("asm/nonmatchings/game", func_8001B5D0);

void func_8001B64C(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        D_80058F00[i].unk0 = 1;
        D_80058F00[i].unk1 = 0x40;
        D_80058F00[i].unk2 = 0;
        D_80047D18[i] = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/game", func_8001B6A8);

INCLUDE_ASM("asm/nonmatchings/game", func_8001B9A4);

INCLUDE_ASM("asm/nonmatchings/game", func_8001BA78);

INCLUDE_ASM("asm/nonmatchings/game", func_8001BAFC);

INCLUDE_ASM("asm/nonmatchings/game", func_8001BCB4);

INCLUDE_ASM("asm/nonmatchings/game", func_8001BDD8);

void func_8001BF08(void) {
    D_8005AB5C = 0;
    func_8003D714(2, 0, 0);
    func_8003D714(1, 1, 3);
}

INCLUDE_ASM("asm/nonmatchings/game", func_8001BF48);

INCLUDE_ASM("asm/nonmatchings/game", func_8001BFFC);

INCLUDE_ASM("asm/nonmatchings/game", func_8001C068);

void func_8001C0D4(s32 *arg0) {
    s32 i;

    for (i = 15; i >= 0; i--) {
        arg0[i] = 0;
    }
}

s32 func_8001C0F4(GameState *state, s32 arg1) {
    s32 i;

    for (i = 15; i >= 0; i--) {
        ((s32 *)state)[i] = 0;
    }
    state->mode = 0;
    state->unk4 = 0;
    if (arg1 != 0) {
        state->unk8 = -1;
    } else {
        state->unk8 = 0;
    }
    return 3;
}

INCLUDE_ASM("asm/nonmatchings/game", func_8001C130);

INCLUDE_ASM("asm/nonmatchings/game", func_8001C208);

INCLUDE_ASM("asm/nonmatchings/game", func_8001C3C4);

s32 func_8001C628(GameState *state) {
    s32 i;

    for (i = 15; i >= 0; i--) {
        ((s32 *)state)[i] = 0;
    }
    state->mode = 3;
    state->unk4 = 0;
    File_Read(0x56, 0, &state->unk8, 1);
    return 3;
}

INCLUDE_ASM("asm/nonmatchings/game", func_8001C67C);

INCLUDE_ASM("asm/nonmatchings/game", func_8001C6EC);

INCLUDE_ASM("asm/nonmatchings/game", func_8001CC14);

INCLUDE_ASM("asm/nonmatchings/game", func_8001D0EC);

INCLUDE_ASM("asm/nonmatchings/game", func_8001D5C8);

INCLUDE_ASM("asm/nonmatchings/game", func_8001D8B4);

INCLUDE_ASM("asm/nonmatchings/game", func_8001D968);

s32 func_8001DA98(Unk12 *arg0, u32 arg1) {
    s32 result = -1;
    s32 i;

    for (i = 0; i < 3; i++, arg0++) {
        if (arg1 < arg0->unk0) {
            result = i;
            break;
        }
    }
    return result;
}

s32 func_8001DAD4(Unk12 *arg0, u32 arg1) {
    s32 result = -1;
    s32 i;

    for (i = 0; i < 3; i++, arg0++) {
        if (arg0->unk0 < arg1) {
            result = i;
            break;
        }
    }
    return result;
}

INCLUDE_ASM("asm/nonmatchings/game", func_8001DB10);

INCLUDE_ASM("asm/nonmatchings/game", func_8001DD60);

INCLUDE_ASM("asm/nonmatchings/game", func_8001DE20);

INCLUDE_ASM("asm/nonmatchings/game", func_8001DFCC);

void func_8001E414(void) {
    s32 i;

    D_80058000 = 0;
    for (i = 0; i < 2; i++) {
        D_80058004[i].unk0 = 0;
        D_80058004[i].unk4 = 0;
        D_80058004[i].unk8 = 0;
        D_80058004[i].unkC = 0;
    }
}

INCLUDE_ASM("asm/nonmatchings/game", func_8001E468);

void func_8001E560(char *str, s32 arg1) {
    s32 i;

    for (i = 0; i < 256; i++, str++) {
        D_80058D10[i] = *str;
        if (*str == 0) {
            break;
        }
    }
    D_80058C40 = arg1;
    D_8005AB54 = 0;
}

INCLUDE_ASM("asm/nonmatchings/game", func_8001E5AC);

INCLUDE_ASM("asm/nonmatchings/game", func_8001E6F4);

void func_8001E8C0(void) {
    CdInit();
}

INCLUDE_ASM("asm/nonmatchings/game", func_8001E8E0);

INCLUDE_ASM("asm/nonmatchings/game", func_8001E968);

INCLUDE_ASM("asm/nonmatchings/game", func_8001EA54);

INCLUDE_ASM("asm/nonmatchings/game", func_8001EB28);

INCLUDE_ASM("asm/nonmatchings/game", func_8001EB94);

void func_8001EC50(s32 arg0, s32 arg1) {
    D_80058B14 = arg0;
    D_80058B16 = arg1;
}

void func_8001EC68(s32 arg0) {
    D_8005802C = arg0;
}

INCLUDE_ASM("asm/nonmatchings/game", func_8001EC78);

INCLUDE_ASM("asm/nonmatchings/game", func_8001ED74);

INCLUDE_ASM("asm/nonmatchings/game", func_8001EEE0);

INCLUDE_ASM("asm/nonmatchings/game", func_8001EFE4);

/* Set up the heap between start and end (16-byte aligned) */
void func_8001F150(s32 start, s32 end) {
    HeapBlock *block;

    start += 15;
    start &= ~15;
    end &= ~15;
    D_8005A7C0 = end;
    D_8005AB1C = start;
    D_80058F7C = start;
    block = (HeapBlock *)start;
    block->unk0 = 0;
    block->unk4 = 0;
    block->size = end - start - 16;
    block->unkC = 0;
    D_80058C14 = 0;
}

INCLUDE_ASM("asm/nonmatchings/game", func_8001F1A0);

INCLUDE_ASM("asm/nonmatchings/game", func_8001F28C);

INCLUDE_ASM("asm/nonmatchings/game", func_8001F378);

INCLUDE_ASM("asm/nonmatchings/game", func_8001F4A8);

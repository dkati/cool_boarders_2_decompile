#define OVL_FREE
#include "ovl/shared.h"
#define OVL_ASM_DIR "asm/ovl/free/nonmatchings/free"

extern void s_comb_8005AEA4(u32 *h);
#ifdef NON_MATCHING
#define RACE_ENTRY ovl_free_entry
#include "ovl/shared/race_entry.inc"
#undef RACE_ENTRY
#else
INCLUDE_ASM(OVL_ASM_DIR, ovl_free_entry);
#endif

#include "ovl/shared/s_comb_8005AEA4.c"

#include "ovl/shared/s_comb_8005AF30.c"

#include "ovl/shared/s_bp_8005B4A4.c"

#include "ovl/shared/s_comb_8005B808.c"

#include "ovl/shared/s_comb_8005B8D0.c"

#include "ovl/shared/s_comb_8005B968.c"

#include "ovl/shared/s_comb_8005B9C0.c"

#include "ovl/shared/s_comb_8005B9E4.c"

#include "ovl/shared/s_comb_8005BA08.c"

#include "ovl/shared/s_comb_8005BA28.c"

#include "ovl/shared/s_comb_8005BB00.c"

#include "ovl/shared/s_comb_8005BBD8.c"

#include "ovl/shared/s_bp_8005BCE0.c"

#include "ovl/shared/s_comb_8005D774.c"

#include "ovl/shared/s_comb_8005D910.c"

#include "ovl/shared/s_comb_8005DE24.c"

#include "ovl/shared/s_comb_8005DEE4.c"

#include "ovl/shared/s_comb_8005DF88.c"

#include "ovl/shared/s_comb_8005E0D8.c"

#include "ovl/shared/s_comb_8005E7A4.c"

#include "ovl/shared/s_comb_8005E9E0.c"

#include "ovl/shared/s_comb_8005EB18.c"

#include "ovl/shared/s_comb_8005EC58.c"

#include "ovl/shared/s_comb_8005ED84.c"

#include "ovl/shared/s_comb_8005EDC4.c"

#include "ovl/shared/s_omt_8005E874.c"

#include "ovl/shared/s_comb_8005F23C__free.c"

#include "ovl/shared/s_comb_8005F544.c"

#include "ovl/shared/s_comb_8005F7EC.c"

#include "ovl/shared/s_comb_8005FB48.c"

#include "ovl/shared/s_comb_8005FC1C.c"

#include "ovl/shared/s_comb_8005FC84.c"

#include "ovl/shared/s_comb_8006009C.c"

#include "ovl/shared/s_bp_8005F5BC.c"

extern s32 sd_comb_8009A39C[]; /* time to beat per course */
extern s32 func_8001DA98();
extern s32 func_8001DAD4();
extern void s_comb_80069D40(); /* start a tune */

#ifdef NON_MATCHING
/* The tune at the finish of a free ride: one if the run gets into any of the
   course's three lists (time, trick points, total points), another if not.
   The total is the trick points plus 2500, 1 for each 20 units of time under
   the time to beat, and 500 without a fall or -10 for each. */
void func_8005FBF0(u8 *r) {
    CourseRecords *rec = &D_800570C8.course[sd_comb_800A5D5C->unk14];
    u8 *track = *(u8 **)(r + 0x850);
    s32 time = *(s32 *)(r + 0xE1C);
    s32 falls = *(s16 *)(r + 0xCD6);
    s32 tricks = 0;
    s32 total, i;

    for (i = 0; i < 6; i++) {
        tricks += *(s32 *)(track + i * 0x34 + 0x14);
    }
    total = tricks + 2500 + (sd_comb_8009A39C[sd_comb_800A5D5C->unk14] - time) / 20;
    total += falls != 0 ? -falls * 10 : 500;
    if (total < 0) {
        total = 0;
    }
    if (func_8001DA98(rec->table[0], time) < 0 && func_8001DAD4(rec->table[1], tricks) < 0 &&
        func_8001DAD4(rec->table[2], total) < 0) {
        s_comb_80069D40(0x15);
    } else {
        s_comb_80069D40(0x16);
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_8005FBF0);
#endif

#include "ovl/shared/s_comb_800605A8__omt.c"

#include "ovl/shared/s_sbc1_8005FBB0__bp.c"

INCLUDE_ASM("asm/ovl/free/nonmatchings/free", s_comb_800606F0);

INCLUDE_ASM("asm/ovl/free/nonmatchings/free", s_comb_80060728);

#include "ovl/shared/s_comb_8006076C.c"

#include "ovl/shared/s_comb_800607B4.c"

#include "ovl/shared/s_comb_800608D4.c"

#include "ovl/shared/s_comb_80060940.c"

#include "ovl/shared/s_comb_80060BD8.c"

#include "ovl/shared/s_comb_80060C24.c"

#include "ovl/shared/s_comb_80060E14.c"

#include "ovl/shared/s_comb_80061440.c"

#include "ovl/shared/s_comb_800617CC.c"

#include "ovl/shared/s_comb_80061A64.c"

#include "ovl/shared/s_comb_80061AB0.c"

#include "ovl/shared/s_comb_80061AFC.c"

#include "ovl/shared/s_comb_80061B80.c"

#include "ovl/shared/s_comb_80061C20.c"

#include "ovl/shared/s_bp_80060E6C.c"

#include "ovl/shared/s_comb_800622D8.c"

#include "ovl/shared/s_comb_80062694__free.c"

#include "ovl/shared/s_comb_80062978.c"

#include "ovl/shared/s_comb_80062B2C.c"

#include "ovl/shared/s_comb_80062C94.c"

#include "ovl/shared/s_comb_80062CF8.c"

#include "ovl/shared/s_comb_80062E8C.c"

#include "ovl/shared/s_bp_80061FB0.c"

#include "ovl/shared/s_bp_800623D4.c"

#include "ovl/shared/s_comb_80063714.c"

#include "ovl/shared/s_comb_80063D2C.c"

#include "ovl/shared/s_free_80063850.c"

#include "ovl/shared/s_comb_80063DDC.c"

#include "ovl/shared/s_comb_80063E24.c"

#include "ovl/shared/s_comb_8006406C.c"

#include "ovl/shared/s_comb_80064094.c"

#include "ovl/shared/s_bp_80063080.c"

#include "ovl/shared/s_comb_80064418.c"

#include "ovl/shared/s_bp_80063510.c"

#include "ovl/shared/s_comb_80064984.c"

#include "ovl/shared/s_comb_80064AC0.c"

#include "ovl/shared/s_comb_80065278__free.c"

#include "ovl/shared/s_comb_80065428.c"

#include "ovl/shared/s_comb_800654F0.c"

#include "ovl/shared/s_free_8006514C.c"

#ifdef NON_MATCHING
/* Multiply all colours of a model part by scale / 4096. The part has a list of
   groups of polygons (count first) as offsets from its base. Each group starts
   with its kind (bits 16-19) and number of polygons; a polygon has two packets,
   one for each of the two frames, then data for the transformation. */
void func_800651EC(u8 *part, s32 scale) {
    static const struct {
        u8 packet;  /* size of a packet */
        u8 size;    /* size of a polygon */
        u8 colours; /* 1 for the whole polygon or 1 for each corner */
        u8 step;    /* between colours */
    } kinds[16] = {
        {0x20, 0x58, 1, 0}, {0x28, 0x70, 1, 0}, {0x28, 0x68, 3, 12}, {0x34, 0x88, 4, 12},
        {0x14, 0x40, 1, 0}, {0x18, 0x50, 1, 0}, {0x1C, 0x50, 3, 8},  {0x24, 0x68, 4, 8},
        {0x20, 0x4C, 1, 0}, {0x28, 0x60, 1, 0}, {0x28, 0x5C, 3, 12}, {0x34, 0x78, 4, 12},
        {0x14, 0x34, 1, 0}, {0x18, 0x40, 1, 0}, {0x1C, 0x44, 3, 8},  {0x24, 0x58, 4, 8},
    };
    s32 *list = *(s32 **)(part + 0xC);
    s32 groups = *list++;
    s32 n, f, c, i;
    u32 kind;
    u8 *p, *rgb;

    while (groups-- != 0) {
        p = *(u8 **)(part + 8) + *list++;
        kind = *(u32 *)p >> 16 & 0xF;
        n = *(u32 *)p & 0xFFFF;
        for (p += 4; n > 0; n--, p += kinds[kind].size) {
            for (f = 0; f < 2; f++) {
                for (c = 0; c < kinds[kind].colours; c++) {
                    rgb = p + f * kinds[kind].packet + 4 + c * kinds[kind].step;
                    for (i = 0; i < 3; i++) {
                        rgb[i] = rgb[i] * scale / 4096;
                    }
                }
            }
        }
    }
}
#else
INCLUDE_ASM(OVL_ASM_DIR, func_800651EC);
#endif

#include "ovl/shared/s_comb_80065604.c"

INCLUDE_ASM("asm/ovl/free/nonmatchings/free", s_comb_800657DC);

INCLUDE_ASM("asm/ovl/free/nonmatchings/free", s_comb_800658FC);

#include "ovl/shared/s_comb_80065968.c"

void s_comb_80065BA0(s32 demo) {
}

#include "ovl/shared/s_comb_80065BA8.c"

#include "ovl/shared/s_comb_80065F5C.c"

#include "ovl/shared/s_comb_80069814.c"

#include "ovl/shared/s_comb_8006988C.c"

#include "ovl/shared/s_comb_800699A0.c"

#include "ovl/shared/s_comb_80069ACC.c"

INCLUDE_ASM("asm/ovl/free/nonmatchings/free", s_comb_80069CE0);

INCLUDE_ASM("asm/ovl/free/nonmatchings/free", s_comb_80069D40);

INCLUDE_ASM("asm/ovl/free/nonmatchings/free", s_comb_80069D84);

#include "ovl/shared/s_comb_80069E00.c"

#include "ovl/shared/s_comb_8006A1A0.c"

#include "ovl/shared/s_comb_8006A230.c"

#include "ovl/shared/s_comb_8006A288.c"

#include "ovl/shared/s_comb_8006A4F8.c"

#include "ovl/shared/s_comb_8006A740.c"

#include "ovl/shared/s_comb_8006A874.c"

#include "ovl/shared/s_comb_8006A8A8.c"

#include "ovl/shared/s_comb_8006A9EC.c"

#include "ovl/shared/s_comb_8006AB40.c"

#include "ovl/shared/s_comb_8006AB94.c"

#include "ovl/shared/s_comb_8006AC14.c"

#include "ovl/shared/s_comb_8006AC7C.c"

#include "ovl/shared/s_comb_8006AEEC.c"

#include "ovl/shared/s_comb_8006B2D0.c"

#include "ovl/shared/s_comb_8006B370.c"

#include "ovl/shared/s_comb_8006B528.c"

#include "ovl/shared/s_comb_8006B920.c"

#include "ovl/shared/s_comb_8006BB20.c"

#include "ovl/shared/s_comb_8006BB5C.c"

#include "ovl/shared/s_comb_8006BBB4.c"

#include "ovl/shared/s_comb_8006BC04.c"

#include "ovl/shared/s_comb_8006BC98.c"

#include "ovl/shared/s_comb_8006BCD4.c"

#include "ovl/shared/s_comb_8006BD38.c"

#include "ovl/shared/s_comb_8006BE3C.c"

#include "ovl/shared/s_free_8006CB5C.c"

#include "ovl/shared/s_comb_8006C2C8.c"

#include "ovl/shared/s_comb_8006C358.c"

#include "ovl/shared/s_comb_8006C8F8.c"

#include "ovl/shared/s_comb_8006CB0C.c"

#include "ovl/shared/s_comb_8006D400.c"

#include "ovl/shared/s_comb_8006D510.c"

#include "ovl/shared/s_comb_8006E230.c"

#include "ovl/shared/s_comb_8006E534.c"

#include "ovl/shared/s_comb_8006F13C.c"

#include "ovl/shared/s_comb_8006F494.c"

#include "ovl/shared/s_comb_8006FAAC.c"

#include "ovl/shared/s_comb_8006FB98.c"

#include "ovl/shared/s_comb_8006FC8C.c"

#include "ovl/shared/s_comb_8006FEE8.c"

#include "ovl/shared/s_comb_8007007C.c"

#include "ovl/shared/s_comb_800702F4.c"

#include "ovl/shared/s_comb_80070514.c"

#include "ovl/shared/s_comb_80070760.c"

#include "ovl/shared/s_comb_800709BC.c"

#include "ovl/shared/s_comb_80070C78.c"

#include "ovl/shared/s_comb_80070CC4.c"

#include "ovl/shared/s_comb_80070E10.c"

#include "ovl/shared/s_comb_80071348.c"

#include "ovl/shared/s_comb_80071A38.c"

#include "ovl/shared/s_comb_80072164.c"

#include "ovl/shared/s_comb_80072194.c"

#include "ovl/shared/s_comb_800722F8.c"

#include "ovl/shared/s_comb_800725EC.c"

#include "ovl/shared/s_comb_800728EC__comb.c"

#include "ovl/shared/s_comb_80073254__comb.c"

#include "ovl/shared/s_omt_80071CD0.c"

#include "ovl/shared/s_comb_8007379C.c"

INCLUDE_ASM("asm/ovl/free/nonmatchings/free", s_comb_80073AFC);

#include "ovl/shared/s_comb_80073F68.c"

#include "ovl/shared/s_comb_80074230.c"

#include "ovl/shared/s_comb_80074240.c"

#include "ovl/shared/s_comb_800743F0.c"

#include "ovl/shared/s_comb_80074750.c"

#include "ovl/shared/s_comb_80074D0C.c"

#include "ovl/shared/s_comb_80074D58.c"

#include "ovl/shared/s_comb_80074DB4.c"

#include "ovl/shared/s_comb_80074F6C.c"

#include "ovl/shared/s_comb_80074FD0.c"

#include "ovl/shared/s_comb_80075020.c"

#include "ovl/shared/s_comb_80075070.c"

#include "ovl/shared/s_comb_800751B0.c"

#include "ovl/shared/s_comb_800756DC.c"

#include "ovl/shared/s_comb_80075894.c"

#include "ovl/shared/s_comb_80075A48.c"

#include "ovl/shared/s_comb_80075A68.c"

#include "ovl/shared/s_comb_80075AFC.c"

#include "ovl/shared/s_bp_80073F74.c"

#include "ovl/shared/s_comb_80076088.c"

#include "ovl/shared/s_bp_800744DC.c"

#include "ovl/shared/s_bp_80074524.c"

#include "ovl/shared/s_comb_8007623C.c"

#include "ovl/shared/s_comb_800762C4.c"

#include "ovl/shared/s_comb_80076310.c"

#include "ovl/shared/s_free_80076A04.c"

#include "ovl/shared/s_free_80076C9C.c"

#include "ovl/shared/s_comb_8007676C.c"

#include "ovl/shared/s_comb_800767C4.c"

#include "ovl/shared/s_comb_80076814.c"

#include "ovl/shared/s_comb_80076864.c"

#include "ovl/shared/s_comb_80076AEC.c"

#include "ovl/shared/s_comb_80076C2C.c"

#include "ovl/shared/s_comb_80076D68.c"

#include "ovl/shared/s_comb_80076EF8.c"

#include "ovl/shared/s_comb_80076F58.c"

#include "ovl/shared/s_comb_80076FA0.c"

#include "ovl/shared/s_comb_8007715C.c"

#include "ovl/shared/s_comb_8007735C.c"

#include "ovl/shared/s_comb_80077548.c"

#include "ovl/shared/s_comb_80077764.c"

#include "ovl/shared/s_comb_80077EE4.c"

#include "ovl/shared/s_comb_80078054.c"

#include "ovl/shared/s_comb_80078470.c"

#include "ovl/shared/s_comb_80078560.c"

void s_comb_8007891C(s32 demo) {
}

#include "ovl/shared/s_comb_80078924.c"

#include "ovl/shared/s_comb_80078A7C.c"

#include "ovl/shared/s_comb_80078BFC.c"

#include "ovl/shared/s_comb_80078D80.c"

#include "ovl/shared/s_comb_80078FAC.c"

#include "ovl/shared/s_comb_80079B90.c"

#include "ovl/shared/s_comb_80079BB8.c"

#include "ovl/shared/s_comb_80079C84.c"

#include "ovl/shared/s_comb_8007A0DC.c"

#include "ovl/shared/s_comb_8007A104.c"

#include "ovl/shared/s_comb_8007A218.c"

#include "ovl/shared/s_comb_8007A648.c"

#include "ovl/shared/s_comb_8007ABC8.c"

#include "ovl/shared/s_comb_8007AC50.c"

#include "ovl/shared/s_comb_8007AC70.c"

#include "ovl/shared/s_comb_8007AF20.c"

#include "ovl/shared/s_comb_8007B0FC.c"

#include "ovl/shared/s_comb_8007B3A8.c"

#include "ovl/shared/s_comb_8007B5C0.c"

#include "ovl/shared/s_comb_8007BF24.c"

#include "ovl/shared/s_comb_8007C2FC.c"

#include "ovl/shared/s_comb_8007C550.c"

#include "ovl/shared/s_comb_8007C8E8.c"

#include "ovl/shared/s_comb_8007CD1C.c"

#include "ovl/shared/s_comb_8007D65C.c"

#include "ovl/shared/s_comb_8007D780.c"

#include "ovl/shared/s_comb_8007D96C.c"

#include "ovl/shared/s_comb_8007DBB8.c"

#include "ovl/shared/s_comb_8007DCE0.c"

#include "ovl/shared/s_comb_8007DD6C.c"

#include "ovl/shared/s_comb_8007DE04.c"

#include "ovl/shared/s_comb_8007DE98.c"

INCLUDE_ASM("asm/ovl/free/nonmatchings/free", s_comb_8007E048);

INCLUDE_ASM("asm/ovl/free/nonmatchings/free", s_comb_8007E174);

INCLUDE_ASM("asm/ovl/free/nonmatchings/free", s_comb_8007E198);

INCLUDE_ASM("asm/ovl/free/nonmatchings/free", s_comb_8007E6D4);

INCLUDE_ASM("asm/ovl/free/nonmatchings/free", s_comb_8007E728);

INCLUDE_ASM("asm/ovl/free/nonmatchings/free", s_comb_8007E918);

#include "ovl/shared/s_comb_8007E960.c"

#include "ovl/shared/s_comb_8007EA70.c"

#include "ovl/shared/s_comb_8007EAC8.c"

#include "ovl/shared/s_comb_8007F134.c"

#include "ovl/shared/s_comb_8007F280.c"

#include "ovl/shared/s_comb_8007F2D4.c"

#include "ovl/shared/s_comb_8007FAB8.c"

#include "ovl/shared/s_comb_80080068.c"

#include "ovl/shared/s_comb_800800B8.c"

#include "ovl/shared/s_comb_80080770.c"

#include "ovl/shared/s_comb_800807B4.c"

#include "ovl/shared/s_comb_80080808.c"

#include "ovl/shared/s_comb_800808C8.c"

#include "ovl/shared/s_comb_80080938.c"

#include "ovl/shared/s_comb_800809F4.c"

#include "ovl/shared/s_comb_80080AB0.c"

#include "ovl/shared/s_comb_80080D78.c"

#include "ovl/shared/s_comb_80080FD8.c"

#include "ovl/shared/s_comb_800810C4.c"

#include "ovl/shared/s_comb_80081184.c"

#include "ovl/shared/s_comb_80081270.c"

#include "ovl/shared/s_comb_800812E4.c"

#include "ovl/shared/s_comb_80089504.c"

#include "ovl/shared/s_comb_800896C0.c"

#include "ovl/shared/s_comb_80089C40.c"

#include "ovl/shared/s_comb_80089EB0.c"

#include "ovl/shared/s_comb_8008A50C.c"

#include "ovl/shared/s_comb_8008AB98.c"

#include "ovl/shared/s_comb_8008AFF8.c"

#include "ovl/shared/s_comb_8008B418.c"

#include "ovl/shared/s_comb_8008B604.c"

#include "ovl/shared/s_comb_8008B68C.c"

#include "ovl/shared/s_comb_8008B9DC.c"

#include "ovl/shared/s_comb_8008BAC8.c"

#include "ovl/shared/s_comb_8008C264.c"

#include "ovl/shared/s_comb_8008C29C.c"

#include "ovl/shared/s_comb_8008CEDC.c"

#include "ovl/shared/s_comb_8008D5B0.c"

#include "ovl/shared/s_comb_8008D91C.c"

#include "ovl/shared/s_comb_8008DB08.c"

#include "ovl/shared/s_comb_8008DECC.c"

#include "ovl/shared/s_comb_8008E988.c"

#include "ovl/shared/s_comb_8008EBB0.c"

#include "ovl/shared/s_comb_8008EE7C.c"

#include "ovl/shared/s_comb_8008F078.c"

#include "ovl/shared/s_comb_8008FE70.c"

#include "ovl/shared/s_comb_80090094.c"

#include "ovl/shared/s_comb_80090354.c"

#include "ovl/shared/s_comb_8009042C.c"

#include "ovl/shared/s_comb_80090750.c"

#include "ovl/shared/s_comb_80090920.c"

#include "ovl/shared/s_comb_80090DA4.c"

#include "ovl/shared/s_comb_800910E0.c"

#include "ovl/shared/s_comb_80091188.c"

#include "ovl/shared/s_comb_80091220.c"

#include "ovl/shared/s_comb_80091424.c"

#include "ovl/shared/s_comb_80091480.c"

#include "ovl/shared/s_comb_800915B0.c"

#include "ovl/shared/s_comb_80092084.c"

#include "ovl/shared/s_comb_800920FC.c"

#include "ovl/shared/s_comb_800922A8.c"

#include "ovl/shared/s_comb_80092DCC.c"

#include "ovl/shared/s_comb_80093894.c"

#include "ovl/shared/s_comb_80093F20.c"

#include "ovl/shared/s_comb_80094A30.c"

#include "ovl/shared/s_comb_80095448.c"

#include "ovl/shared/s_comb_80095510.c"

#include "ovl/shared/s_comb_80095520.c"

#include "ovl/shared/s_comb_80095530.c"

#include "ovl/shared/s_comb_80095588.c"

#include "ovl/shared/s_comb_800955F0.c"

#include "ovl/shared/s_comb_800956FC.c"

#include "ovl/shared/s_comb_80095AEC.c"

#include "ovl/shared/s_comb_80095C84.c"

#include "ovl/shared/s_comb_80095D20.c"

#include "ovl/shared/s_comb_80095E90.c"

#include "ovl/shared/s_comb_80095F24.c"

#include "ovl/shared/s_comb_80096070.c"

#include "ovl/shared/s_comb_800960E4.c"

#include "ovl/shared/s_comb_8009621C.c"

#include "ovl/shared/s_comb_8009624C.c"

#include "ovl/shared/s_comb_800962A0.c"

#include "ovl/shared/s_comb_80096410.c"

#include "ovl/shared/s_comb_80096580.c"

#include "ovl/shared/s_comb_800966A8.c"

#include "ovl/shared/s_comb_800967EC.c"

#include "ovl/shared/s_comb_800968B4.c"

#include "ovl/shared/s_comb_80096CF4.c"

#include "ovl/shared/s_comb_80096D78.c"

#include "ovl/shared/s_comb_80096DE8.c"

#include "ovl/shared/s_comb_80096FA8.c"

#include "ovl/shared/s_comb_80097074.c"

#include "ovl/shared/s_comb_8009711C.c"

#include "ovl/shared/s_comb_800971C0.c"

#include "ovl/shared/s_comb_800977A8.c"

#include "ovl/shared/s_comb_80097800.c"

#include "ovl/shared/s_comb_800978B0.c"

#include "ovl/shared/s_comb_8009797C.c"

#include "ovl/shared/s_comb_80097A18.c"

#include "ovl/shared/s_comb_80097B44.c"

#include "ovl/shared/s_comb_80097B98.c"

#include "ovl/shared/s_comb_80097C3C.c"

typedef struct {
    s32 unk0;
    u8 *unk4;
} S8006BB20;
extern u32 *StartSign_Draw(u8 *, u32 *, s32, s32);

void Hud_DrawStartSign(S8006BB20 *a, s32 arg1, s32 arg2) {
    g_NextPrim = StartSign_Draw(a->unk4 + 0xC, g_NextPrim, arg1, arg2);
}

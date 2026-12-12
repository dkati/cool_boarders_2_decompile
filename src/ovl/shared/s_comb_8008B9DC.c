/* for: bp comb free hp main_sel mode_sel omt tm vs */
typedef struct {
    u8 uv[2][4];
} S8008B9DC;
extern S8008B9DC sd_comb_80099B54;
extern void *func_80012AE8();
extern void *func_80012B6C();

#ifdef OVL_MAIN_SEL
#define ARROWS_PAGE 0x1D
#elif defined(OVL_MODE_SEL)
#define ARROWS_PAGE 8
#else
#define ARROWS_PAGE 0x17
#endif

/* Two 16x16 sprites side by side, w apart, centred on x */
void *s_comb_8008B9DC(u32 *ot, void *p, s32 x, s32 y, s32 w) {
    S8008B9DC t = sd_comb_80099B54;
    s32 i;

    x = x - w / 2 - 8;
    for (i = 0; i < 2; i++) {
        p = func_80012AE8(ot, p, x, y, t.uv[i], 0x80);
        x += w;
    }
    return func_80012B6C(ot, p, ARROWS_PAGE);
}
#undef ARROWS_PAGE

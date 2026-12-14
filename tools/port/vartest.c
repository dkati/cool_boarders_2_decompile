/* Test of the game's variables in the PC program (port/vars.c with its generated tables), of calls between its stacks
 * and of the library functions: sh tools/port/vartest.sh, after port/build.sh. Needs the files of disc/. */
#include "../../port/vars.c"
#include "lib.h"
#include <stdlib.h>
#define RECT W_RECT
#define DISPENV_
#include <windows.h>
#undef RECT
static struct { const char *n; u32 at, size; } blobs[] = {
    {"main",0x80010000u,264192},
    {"init",0x8005AB68u,19496},
    {"mode_sel",0x8005AB68u,164120},
    {"main_sel",0x8005AB68u,139850},
    {"bp",0x8005AB68u,283488},
    {"comb",0x8005AB68u,308128},
    {"ending",0x8005AB68u,108172},
    {"free",0x8005AB68u,299608},
    {"hp",0x8005AB68u,266504},
    {"omt",0x8005AB68u,267712},
    {"sbc1",0x8005AB68u,221832},
    {"sbc2",0x8005AB68u,265768},
    {"tm",0x8005AB68u,291432},
    {"vs",0x8005AB68u,297720},
};
extern CPU *rt_cpu; extern u32 rt_host_esp;
u32 rt_enter_c(void *fn, const uptr *args);
u32 rt_call_on_stack(void *fn, const uptr *args, u32 top);
static int bad;
static void chk(int ok, const char *w) { if (!ok) { bad++; printf("BAD %s\n", w); } }
static void names(const char *block, const char *label, u8 *at, int n) { printf("%s %s:", block, label); for (int i = 0; i < n; i++) printf(" [%s]", ((char **)at)[i]); printf("\n"); }
extern u8 bp_at_80097D30[], bp_at_80097D64[], hp_at_80093BCC[], main_at_80047DC4[], main_at_80047D5C[], init_at_8005F280[], main_at_80010E90[], main_at_800478D4[], sbc2_at_8008E7A8[], mode_sel_at_80071490[];
static uptr f16(uptr a,uptr b,uptr c,uptr d,uptr e,uptr f,uptr g,uptr h,uptr i,uptr j,uptr k,uptr l,uptr m,uptr n,uptr o,uptr p)
{ uptr sp = (uptr)&a; chk(sp - (uptr)game_stack < GAME_STACK, "on the game's stack"); chk(((uptr)__builtin_frame_address(0) & 15) == 0, "aligned");
  volatile double z = a * 1.5; (void)z; return a+2*b+3*c+4*d+5*e+6*f+7*g+8*h+9*i+10*j+11*k+12*l+13*m+14*n+15*o+16*p; }
void gm_Heap_Init(s32, s32); void *gm_Heap_Alloc(u32); void *gm_Heap_AllocHigh(s32); s32 gm_Heap_Free(void *); void *gm_Heap_Resize(void *, u32);
static uptr heap(void)
{
    gm_Heap_Init(0x80100004, 0x80110000);
    u8 *p[40]; u32 seed = 1; memset(p, 0, sizeof p); int sz[40];
    for (int r = 0; r < 20000; r++) {
        seed = seed * 1103515245 + 12345; int i = (seed >> 16) % 40;
        if (p[i]) { for (int k = 0; k < sz[i]; k++) if (p[i][k] != (u8)(i * 7 + 1)) { chk(0, "heap data"); return 0; } gm_Heap_Free(p[i]); p[i] = 0; }
        else { sz[i] = (seed >> 8) % 900 + 1; p[i] = r & 1 ? gm_Heap_AllocHigh(sz[i]) : gm_Heap_Alloc(sz[i]); chk(((uptr)p[i] & 15) == 0 && (uptr)p[i] > 0x80100000 && (uptr)p[i] + sz[i] <= 0x80110000, "heap place"); memset(p[i], i * 7 + 1, sz[i]); }
    }
    for (int i = 0; i < 40; i++) if (p[i]) gm_Heap_Free(p[i]);
    void *a = gm_Heap_Alloc(0x110000 - 0x100010 - 32); chk(a != 0, "heap is whole again"); gm_Heap_Free(a);
    return 5;
}
/* through the generated bridges: game C -> port/ */
typedef struct { u32 length; u32 *org; u32 offset, point; u32 *tag; } OT;
uptr ending_c_GsClearOt(); uptr bp_c_InitClip(); uptr bp_c_Clip3FP(); uptr bp_c_ClearOTagR();  uptr bp_c_strlen(); uptr gm_strlen();
static uptr bridges(void)
{
    u32 table[16]; OT ot; memset(&ot, 0xEE, sizeof ot);
    ot.length = 4; ot.org = table; ending_c_GsClearOt(3, 7, &ot);
    chk(ot.tag == table + 15 && ot.offset == 3 && ot.point == 7, "GsClearOt");
    chk((table[15] & 0xFFFFFF) == ((uptr)&table[14] & 0xFFFFFF) && link_ptr(table[15]) == &table[14], "links");
    s16 m[16] = {4096,0,0,0,4096,0,0,0,4096}; u8 ev[0x2C * 20]; void *list[20]; memset(list, 0xEE, sizeof list);
    pc_SetRotMatrix((u32)(uptr)m); pc_SetTransMatrix((u32)(uptr)m);
    pc_SetGeomScreen(256);
    bp_c_InitClip(ev, 320, 240, 256, 64, 30000);
    s16 a[4] = {-100,-100,400}, b[4] = {5000,0,400}, c[4] = {0,100,400};
    int n = (int)bp_c_Clip3FP(a, b, c, list);
    printf("clipped triangle: %d corners:", n);
    for (int i = 0; i < n; i++) { chk((u8 *)list[i] >= ev && (u8 *)list[i] < ev + sizeof ev, "clip list"); s16 *q = (s16 *)list[i]; printf(" (%d %d %d)", q[0], q[1], q[2]); }
    printf("\n"); chk(n == 4, "clip corners");
    return 9;
}
void t_install(void); void t_host(void (*)(void));
static uptr jump(void)
{
    char text[] = "eleven char";
    unsigned (*f)(char *) = (void *)0x800449B8u;
    return f(text);
}
static uptr print(void) { char b[9000]; sprintf(b, "%s %d %f", "text", 5, 2.5); chk(!strcmp(b, "text 5 2.500000"), "C library on the game's stack"); FILE *f = fopen("disc/BP.BIN", "rb"); chk(f && fread(b, 1, 9000, f) == 9000, "file on the game's stack"); fclose(f); fprintf(stderr, "printed on the game's stack\n"); return 1; }
static uptr crash(void) { volatile char big[20000]; for (int i = 0; i < 20000; i++) big[i] = i; *(volatile int *)4 = big[5]; return 0; }
static int want_crash;
static void on_host(void)
{
    static const uptr none[16];
    NT_TIB *t = (void *)NtCurrentTeb(); uptr sp = (uptr)__builtin_frame_address(0);
    chk(sp < (uptr)t->StackBase && sp > (uptr)t->StackLimit && sp >> 28 == 6, "Windows knows the stack");
    chk(rt_enter_c((void *)jump, none) == 11, "jump to a PS1 address");
    rt_enter_c((void *)print, none);
    char now[32]; SYSTEMTIME st; GetLocalTime(&st); GetTimeFormatA(LOCALE_USER_DEFAULT, 0, &st, 0, now, 32); /* a DLL on this stack */
    if (want_crash) rt_enter_c((void *)crash, none);
}
int main(int argc, char **argv)
{
    want_crash = argc > 1; t_install();
    static CPU cpu; rt_cpu = &cpu; static const uptr none[16];
    chk(VirtualAlloc((void *)0x80000000u, 0x200000, MEM_RESERVE|MEM_COMMIT, PAGE_READWRITE) != 0, "ram"); chk(VirtualAlloc((void *)0x1F800000u, 0x10000, MEM_RESERVE|MEM_COMMIT, PAGE_READWRITE) != 0, "scratch");
    static u8 buf[0x200000]; int np = 0, nz = 0, other = 0;
    for (int b = 0; b < var_block_count; b++) {
        char path[99]; sprintf(path, b ? "disc/%s.BIN" : "disc/SCUS_943.58", blobs[b].n); FILE *f = fopen(path, "rb"); if (!b) fseek(f, 2048, SEEK_SET); u32 n = fread(buf, 1, sizeof buf, f); fclose(f);
        const VarBlock *v = &var_blocks[b]; chk(!strcmp(v->name, blobs[b].n), "order");
        if (!b) { if (n > v->size) n = v->size; vars_start(buf, blobs[b].at, n); }
        else { memcpy((void *)(uptr)blobs[b].at, buf, n); memcpy(v->at, rt_ptr(v->start, 4), v->size); fix_pointers(v); }
        for (int i = 0; i < v->moved_count; i++) for (int k = 0; k < v->moved[i].part_count; k++) if (!v->moved[i].parts[k].size) {
            uptr p = *(uptr *)(v->moved[i].at + v->moved[i].parts[k].to); np++;
            if (!p) nz++; else if (p >> 28 != 6) { other++; printf("%s %08X+%X -> %p\n", v->name, v->moved[i].addr, v->moved[i].parts[k].from, (void *)p); }
            else { int in = 0; for (int q = 0; q < var_block_count; q++) { if (p - (uptr)var_blocks[q].at < var_blocks[q].size) in = 1; for (int z = 0; z < var_blocks[q].moved_count; z++) if (p - (uptr)var_blocks[q].moved[z].at < 2 * var_blocks[q].moved[z].size) in = 1; } chk(in, "pointer leads to a variable"); } }
        if (!strcmp(v->name, "bp")) names("bp", "grabs", bp_at_80097D30, 13), names("bp", "flips", bp_at_80097D64, 6);
        if (!strcmp(v->name, "hp")) names("hp", "flips", hp_at_80093BCC, 6);
        if (!strcmp(v->name, "init")) names("init", "files", init_at_8005F280, 5);
        if (!b) names("main", "courses", main_at_80047DC4, 13), names("main", "demos", main_at_80047D5C, 3), names("main", "files", main_at_80010E90, 10);
    }
    printf("%d pointers, %d empty, %d elsewhere\n", np, nz, other);
    const uptr args[16] = {1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16};
    cpu.r[29] = (u32)(uptr)game_stack + GAME_STACK;
    chk(rt_enter_c((void *)f16, args) == 1496, "16 arguments");
    chk(rt_call_on_stack((void *)f16, args, cpu.r[29]) == 1496, "stack");
    /* as in the game: the program itself on its own stack, the game's C code on the game's */
    chk(rt_enter_c((void *)heap, none) == 5, "heap");
    chk(rt_enter_c((void *)bridges, none) == 9, "bridges");
    t_host(on_host);
    printf("%d wrong\n", bad); return bad != 0;
}

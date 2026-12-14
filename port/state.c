/* Save state (F2) and load state (F3): the game as it is at one vertical blank, in saves/state.bin.
 *
 * The program, the PS1's memory and the stacks are always at the same addresses, so a state is simply a copy of
 * memory: the PS1's, all variables of the game and of the files in port/ that take the PS1's place, and the stack
 * the code runs on. Loading copies it back and goes on from where the saved game was, in the same run of the
 * program or a later one. It has addresses of code, so it is only good for the very same program.
 *
 * What belongs to Windows or to the player's files must not be in it. build.sh links the files that have only such
 * things behind state_end.c; in the other files such a variable is PC_OWN (runtime.h). */
#include "runtime.h"
#include <windows.h>
#include <direct.h>
#include <stdio.h>
#include <stdlib.h>

#define FOLDER "saves"
enum { NO_RAM = 0x10000, NO_RAM_END = 0x50000 }; /* the main program's place, which nothing may touch (load_exe) */
enum { STACK_PIECE = 5, PIECES, VIDEO = 3 };

extern char state_data_begin[], state_data_end[], state_bss_begin[], state_bss_end[];
extern char __ImageBase[];
extern volatile int state_wanted;      /* platform.c: 1 save, 2 load */
void plat_message(const char *text);
u32 host_stack_end(void);              /* runtime.c */
void sound_hold(int on);               /* sound.c */
void sound_state_loaded(void);
void video_state(int *v, int loaded);  /* video.c */
int mc_busy(void);                     /* memcard.c */

typedef struct {
    char mark[8];
    u64 program;      /* which one */
    u32 at[PIECES], size[PIECES];
    u32 sp, bytes;    /* of all pieces */
    int video[VIDEO];
} Head;

typedef struct { u64 to, from, size; } Copy; /* as the assembly code below has it */

static Head head;
static char path[260], path_new[270];
static u8 *image; /* the pieces, one after the other */

/* The same for the same code at the same places */
static u64 program_mark(void)
{
    static u64 h;
    if (h)
        return h;
    const IMAGE_NT_HEADERS *nt = (const void *)(__ImageBase + ((const IMAGE_DOS_HEADER *)(const void *)__ImageBase)->e_lfanew);
    const IMAGE_SECTION_HEADER *s = IMAGE_FIRST_SECTION(nt);
    h = 0xCBF29CE484222325u;
    for (int i = 0; i < nt->FileHeader.NumberOfSections; i++)
        if (!memcmp(s[i].Name, ".text", 6))
            for (u32 k = 0; k + 8 <= s[i].Misc.VirtualSize; k += 8) {
                u64 v;
                memcpy(&v, __ImageBase + s[i].VirtualAddress + k, 8);
                h = (h ^ v) * 0x100000001B3u;
                h ^= h >> 29;
            }
    const uptr places[] = {(uptr)state_data_begin, (uptr)state_data_end, (uptr)state_bss_begin, (uptr)state_bss_end};
    for (int i = 0; i < 4; i++)
        h = (h ^ places[i]) * 0x100000001B3u;
    return h;
}

static void set_places(Head *p, u32 sp)
{
    const u32 from[PIECES] = {0x80000000u, 0x80000000u + NO_RAM_END, 0x1F800000u, (u32)(uptr)state_data_begin,
                              (u32)(uptr)state_bss_begin, sp};
    const u32 to[PIECES] = {0x80000000u + NO_RAM, 0x80000000u + RAM_SIZE, 0x1F800400u, (u32)(uptr)state_data_end,
                            (u32)(uptr)state_bss_end, host_stack_end()};
    memset(p, 0, sizeof *p);
    memcpy(p->mark, "CB2STATE", 8);
    p->program = program_mark();
    p->sp = sp;
    for (int i = 0; i < PIECES; i++) {
        p->at[i] = from[i];
        p->size[i] = to[i] - from[i];
        p->bytes += p->size[i];
    }
}

/* state_point(way) keeps the registers on the stack and calls state_work; so its return is a place where a saved
 * game can go on: state_go copies the pieces and returns from there, with 1. state_go uses no stack itself, as the
 * stack is one of the pieces */
int state_point(int way);
void state_go(const Copy *list, u64 count, u64 sp) __attribute__((noreturn));
__asm__(".text\n"
        ".globl state_point\n"
        "state_point:\n"
        "    pushq %rbp\n    pushq %rbx\n    pushq %rdi\n    pushq %rsi\n"
        "    pushq %r12\n    pushq %r13\n    pushq %r14\n    pushq %r15\n"
        "    subq $168, %rsp\n"
        "    movaps %xmm6, (%rsp)\n    movaps %xmm7, 16(%rsp)\n    movaps %xmm8, 32(%rsp)\n"
        "    movaps %xmm9, 48(%rsp)\n    movaps %xmm10, 64(%rsp)\n    movaps %xmm11, 80(%rsp)\n"
        "    movaps %xmm12, 96(%rsp)\n    movaps %xmm13, 112(%rsp)\n    movaps %xmm14, 128(%rsp)\n"
        "    movaps %xmm15, 144(%rsp)\n"
        "    movq %rsp, %rdx\n"
        "    subq $32, %rsp\n"
        "    call state_work\n"
        "    addq $32, %rsp\n"
        "state_on:\n"
        "    movaps (%rsp), %xmm6\n    movaps 16(%rsp), %xmm7\n    movaps 32(%rsp), %xmm8\n"
        "    movaps 48(%rsp), %xmm9\n    movaps 64(%rsp), %xmm10\n    movaps 80(%rsp), %xmm11\n"
        "    movaps 96(%rsp), %xmm12\n    movaps 112(%rsp), %xmm13\n    movaps 128(%rsp), %xmm14\n"
        "    movaps 144(%rsp), %xmm15\n"
        "    addq $168, %rsp\n"
        "    popq %r15\n    popq %r14\n    popq %r13\n    popq %r12\n"
        "    popq %rsi\n    popq %rdi\n    popq %rbx\n    popq %rbp\n"
        "    ret\n"
        ".globl state_go\n"
        "state_go:\n"
        "    movq %rcx, %r9\n"
        "    cld\n"
        "1:  movq (%r9), %rdi\n"
        "    movq 8(%r9), %rsi\n"
        "    movq 16(%r9), %rcx\n"
        "    rep movsb\n"
        "    addq $24, %r9\n"
        "    decq %rdx\n"
        "    jnz 1b\n"
        "    movq %r8, %rsp\n"
        "    movl $1, %eax\n"
        "    jmp state_on\n");

__attribute__((used)) int state_work(int way, u64 sp)
{
    static Copy list[PIECES];
    if (way == 1)
        set_places(&head, (u32)sp);
    if (way == 1 && !(image = malloc(head.bytes)))
        return 0;
    u32 done = 0;
    for (int i = 0; i < PIECES; i++) {
        if (way == 1)
            memcpy(image + done, (void *)(uptr)head.at[i], head.size[i]);
        list[i] = (Copy){head.at[i], (uptr)image + done, head.size[i]};
        done += head.size[i];
    }
    if (way == 2)
        state_go(list, PIECES, head.sp);
    return 0;
}

/* First a file beside it: if the disk is full, the state from before is still there */
static int write_file(void)
{
    _mkdir(FOLDER);
    snprintf(path_new, sizeof path_new, "%s.new", path);
    FILE *f = fopen(path_new, "wb");
    if (!f)
        return 0;
    int good = fwrite(&head, sizeof head, 1, f) == 1 && fwrite(image, 1, head.bytes, f) == head.bytes;
    good = !fclose(f) && good;
    good = good && MoveFileExA(path_new, path, MOVEFILE_REPLACE_EXISTING);
    if (!good)
        remove(path_new);
    return good;
}

static const char *read_file(void) /* what is wrong, or NULL */
{
    Head here;
    FILE *f = fopen(path, "rb");
    if (!f)
        return "No saved state";
    int good = fread(&head, sizeof head, 1, f) == 1 && !memcmp(head.mark, "CB2STATE", 8);
    if (good && head.program != program_mark()) {
        fclose(f);
        return "The saved state is from another version of the game";
    }
    if (good) {
        set_places(&here, head.sp);
        good = head.size[STACK_PIECE] < 16u << 20 && !memcmp(here.at, head.at, sizeof here.at) &&
               !memcmp(here.size, head.size, sizeof here.size) && here.bytes == head.bytes;
    }
    good = good && (image = malloc(head.bytes)) && fread(image, 1, head.bytes, f) == head.bytes && fgetc(f) == EOF;
    fclose(f);
    if (good)
        return NULL;
    free(image);
    image = NULL;
    return "The saved state is damaged";
}

/* After each vertical blank (overrides.c). Not from within plat_frame: GCC keeps addresses of Windows' functions in
 * registers there, and those are others after Windows has started again */
__attribute__((noinline)) void state_frame(void)
{
    const char *message = NULL;
    int way = state_wanted;
    if (!way)
        return;
    state_wanted = 0;
    const char *e = getenv("CB2_STATE"); /* another file (tests) */
    snprintf(path, sizeof path, "%s", e ? e : FOLDER "/state.bin");
    if (mc_busy()) /* the file on the card would stay half written */
        message = "Not while the memory card is in use";
    else if (way == 2)
        message = read_file();
    if (message) {
        plat_message(message);
        return;
    }
    int video[VIDEO];
    video_state(video, 0);
    sound_hold(1);
    int loaded = state_point(way); /* from here on the variables on the stack can be those of the saved game */
    sound_hold(0);
    if (loaded) {
        sound_state_loaded();
        video_state(head.video, 1);
        message = "State loaded";
    } else {
        memcpy(head.video, video, sizeof video);
        message = image && write_file() ? "State saved" : "The state could not be saved";
    }
    free(image);
    image = NULL;
    plat_message(message);
}

/* Coverage hook: lists every hand-decompiled C function that was called.
   Linked only by tools/port/coverage.sh. */
#include <stdio.h>
#include <stdlib.h>
#define N 65536
static void *seen[N];
static unsigned cnt[N];
static int ready;
extern void (*rt_exit_hook)(void);
__attribute__((no_instrument_function)) static void dump(void) {
    FILE *f = fopen(getenv("CB2_COVER") ? getenv("CB2_COVER") : "build/port/cover.txt", "w");
    int i;
    if (!f) return;
    for (i = 0; i < N; i++) if (seen[i]) fprintf(f, "0x%lx %u\n", (unsigned long)seen[i], cnt[i]);
    fclose(f);
}
__attribute__((no_instrument_function)) void __cyg_profile_func_enter(void *fn, void *site) {
    unsigned h = ((unsigned long)fn >> 2) * 2654435761u >> 16;
    if (!ready) { ready = 1; rt_exit_hook = dump; }
    while (seen[h] && seen[h] != fn) h = (h + 1) & (N - 1);
    seen[h] = fn; cnt[h]++;
}
__attribute__((no_instrument_function)) void __cyg_profile_func_exit(void *fn, void *site) {}

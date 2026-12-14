/* Save states: what a race tells state.c (also included by src/ovl/shared/Race_Loop.c) */
#ifndef STATE_H
#define STATE_H
typedef struct {
    const char *name;
    void *at;
    int size, kind; /* STATE_SIZE: the size of a structure, which must be the same */
} StateVar;
enum { STATE_VALUE, STATE_SIZE };
#define STATE_VAR(v) {#v, &(v), sizeof(v), STATE_VALUE}
#endif

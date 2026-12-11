/* GTE (geometry coprocessor). For now only its registers are kept; the
 * commands (RTPS, NCLIP, ...) are implemented in a later step. */
#include "runtime.h"
#include <stdio.h>

static u32 gte_data[32], gte_ctrl[32];

u32 gte_read_data(CPU *c, int reg)
{
    (void)c;
    return gte_data[reg];
}

u32 gte_read_ctrl(CPU *c, int reg)
{
    (void)c;
    return gte_ctrl[reg];
}

void gte_write_data(CPU *c, int reg, u32 v)
{
    (void)c;
    gte_data[reg] = v;
}

void gte_write_ctrl(CPU *c, int reg, u32 v)
{
    (void)c;
    gte_ctrl[reg] = v;
}

void gte_command(CPU *c, u32 op)
{
    static int warned;
    (void)c;
    if (!warned++)
        fprintf(stderr, "gte: command %07X not implemented yet\n", op);
}

/* PC replacements for functions inside overlays (port/overrides.txt lines of the
 * form overlay:function). */
#include "runtime.h"
#include <stdlib.h>


/* MODE_SEL: play movie a0 (intro). Skipped: returns 0 like a finished movie. */
void ovr_mode_sel_func_800681B0(CPU *c)
{
    c->r[2] = 0;
}

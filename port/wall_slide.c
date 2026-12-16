/* Off a wall. When a step on the ground would cross a wall, the game takes the whole step back and only turns the
 * speed along the wall (Rider_MoveOnGround, Rider_SlideAlong). He is left touching it, so where the slope leans into
 * the wall each new step crosses it again, and he stays there however fast he goes. The PS1 also stops him dead each
 * time he touches a wall again before he lands; there only a jump frees him. Here the wall he slid along is kept, and
 * the step taken back puts him a little off it, on his side: the next step goes along the wall. Not in the half pipe,
 * where it is all walls. */
#include <math.h>
#include <stdint.h>

typedef int32_t s32;

enum { OFF = 16 }; /* how far from the wall, in the course's units: a step is about 60 at a slow speed */

static s32 wall_x, wall_z, slid;

/* The game has slid the rider along the wall going x, z (Rider_SlideAlong.inc) */
void port_wall_slid(s32 x, s32 z)
{
    wall_x = x;
    wall_z = z;
    slid = 1;
}

/* A new step: no wall yet */
void port_wall_forget(void) { slid = 0; }

/* The step dx, dz was taken back at the wall just slid along: pos (x, y, z) a little off it, against the step */
void port_wall_step_off(s32 *pos, s32 dx, s32 dz)
{
    double nx = -(double)wall_z, nz = (double)wall_x, len = sqrt(nx * nx + nz * nz);

    if (!slid || len < 1)
        return;
    slid = 0;
    nx /= len;
    nz /= len;
    if (nx * dx + nz * dz > 0) {
        nx = -nx;
        nz = -nz;
    }
    pos[0] += (s32)lround(nx * OFF);
    pos[2] += (s32)lround(nz * OFF);
}

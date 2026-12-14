/* controller.c: the game controllers. Each button has the bit of its place on the PS1 pad, pressed = 1; bit 16 is
 * the touchpad's button, bits 20 to 23 are the left stick up, right, down, left. What they do: controls.h */
#pragma once
#include <stdint.h>
enum { PAD_SLOTS = 8 };
void read_controllers(uint32_t buttons[PAD_SLOTS], const char *names[PAD_SLOTS]); /* name NULL = there is none */

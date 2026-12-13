/* controller.c: the game controllers, with the bits of the PS1 pad, pressed = 1 */
#pragma once
enum { PAD_SLOTS = 8 };
void read_controllers(u16 buttons[PAD_SLOTS], const char *names[PAD_SLOTS], int *faster); /* faster: the button
                                                                                              for fast forward */

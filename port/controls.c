/* What the keys and the controllers' buttons do (controls.h). The game and the workshop share it */
#include <windows.h>
#include "controls.h"

#define CODE(name, vk, text) vk,
const unsigned char key_codes[KEYS] = {0, KEY_LIST(CODE)};
#define BIT(name, bit, sony, xbox, brief) bit,
const unsigned char pad_bits[PAD_BUTTONS] = {0, PAD_LIST(BIT)};
#define DOES(name, bit, key) bit,
static const unsigned char does[CONTROLS] = {CONTROL_LIST(DOES)};

static uint16_t give(uint32_t b, int *faster)
{
    *faster |= (int)(b >> 16 & 1);
    return (uint16_t)b;
}

uint16_t controls_keys(int *faster)
{
    uint32_t b = 0;
    for (int i = 0; i < CONTROLS; i++) {
        int vk = key_codes[opt_keys[i]];
        if (vk && (GetAsyncKeyState(vk) & 0x8000) && !(vk == VK_TAB && (GetAsyncKeyState(VK_MENU) & 0x8000)))
            b |= 1u << does[i];
    }
    return give(b, faster);
}

uint16_t controls_pad(uint32_t pad, int *faster)
{
    uint32_t b = pad >> 16 & 0xF0; /* the left stick always steers */
    for (int i = 0; i < CONTROLS; i++)
        if (opt_pads[i] != B_none && (pad >> pad_bits[opt_pads[i]] & 1))
            b |= 1u << does[i];
    return give(b, faster);
}

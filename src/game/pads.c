/* The controllers: buttons, analog sticks and vibration. Part of src/game.c. */

#ifdef NON_MATCHING
/* NON_MATCHING: works like the original (used by the PC build) but does not yet
   compile to the same bytes; the matching build uses the assembly. */
/* Pad_Init - controller init. NEAR MATCH (same size).
 * Only the constant/store schedule differs: the original loads 0x80 into v1 and
 * 0x18 into v0 up front, stores the 0x18 pair, then the 0x80 chain
 * (FC4, FC2, FCC, FCA, FD2), then 0x60. Tried all orders of the three chains
 * (27-30 diff lines each). */
/* Controller init: clear the send buffers, set default analog calibration
   (centre 0x80, dead zone 0x18, range 0x60; negCon twist and buttons), start pads */
void Pad_Init(void) {
    s32 i;

    for (i = 0; i < 0x22; i++) {
        ((u8 *)&g_PadSent[0])[i] = 0;
        ((u8 *)&g_PadSent[1])[i] = 0;
    }
    g_SetupBlock.sticks[0].dead = g_SetupBlock.sticks[1].dead = 0x18;
    g_SetupBlock.twistCenter = g_SetupBlock.sticks[1].center[0] = g_SetupBlock.sticks[1].center[1] = g_SetupBlock.sticks[0].center[0] = g_SetupBlock.sticks[0].center[1] = 0x80;
    g_SetupBlock.sticks[0].range = g_SetupBlock.sticks[1].range = 0x60;
    g_SetupBlock.twistRange = 0x64;
    g_SetupBlock.twistButtons.min = g_SetupBlock.twistDead = 8;
    g_SetupBlock.twistButtons.range = 0xC8;
    InitPAD((char *)&g_PadReceived[0], 0x22, (char *)&g_PadReceived[1], 0x22);
    SendPAD((char *)&g_PadSent[0], 0x22, (char *)&g_PadSent[1], 0x22);
    StartPAD();
}
#else
INCLUDE_ASM("asm/nonmatchings/game", Pad_Init);
#endif

/* Read pad `port`: its buttons (1 = pressed), or 0xFFFF0000 if no valid data.
   If info is given it gets the 4 analog (or mouse) bytes and, at [4], the pad type. */
u32 Pad_Read(s32 port, u8 *info) {
    u32 buttons;
    u32 old;

    if (g_PadReceived[port].status == 0) {
        if (info != NULL) {
            info[4] = g_PadReceived[port].type;
        }
        if (g_PadReceived[port].type == 0x41 || g_PadReceived[port].type == 0x53 ||
            g_PadReceived[port].type == 0x73) {
            buttons = ~((g_PadReceived[port].buttons[0] << 8) | g_PadReceived[port].buttons[1]) & 0xFFFF;
        } else {
            buttons = 0;
        }
        switch (g_PadReceived[port].type) {
            case 0x53:
                /* analog joystick: move the extra buttons to their digital places */
                old = buttons;
                if (info != NULL) {
                    info[0] = g_PadReceived[port].analog[0];
                    info[1] = g_PadReceived[port].analog[1];
                    info[2] = g_PadReceived[port].analog[2];
                    info[3] = g_PadReceived[port].analog[3];
                }
                buttons &= 0xFF61;
                buttons |= (old & 4) << 5;
                buttons |= (old & 0xA) << 1;
                buttons |= (old & 0x10) >> 1;
                old &= 0x80;
                old >>= 6;
                buttons |= old;
                break;
            case 0x73:
                if (info != NULL) {
                    info[0] = g_PadReceived[port].analog[0];
                    info[1] = g_PadReceived[port].analog[1];
                    info[2] = g_PadReceived[port].analog[2];
                    info[3] = g_PadReceived[port].analog[3];
                }
                break;
            case 0x12:
                if (info != NULL) {
                    info[0] = g_PadReceived[port].analog[0];
                    info[1] = g_PadReceived[port].analog[1];
                    info[2] = ~g_PadReceived[port].buttons[0];
                    buttons &= ~3;
                    info[3] = ~g_PadReceived[port].buttons[1];
                }
                break;
            case 0x41:
            default:
                if (info != NULL) {
                    info[0] = 0;
                    info[1] = 0;
                    info[2] = 0;
                    info[3] = 0;
                }
                break;
        }
    } else {
        buttons = 0xFFFF0000;
        if (info != NULL) {
            info[0] = 0;
            info[1] = 0;
            info[2] = 0;
            info[3] = 0;
            info[4] = 0;
        }
    }
    return buttons;
}

/* Controllers that shake: g_ShakeFrames says for how many frames more */
void Pad_ClearShake(void) {
    g_ShakeFrames[0] = 0;
    g_ShakeFrames[1] = 0;
}

/* Shake controller `index` for `value` frames; returns what was left of the last time */
s32 Pad_Shake(s32 index, s32 value) {
    s32 old = g_ShakeFrames[index];

    g_ShakeFrames[index] = value;
    return old;
}

/* Once a frame: switch the motors of both controllers on or off */
void Pad_UpdateShake(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (--g_ShakeFrames[i] >= 0) {
            g_PadSent[i].unk0 = 1;
            g_PadSent[i].unk1 = 0x40;
            g_PadSent[i].unk2 = 1;
        } else {
            g_PadSent[i].unk0 = 1;
            g_PadSent[i].unk1 = 0x40;
            g_PadSent[i].unk2 = 0;
            g_ShakeFrames[i] = 0;
        }
    }
}

/* Switch both motors off */
void Pad_StopShake(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        g_PadSent[i].unk0 = 1;
        g_PadSent[i].unk1 = 0x40;
        g_PadSent[i].unk2 = 0;
        g_ShakeFrames[i] = 0;
    }
}

/* Convert raw analog pad bytes `in` into calibrated values in `out`:
   sticks to -128..127 around the centre, negCon buttons to 0..255 */
void Pad_Calibrate(u8 *in, u8 *out) {
    s32 i;
    s16 v;
    s16 neg;
    s16 d;

    switch (in[4]) {
        case 0x53:
        case 0x73:
            for (i = 0; i < 4; i++) {
                v = in[i] - g_SetupBlock.sticks[i / 2].center[i % 2];
                if (v < 0) {
                    v = -v;
                    neg = -1;
                } else {
                    neg = 0;
                }
                d = v - g_SetupBlock.sticks[i / 2].dead;
                v = 0;
                if (d >= 0) {
                    if (g_SetupBlock.sticks[i / 2].range < d) {
                        v = 0x7F;
                    } else {
                        v = d * 0x7F / g_SetupBlock.sticks[i / 2].range;
                    }
                }
                out[i] = neg ? -v - 0x80 : v - 0x80;
            }
            break;
        case 0x23:
            v = in[0] - g_SetupBlock.twistCenter;
            if (v < 0) {
                v = -v;
                neg = -1;
            } else {
                neg = 0;
            }
            d = v - g_SetupBlock.twistDead;
            v = 0;
            if (d >= 0) {
                if (g_SetupBlock.twistRange < d) {
                    v = 0x7F;
                } else {
                    v = d * 0x7F / g_SetupBlock.twistRange;
                }
            }
            if (neg) {
                out[0] = -v - 0x80;
            } else {
                out[0] = v - 0x80;
            }
            for (i = 1; i < 4; i++) {
                d = in[i] - g_SetupBlock.twistButtons.min;
                if (d < 0) {
                    out[i] = 0;
                } else if (g_SetupBlock.twistButtons.range < d) {
                    out[i] = 0xFF;
                } else {
                    out[i] = d * 0xFF / g_SetupBlock.twistButtons.range;
                }
            }
            break;
        default:
            for (i = 0; i < 4; i++) {
                out[i] = in[i];
            }
            break;
    }
    out[4] = in[4];
}

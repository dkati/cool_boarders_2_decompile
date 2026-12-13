/* The link cable for two consoles. Part of src/game.c. */

/* Open the link cable ("sio:") for 2-player VS and set it up */
void Link_Init(void) {
    g_LinkReadFile = -1;
    g_LinkWriteFile = -1;
    g_LinkWait1 = 500000;
    g_LinkWait2 = 500000;
    func_8003D0D4();
    EnterCriticalSection();
    g_LinkReadFile = open(g_LinkDevice, 1);
    g_LinkWriteFile = open(g_LinkDevice, 2);
    ExitCriticalSection();
    func_8003D714(1, 3, 2073600);
    func_8003D714(1, 4, 8);
    func_8003D714(4, 0, TO32(Link_CountDown));
    Link_Close();
}

/* Close the link cable for good */
void Link_Shut(void) {
    EnterCriticalSection();
    Link_Close();
    if (g_LinkReadFile != -1) {
        close(g_LinkReadFile);
        g_LinkReadFile = -1;
    }
    if (g_LinkWriteFile != -1) {
        close(g_LinkWriteFile);
        g_LinkWriteFile = -1;
    }
    func_8003D10C();
    ExitCriticalSection();
}

/* Link cable: send up to 8 bytes (last byte = tag), receive the other side's 8 */
u8 Link_Exchange(u8 n, u8 *buf, u8 tag) {
    u8 ret = 0;
    s32 i;
    u8 *s;

    if (g_LinkState < 3) {
        if (g_LinkState > 0) {
            for (i = 0; i < 8; i++) {
                if (i < n) {
                    LINK_SEND[i] = buf[i];
                } else {
                    LINK_SEND[i] = 0;
                }
            }
            s = AROUND(g_LinkSendEnd);
            *s = tag;
            g_LinkWait1 = 500000;
            g_LinkWait2 = 500000;
            if (g_LinkState == 1) {
                write(g_LinkWriteFile, s - 7, 8);
                if (g_LinkState != -1) {
                    read(g_LinkReadFile, g_LinkReceived, 8);
                }
            } else {
                read(g_LinkReadFile, g_LinkReceived, 8);
                if (g_LinkState != -1) {
                    write(g_LinkWriteFile, s - 7, 8);
                }
            }
            for (i = 0; i < n; i++) {
                buf[i] = g_LinkReceived[i];
            }
            ret = g_LinkReceived[7];
            goto end;
        }
    }
    for (i = 0; i < n; i++) {
        buf[i] = 0;
    }
end:
    return ret;
}

/* Link cable: swap one byte with the other console (sender writes first) */
u8 Link_SwapByte(s32 timeout, u8 value) {
    s32 i;
    u8 *s;
    u8 *q;

    if (timeout < 0) {
        timeout = 5000000;
    }
    i = 7;
    q = AROUND(g_LinkSendEnd);
    do {
        *q-- = value;
        i--;
    } while (i >= 0);
    s = AROUND(g_LinkSendEnd);
    *s = 0xDD;
    g_LinkWait1 = timeout;
    g_LinkWait2 = timeout;
    if (g_LinkState < 3) {
        if (g_LinkState > 0) {
            if (g_LinkState == 1) {
                write(g_LinkWriteFile, s - 7, 8);
                if (g_LinkState != -1) {
                    read(g_LinkReadFile, g_LinkReceived, 8);
                }
            } else {
                read(g_LinkReadFile, g_LinkReceived, 8);
                if (g_LinkState != -1) {
                    write(g_LinkWriteFile, s - 7, 8);
                }
            }
            value = g_LinkReceived[0];
            goto end;
        }
    }
    value = 0;
end:
    return value;
}

/* Link cable: try to connect; decides which console is master */
s32 Link_Connect(s32 timeout) {
    if (timeout < 0) {
        timeout = 500000;
    }
    switch (g_LinkState) {
        case 0:
            g_LinkState = 3;
            if ((func_8003D714(0, 0, 0) & 0x180) == 0x180) {
                func_8003D714(1, 1, 2);
                Link_OpenAsLeader(timeout);
            } else if ((func_8003D714(0, 0, 0) & 0x180) == 0x100) {
                func_8003D714(1, 1, 1);
                Link_OpenAsFollower();
            } else {
                g_LinkState = 0;
                func_8003D714(1, 1, 3);
            }
            break;
        case 3:
            if ((func_8003D714(0, 0, 0) & 0x180) == 0x80) {
                Link_OpenAsLeader(timeout);
            }
            break;
        default:
            if ((func_8003D714(0, 0, 0) & 0x180) == 0x180) {
                g_LinkState = 0;
                func_8003D714(1, 1, 3);
            }
            break;
    }
    return g_LinkState;
}

void Link_Close(void) {
    g_LinkState = 0;
    func_8003D714(2, 0, 0);
    func_8003D714(1, 1, 3);
}

s32 Link_OpenAsLeader(s32 tries) {
    s32 ret;
    s32 i;

    ret = -1;
    for (i = tries; i > 0; i--) {
        if ((func_8003D714(0, 0, 0) & 0x180) == 0x80) {
            func_8003D714(1, 1, 0);
            func_8003D714(1, 1, 0);
            func_8003D714(5, 0, 0);
            SetDispMask(1);
            VSync(0);
            g_LinkState = 1;
            ret = 0;
            break;
        }
    }
    return ret;
}

s32 Link_OpenAsFollower(void) {
    while (func_8003D714(0, 0, 0) & 0x100) {
    }
    func_8003D714(1, 1, 0);
    func_8003D714(5, 0, 0);
    SetDispMask(1);
    VSync(0);
    g_LinkState = 2;
    return 0;
}

s32 Link_CountDown(s32 which) {
    s32 ret = 1;

    if (which == 1) {
        if (--g_LinkWait1 == 0) {
            g_LinkState = -1;
            ret = 0;
        }
    } else if (which == 2) {
        if (--g_LinkWait2 == 0) {
            g_LinkState = -1;
            ret = 0;
        }
    }
    return ret;
}

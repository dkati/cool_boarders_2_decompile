/* controls.c: which key and which button of a controller does what. cb2.ini has it, as key_cross=Z or pad_cross=square;
 * the page of the controls in the workshop (editor/) changes it. Both controllers of two players have the same */
#pragma once
#include <stdint.h>

/* What can be set: the PS1 pad's buttons and fast forward. ITEM(name in cb2.ini, its bit on the PS1 pad, standard key) */
#define CONTROL_LIST(ITEM) \
    ITEM(up, 4, Up) ITEM(down, 6, Down) ITEM(left, 7, Left) ITEM(right, 5, Right) ITEM(cross, 14, Z) ITEM(circle, 13, X) ITEM(square, 15, A) \
    ITEM(triangle, 12, S) ITEM(l1, 10, Q) ITEM(r1, 11, W) ITEM(l2, 8, 1) ITEM(r2, 9, 2) ITEM(start, 3, Enter) ITEM(select, 0, Space) \
    ITEM(fast_forward, 16, Tab)
#define CONTROL_ENUM(name, bit, key) CONTROL_##name,
enum { CONTROL_LIST(CONTROL_ENUM) CONTROLS };

/* The keys. ITEM(name in cb2.ini, Windows' number, how it is shown; NULL = what the player's keyboard has there).
 * F1 to F12, Esc and Alt are the window's own */
#define KEY_LIST(ITEM) \
    ITEM(A, 'A', L"A") ITEM(B, 'B', L"B") ITEM(C, 'C', L"C") ITEM(D, 'D', L"D") ITEM(E, 'E', L"E") ITEM(F, 'F', L"F") ITEM(G, 'G', L"G") \
    ITEM(H, 'H', L"H") ITEM(I, 'I', L"I") ITEM(J, 'J', L"J") ITEM(K, 'K', L"K") ITEM(L, 'L', L"L") ITEM(M, 'M', L"M") ITEM(N, 'N', L"N") \
    ITEM(O, 'O', L"O") ITEM(P, 'P', L"P") ITEM(Q, 'Q', L"Q") ITEM(R, 'R', L"R") ITEM(S, 'S', L"S") ITEM(T, 'T', L"T") ITEM(U, 'U', L"U") \
    ITEM(V, 'V', L"V") ITEM(W, 'W', L"W") ITEM(X, 'X', L"X") ITEM(Y, 'Y', L"Y") ITEM(Z, 'Z', L"Z") \
    ITEM(0, '0', L"0") ITEM(1, '1', L"1") ITEM(2, '2', L"2") ITEM(3, '3', L"3") ITEM(4, '4', L"4") ITEM(5, '5', L"5") ITEM(6, '6', L"6") \
    ITEM(7, '7', L"7") ITEM(8, '8', L"8") ITEM(9, '9', L"9") \
    ITEM(Up, 0x26, L"\x2191") ITEM(Down, 0x28, L"\x2193") ITEM(Left, 0x25, L"\x2190") ITEM(Right, 0x27, L"\x2192") \
    ITEM(Enter, 0x0D, L"Enter") ITEM(Space, 0x20, L"Space") ITEM(Tab, 0x09, L"Tab") ITEM(Backspace, 0x08, L"Backspace") \
    ITEM(LeftShift, 0xA0, L"Left Shift") ITEM(RightShift, 0xA1, L"Right Shift") ITEM(LeftCtrl, 0xA2, L"Left Ctrl") \
    ITEM(RightCtrl, 0xA3, L"Right Ctrl") ITEM(CapsLock, 0x14, L"Caps Lock") \
    ITEM(Insert, 0x2D, L"Insert") ITEM(Delete, 0x2E, L"Delete") ITEM(Home, 0x24, L"Home") ITEM(End, 0x23, L"End") \
    ITEM(PageUp, 0x21, L"Page Up") ITEM(PageDown, 0x22, L"Page Down") \
    ITEM(Num0, 0x60, L"Num 0") ITEM(Num1, 0x61, L"Num 1") ITEM(Num2, 0x62, L"Num 2") ITEM(Num3, 0x63, L"Num 3") \
    ITEM(Num4, 0x64, L"Num 4") ITEM(Num5, 0x65, L"Num 5") ITEM(Num6, 0x66, L"Num 6") ITEM(Num7, 0x67, L"Num 7") \
    ITEM(Num8, 0x68, L"Num 8") ITEM(Num9, 0x69, L"Num 9") ITEM(NumMultiply, 0x6A, L"Num *") ITEM(NumPlus, 0x6B, L"Num +") \
    ITEM(NumMinus, 0x6D, L"Num -") ITEM(NumPoint, 0x6E, L"Num .") ITEM(NumDivide, 0x6F, L"Num /") \
    ITEM(Semicolon, 0xBA, NULL) ITEM(Equals, 0xBB, NULL) ITEM(Comma, 0xBC, NULL) ITEM(Minus, 0xBD, NULL) ITEM(Period, 0xBE, NULL) \
    ITEM(Slash, 0xBF, NULL) ITEM(Grave, 0xC0, NULL) ITEM(LeftBracket, 0xDB, NULL) ITEM(Backslash, 0xDC, NULL) \
    ITEM(RightBracket, 0xDD, NULL) ITEM(Quote, 0xDE, NULL) ITEM(Oem102, 0xE2, NULL)
#define KEY_ENUM(name, vk, text) K_##name,
enum { K_none, KEY_LIST(KEY_ENUM) KEYS };

/* The buttons of a controller. ITEM(name in cb2.ini, its bit in read_controllers, PlayStation, Xbox, short) */
#define PAD_LIST(ITEM) \
    ITEM(up, 4, L"Up", L"Up", L"\x2191") ITEM(down, 6, L"Down", L"Down", L"\x2193") \
    ITEM(left, 7, L"Left", L"Left", L"\x2190") ITEM(right, 5, L"Right", L"Right", L"\x2192") \
    ITEM(cross, 14, L"Cross", L"A", L"X") ITEM(circle, 13, L"Circle", L"B", L"Circle") \
    ITEM(square, 15, L"Square", L"X", L"Square") ITEM(triangle, 12, L"Triangle", L"Y", L"Triangle") \
    ITEM(l1, 10, L"L1", L"LB", L"L1") ITEM(r1, 11, L"R1", L"RB", L"R1") ITEM(l2, 8, L"L2", L"LT", L"L2") ITEM(r2, 9, L"R2", L"RT", L"R2") \
    ITEM(start, 3, L"Options", L"Menu", L"Start") ITEM(select, 0, L"Create / Share", L"View", L"Select") \
    ITEM(l3, 1, L"L3", L"Left stick", L"L3") ITEM(r3, 2, L"R3", L"Right stick", L"R3") \
    ITEM(touchpad, 16, L"Touchpad", L"Right stick", L"Touchpad")
#define PAD_ENUM(name, bit, sony, xbox, brief) B_##name,
enum { B_none, PAD_LIST(PAD_ENUM) PAD_BUTTONS };

extern int opt_keys[CONTROLS], opt_pads[CONTROLS]; /* settings.c: a K_ and a B_ for each */
extern int opt_f9;                                 /* does F9 work? */
extern const char key_names[], pad_names[];        /* the choices of these settings */

extern const unsigned char key_codes[KEYS];     /* Windows' numbers */
extern const unsigned char pad_bits[PAD_BUTTONS];
/* What is pressed, with the bits of the PS1 pad; *faster: fast forward too */
uint16_t controls_keys(int *faster);
uint16_t controls_pad(uint32_t pad, int *faster);

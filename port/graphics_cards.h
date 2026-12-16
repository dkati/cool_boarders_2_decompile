/* graphics_cards.c: the graphics cards that Windows has, for the setting graphics_card. The game and
 * the workshop (editor/) share it. */
#pragma once
#include <wchar.h>

enum { CARD_NAME = 128, CARDS_MOST = 8 };
/* Their names, as Windows gives them, without Windows' own card that draws with the processor. How many */
int graphics_cards(wchar_t names[CARDS_MOST][CARD_NAME]);
/* The card with this name (UTF-8, as in cb2.ini) as an IDXGIAdapter, or NULL: then Windows chooses */
void *graphics_card_find(const char *name);

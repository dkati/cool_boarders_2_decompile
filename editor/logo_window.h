/* logo_window.c: the player's own picture in one place (LOGO_) of the clothes. It asks for a picture if there is none */
#pragma once
#include "../port/clothes.h"
void logo_open(Clothes *c, int place, const wchar_t *title, HFONT font, void (*changed)(void));

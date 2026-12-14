/* first_start.c: the window that asks for the disc */
#pragma once
enum { FIRST_QUIT, FIRST_FOUND, FIRST_PICKED };
/* Returns when there is a US disc in IMAGES_FOLDER, or one was picked: its path (PATH_LONG). wait: do not go on by
 * itself, as the disc that is there has just been refused */
int first_start(wchar_t *picked, int wait);

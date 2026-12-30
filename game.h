#ifndef GAME_H
#define GAME_H

#include <stdbool.h>
#include <SDL2/SDL.h>
// #include "legal.h"
#include "datastructs.h"

char* pattern_list(VARS* g);
void on_mouse_click(SDL_MouseMotionEvent E, int b, int h, VARS* game, LEGAL_PATTERN* p);
int get_col(char p);
bool is_legal(VARS* g, SDL_Point t);
SDL_Point get_tile(int x, int y, int b, int h);

#endif

#ifndef GAME_H
#define GAME_H

#include <stdbool.h>
#include <SDL2/SDL.h>

typedef struct game_var {
    char pattern[8][8];
    int in_hand_x;
    int in_hand_y;
} VARS;

VARS define_game_vars(bool start);

void on_mouse_click(SDL_MouseMotionEvent E, int b, int h, VARS* game);

bool get_col(char p);
#endif

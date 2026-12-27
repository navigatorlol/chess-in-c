#ifndef GAME_H
#define GAME_H

#include <stdbool.h>
#include <SDL2/SDL.h>

typedef struct game_var {
    char pattern[8][8];
    int in_hand_x;
    int in_hand_y;
    bool turn;
    bool col_in_hand;
} VARS;



char* pattern_list(VARS* g);
VARS define_game_vars(bool start);
void on_mouse_click(SDL_MouseMotionEvent E, int b, int h, VARS* game);
int get_col(char p);
bool is_legal(VARS* g, SDL_Point t);
SDL_Point get_tile(int x, int y, int b, int h);

#endif

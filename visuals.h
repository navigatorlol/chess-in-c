#ifndef VISUALS_H
#define VISUALS_H

#include <SDL2/SDL.h>
#include "game.h"

void draw_board(SDL_Renderer *r, int b, int h);
void reset(SDL_Renderer *r);
void draw_piecess(SDL_Renderer *r, int b, int h, VARS game);
int visuals_init(void);
void visuals_draw_piece(SDL_Renderer *renderer, const char *symbol, int x, int y, SDL_Color color);
void visuals_quit(void);
void draw_in_hand(int m_x, int m_y, SDL_Renderer *r, VARS g);
#endif

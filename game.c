#include "game.h"
#include <stdio.h>
#include <string.h>

#include <stdbool.h>
#include <SDL2/SDL.h>

VARS define_game_vars(bool start)
{
    VARS v={0};
    const char *rows[8]={
        "rnbqkbnr",
        "pppppppp",
        "........",
        "........",
        "........",
        "........",
        "PPPPPPPP",
        "RNBQKBNR"
    };
    for (int row=0; row<8; row++) {
        memcpy(v.pattern[row], rows[row], 8);
    }
    v.in_hand_x=8;
    v.in_hand_y=8;
    v.turn=true;
    v.col_in_hand=true;
    return v;
}


void on_mouse_click(SDL_MouseMotionEvent E, int b, int h, VARS* game){
    // printf("mouse pressed at: x: %d\ty:%d\n", E.x, E.y);
    // printf("in hand pos: x: %d\t y: %d\n", game->in_hand_x, game->in_hand_y);
    SDL_Point tile=get_tile(E.x, E.y, b, h);
    int x_tile=tile.x;
    int y_tile=tile.y;
    if((game->in_hand_x==8 && game->in_hand_y==8)){
        if(get_col(game->pattern[y_tile][x_tile]) == game->turn){
            game->col_in_hand=get_col(game->pattern[y_tile][x_tile]);
            game->in_hand_y=y_tile;
            game->in_hand_x=x_tile;
        }
    }
    else if(is_legal(game, tile)){
        game->pattern[y_tile][x_tile]=game->pattern[game->in_hand_y][game->in_hand_x];
        game->pattern[game->in_hand_y][game->in_hand_x]=' ';
        game->in_hand_y=8;
        game->in_hand_x=8;
        // game->col_in_hand=game->turn;
        if(game->turn==false)game->turn=true;
        else game->turn=false;
    }
}

bool is_legal(VARS* g, SDL_Point t){
    return (get_col(g->pattern[g->in_hand_y][g->in_hand_x]) != get_col(g->pattern[t.y][t.x]));
}

bool get_col(char p){
    if(p==' ') return NULL;
    if (p == 'K') return true;
    if (p == 'Q') return true;
    if (p == 'R') return true;
    if (p == 'B') return true;
    if (p == 'N') return true;
    if (p == 'P') return true;
    return false;
}

SDL_Point get_tile(int x, int y, int b, int h){
    float lcornor=(b/2)-(h/3.5);
    for(int i=0;i<8;i++){
        for(int j=0;j<8;j++){
            if(x>j*((b/9.33333))+lcornor && x<(j+1)*((b/9.33333))+lcornor){
                if(y>i*((b/9.33333)) && y<(i+1)*((b/9.33333))){
                    SDL_Point pos={j, i};
                    return pos;
                }
            }
        }
    }
}

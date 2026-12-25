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
    SDL_Point tile=get_tile(E.x, E.y, b, h);
    if((game->in_hand_x==8 && game->in_hand_y==8)){
        if(get_col(game->pattern[tile.y][tile.x]) == game->turn){
            game->col_in_hand=get_col(game->pattern[tile.y][tile.x]);
            game->in_hand_y=tile.y;
            game->in_hand_x=tile.x;
        }
    }
    else if(is_legal(game, tile)){
        game->pattern[tile.y][tile.x]=game->pattern[game->in_hand_y][game->in_hand_x];
        game->pattern[game->in_hand_y][game->in_hand_x]=' ';
        game->in_hand_y=8;
        game->in_hand_x=8;
        if(game->turn==false)game->turn=true;
        else game->turn=false;
    }
}

bool is_legal(VARS* g, SDL_Point t){
    if (get_col(g->pattern[g->in_hand_y][g->in_hand_x]) != get_col(g->pattern[t.y][t.x]) || get_col(g->pattern[t.y][t.x])==2) return true;
    return false;
}

int get_col(char p){
    if (p == 'k' || p=='q' || p=='r' || p=='b' || p=='n' || p=='p') return 0;
    if (p == 'K' || p=='Q' || p=='R' || p=='B' || p=='N' || p=='P') return 1;
    //2 is empty space
    return 2;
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

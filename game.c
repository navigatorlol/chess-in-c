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
    return v;
}

void on_mouse_click(SDL_MouseMotionEvent E, int b, int h, VARS* game){
    // printf("mouse pressed at: x: %d\ty:%d\n", E.x, E.y);
    // printf("in hand pos: x: %d\t y: %d\n", game->in_hand_x, game->in_hand_y);
    float lcornor=(b/2)-(h/3.5);
    for(int i=0;i<8;i++){
        for(int j=0;j<8;j++){
            if(E.x>j*((b/9.33333))+lcornor && E.x<(j+1)*((b/9.33333))+lcornor){
                if(E.y>i*((b/9.33333)) && E.y<(i+1)*((b/9.33333))){
                    // printf("mouse in row: %d\t", j+1);
                    // printf("mouse in col: %d\n", i+1);
                    // printf("piece is white: %b\n", get_col(game.pattern[i][j]));
                    if(get_col(game->pattern[i][j])){
                        game->in_hand_y=i;
                        game->in_hand_x=j;
                        // printf("in hand pos: x: %d\t y: %d\n", game->in_hand_x, game->in_hand_y);
                    }
                }
            }
        }
    }
}


bool get_col(char p){
    if (p == 'K') return true;
    if (p == 'Q') return true;
    if (p == 'R') return true;
    if (p == 'B') return true;
    if (p == 'N') return true;
    if (p == 'P') return true;
    return false;
}

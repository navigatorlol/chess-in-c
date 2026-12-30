#include <stdbool.h>
#include <stdio.h>
#include "legal.h"
#include "game.h"

// #define max(a,b) \
//     ({ __typeof__ (a) _a = (a); \
//      __typeof__ (b) _b = (b); \
//      _a > _b ? _a : _b; })

#define min(a,b) \
    ({ __typeof__ (a) _a = (a); \
     __typeof__ (b) _b = (b); \
     _a < _b ? _a : _b; })

LEGAL_PATTERN define_legal_pattern(){
    LEGAL_PATTERN l={0};
    return l;
}

void legal_bishop(VARS *g, LEGAL_PATTERN *p){
    //calc how far it is to rand
    int n=g->in_hand_y;
    int w=g->in_hand_x;
    int s=7-g->in_hand_y;
    int e=7-g->in_hand_x;
    //calc mv in nw
    for(int i=1;i<=min(n, w);i++){
        if(get_col(g->pattern[g->in_hand_y-i][g->in_hand_x-i]) != 2){
            if(get_col(g->pattern[g->in_hand_y-i][g->in_hand_x-i]) == !get_col(g->turn)){
                p->pattern[g->in_hand_y-i][g->in_hand_x-i] = true;
            }
            break;
        }
        p->pattern[g->in_hand_y-i][g->in_hand_x-i] = true;
    }
    //calc mv in sw
    for(int i=1;i<=min(s, w);i++){
        if(get_col(g->pattern[g->in_hand_y+i][g->in_hand_x-i]) != 2){
            if(get_col(g->pattern[g->in_hand_y+i][g->in_hand_x-i]) == !get_col(g->turn)){
                p->pattern[g->in_hand_y+i][g->in_hand_x-i] = true;
            }
            break;
        }
        p->pattern[g->in_hand_y+i][g->in_hand_x-i] = true;
    }
    //calc mv in se
    for(int i=1;i<=min(s, e);i++){
        if(get_col(g->pattern[g->in_hand_y+i][g->in_hand_x+i]) != 2){
            if(get_col(g->pattern[g->in_hand_y+i][g->in_hand_x+i]) == !get_col(g->turn)){
                p->pattern[g->in_hand_y+i][g->in_hand_x+i] = true;
            }
            break;
        }
        p->pattern[g->in_hand_y+i][g->in_hand_x+i] = true;
    }
    //calc mv in ne
    for(int i=1;i<=min(n, e);i++){
        if(get_col(g->pattern[g->in_hand_y-i][g->in_hand_x+i]) != 2){
            if(get_col(g->pattern[g->in_hand_y-i][g->in_hand_x+i]) == !get_col(g->turn)){
                p->pattern[g->in_hand_y-i][g->in_hand_x+i] = true;
            }
            break;
        }
        p->pattern[g->in_hand_y-i][g->in_hand_x+i] = true;
    }
}


void reset_legal_pattern(LEGAL_PATTERN *p){
    for(int i=0;i<8;i++){
        for(int j=0;j<8;j++){
            p->pattern[i][j] = false;
        }
    }
}

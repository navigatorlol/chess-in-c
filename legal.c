#include <stdbool.h>
#include <stdio.h>
#include "legal.h"
#include "game.h"
#include "datastructs.h"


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

void legal_bishop(VARS* g, LEGAL_PATTERN* p){
    //calc how far it is to rand
    int n=g->in_hand_y;
    int w=g->in_hand_x;
    int s=7-g->in_hand_y;
    int e=7-g->in_hand_x;
    //calc mv in nw
    for(int i=1;i<=min(n, w);i++){
        if(get_col(g->pattern[g->in_hand_y-i][g->in_hand_x-i]) != 2){
            if(get_col(g->pattern[g->in_hand_y-i][g->in_hand_x-i]) != g->turn){
                p->pattern[g->in_hand_y-i][g->in_hand_x-i] = true;
            }
            break;
        }
        p->pattern[g->in_hand_y-i][g->in_hand_x-i] = true;
    }
    //calc mv in sw
    for(int i=1;i<=min(s, w);i++){
        if(get_col(g->pattern[g->in_hand_y+i][g->in_hand_x-i]) != 2){
            if(get_col(g->pattern[g->in_hand_y+i][g->in_hand_x-i]) != g->turn){
                p->pattern[g->in_hand_y+i][g->in_hand_x-i] = true;
            }
            break;
        }
        p->pattern[g->in_hand_y+i][g->in_hand_x-i] = true;
    }
    //calc mv in se
    for(int i=1;i<=min(s, e);i++){
        if(get_col(g->pattern[g->in_hand_y+i][g->in_hand_x+i]) != 2){
            if(get_col(g->pattern[g->in_hand_y+i][g->in_hand_x+i]) != g->turn){
                p->pattern[g->in_hand_y+i][g->in_hand_x+i] = true;
            }
            break;
        }
        p->pattern[g->in_hand_y+i][g->in_hand_x+i] = true;
    }
    //calc mv in ne
    for(int i=1;i<=min(n, e);i++){
        if(get_col(g->pattern[g->in_hand_y-i][g->in_hand_x+i]) != 2){
            if(get_col(g->pattern[g->in_hand_y-i][g->in_hand_x+i]) != g->turn){
                p->pattern[g->in_hand_y-i][g->in_hand_x+i] = true;
            }
            break;
        }
        p->pattern[g->in_hand_y-i][g->in_hand_x+i] = true;
    }
}


void legal_rook(VARS* g, LEGAL_PATTERN* p){
    //calc how far it is to rand
    int n=g->in_hand_y;
    int w=g->in_hand_x;
    int s=7-g->in_hand_y;
    int e=7-g->in_hand_x;
    //calc mv in n
    for(int i=1;i<=n;i++){
        if(get_col(g->pattern[g->in_hand_y-i][g->in_hand_x]) != 2){
            if(get_col(g->pattern[g->in_hand_y-i][g->in_hand_x]) != g->turn){
                p->pattern[g->in_hand_y-i][g->in_hand_x] = true;
            }
            break;
        }
        p->pattern[g->in_hand_y-i][g->in_hand_x] = true;
    }
    //calc mv in s
    for(int i=1;i<=s;i++){
        if(get_col(g->pattern[g->in_hand_y+i][g->in_hand_x]) != 2){
            if(get_col(g->pattern[g->in_hand_y+i][g->in_hand_x]) != g->turn){
                p->pattern[g->in_hand_y+i][g->in_hand_x] = true;
            }
            break;
        }
        p->pattern[g->in_hand_y+i][g->in_hand_x] = true;
    }
    //calc mv in e
    for(int i=1;i<=e;i++){
        if(get_col(g->pattern[g->in_hand_y][g->in_hand_x+i]) != 2){
            if(get_col(g->pattern[g->in_hand_y][g->in_hand_x+i]) != g->turn){
                p->pattern[g->in_hand_y][g->in_hand_x+i] = true;
            }
            break;
        }
        p->pattern[g->in_hand_y][g->in_hand_x+i] = true;
    }
    //calc mv in w
    for(int i=1;i<=w;i++){
        if(get_col(g->pattern[g->in_hand_y][g->in_hand_x-i]) != 2){
            if(get_col(g->pattern[g->in_hand_y][g->in_hand_x-i]) != g->turn){
                p->pattern[g->in_hand_y][g->in_hand_x-i] = true;
            }
            break;
        }
        p->pattern[g->in_hand_y][g->in_hand_x-i] = true;
    }
}



void legal_for_piece(VARS* g, LEGAL_PATTERN* p){
    //black
    if(g->pattern[g->in_hand_y][g->in_hand_x]=='p'){ 
        printf("black pawn in hand\n"); }
    if(g->pattern[g->in_hand_y][g->in_hand_x]=='n'){ 
        printf("black night in hand\n"); }
    if(g->pattern[g->in_hand_y][g->in_hand_x]=='q'){ 
        printf("black queen in hand\n"); }
    if(g->pattern[g->in_hand_y][g->in_hand_x]=='k'){ 
        printf("black king in hand\n"); }
    //white
    if(g->pattern[g->in_hand_y][g->in_hand_x]=='P'){ 
        printf("white pawn in hand\n"); }
    if(g->pattern[g->in_hand_y][g->in_hand_x]=='R' || g->pattern[g->in_hand_y][g->in_hand_x]=='r'){
        printf("rook in hand\n"); 
        legal_rook(g, p);
    }
    if(g->pattern[g->in_hand_y][g->in_hand_x]=='N'){
        printf("white night in hand\n"); }
    if(g->pattern[g->in_hand_y][g->in_hand_x]=='B' || g->pattern[g->in_hand_y][g->in_hand_x]=='b'){
        printf("bishop in hand\n"); 
        legal_bishop(g, p);
    }
    if(g->pattern[g->in_hand_y][g->in_hand_x]=='Q'){
        printf("white queen in hand\n"); }
    if(g->pattern[g->in_hand_y][g->in_hand_x]=='K'){
        printf("white king in hand\n"); }
}

void reset_legal_pattern(LEGAL_PATTERN *p){
    for(int i=0;i<8;i++){
        for(int j=0;j<8;j++){
            p->pattern[i][j] = false;
        }
    }
}

#include "game.h"
#include <stdio.h>
#include <stdbool.h>
#include <stddef.h>
#include <ctype.h>
#include <string.h>

VARS define_game_vars(bool start){
    VARS v={};
    if(start){
        v.pattern="rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR";
    }
    else{
        v.pattern="RNBQKBNR/PPPPPPPP/8/8/8/8/pppppppp/rnbqkbnr";
    }
    return v;
}

PLANE pl(char *s){
    PLANE p={};

    int mult=1;
    int x=0;
    int y=0;
    for(int i=0; i<strlen(s); i++){
        if(isdigit(s[i])){
            mult=s[i]-'0';
            for(int j=0;j<mult;j++){
                p.plane[x][y]=' ';
                x++;
                if(x>8){
                    y++;
                    x=0;
                }
            }
        }
        else if(s[i]=='/'){
            mult=1;
        }
        else{
            for(int j=0;j<mult;j++){
                p.plane[x][y]=s[x+y];
                x++;
                if(x>8){
                    y++;
                    x=0;
                }
            }
        }
    }
    //print the shit
    for(int i=0;i<8;i++){
        for(int j=0;j<8;j++){
            printf(" %c", p.plane[j][i]);
        }
        printf("\n");
    }
    return p;
}

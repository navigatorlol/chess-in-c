#include "visuals.h"
#include <SDL_ttf.h>
#include <ctype.h>
#include <stdlib.h>
#include <stddef.h>

static TTF_Font *piece_font = NULL;

void draw_board(SDL_Renderer *r, int b, int h){
    float lcornor=(b/2)-(h/3.5);
    for(int i=0;i<8;i++){
        for(int j=0;j<8;j++){
            if((i+j)%2==0){
                SDL_SetRenderDrawColor(r, 118,150,86, 255);
            }
            else{
                SDL_SetRenderDrawColor(r, 238,238,210, 255);
            }
            SDL_Rect rechteck = {
                .x = j*h/7+lcornor,
                .y = i*h/7,
                .w = h/7,
                .h = h/7
            };
            SDL_RenderFillRect(r, &rechteck);
        }
    }
}

void reset(SDL_Renderer *r){
    SDL_SetRenderDrawColor(r, 0, 0, 0, 255);
    SDL_RenderClear(r);
}

char *getUCode(char p){
    // printf("\nfigur: %c\n", p);
    if (p == 'K') return "\u2654";
    if (p == 'Q') return "\u2655";
    if (p == 'R') return "\u2656";
    if (p == 'B') return "\u2657";
    if (p == 'N') return "\u2658";
    if (p == 'P') return "\u2659";
    if (p == 'k') return "\u265A";
    if (p == 'q') return "\u265B";
    if (p == 'r') return "\u265C";
    if (p == 'b') return "\u265D";
    if (p == 'n') return "\u265E";
    if (p == 'p') return "\u265F";

    return NULL;
}

void draw_piecess(SDL_Renderer *r, int b, int h, char *pieces){
    SDL_Color weiss = {255, 255, 255, 255};
    SDL_Color schwarz = {20, 20, 20, 255};
    float lcornor=(b/2)-(h/3.5);

    int mult=1;
    char *p=" ";
    int x=0;
    int y=0;
    for(int i=0; i<strlen(pieces); i++){
        // printf("\n%c\n", pieces[i]);
        if(isdigit(pieces[i])){
            mult=pieces[i]-'0';
        }
        else if(isalpha(pieces[i])){
            p=getUCode(pieces[i]);
        }
        else{
            mult=1;
            p=NULL;
        }
        //implement the drawer
        for(int j=0;j<mult;j++){
            visuals_draw_piece(r, p, x*(b/9.33333)+lcornor, y*(b/9.33333), schwarz);
            x++;
            if(x>8){
                y++;
                x=0;
            }
        }
    }
}


int visuals_init(void){
    if (TTF_Init() != 0) {
        fprintf(stderr, "TTF_Init fehlgeschlagen: %s\n", TTF_GetError());
        return 0;
    }
    piece_font = TTF_OpenFont("assets/chess_merida_unicode.ttf", 64);
    if (piece_font == NULL) {
        fprintf(stderr, "Schrift konnte nicht geladen werden: %s\n", TTF_GetError());
        TTF_Quit();
        return 0;
    }
    return 1;
}

void visuals_draw_piece(SDL_Renderer *r, const char *s, int x, int y, SDL_Color color){
    if (piece_font == NULL) {
        return;
    }
    SDL_Surface *surface = TTF_RenderUTF8_Blended(piece_font, s, color);
    if (surface == NULL) {
        fprintf(stderr, "Figur konnte nicht gerendert werden: %s\n",
                TTF_GetError());
        return;
    }
    SDL_Texture *texture = SDL_CreateTextureFromSurface(r, surface);
    SDL_Rect dst = {x, y, surface->w*1.5, surface->h*1.5};
    SDL_FreeSurface(surface);
    if (texture != NULL) {
        SDL_RenderCopy(r, texture, NULL, &dst);
        SDL_DestroyTexture(texture);
    }
}

void visuals_quit(void){
    if (piece_font != NULL) {
        TTF_CloseFont(piece_font);
        piece_font = NULL;
    }
    TTF_Quit();
}

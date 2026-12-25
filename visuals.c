#include "visuals.h"
#include "game.h"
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
                SDL_SetRenderDrawColor(r, 149,83,59, 255);
            }
            else{
                SDL_SetRenderDrawColor(r, 251,194,115, 255);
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
    // if (p == 'K') return "\u2654";
    // if (p == 'Q') return "\u2655";
    // if (p == 'R') return "\u2656";
    // if (p == 'B') return "\u2657";
    // if (p == 'N') return "\u2658";
    // if (p == 'P') return "\u2659";
    // if (p == 'k') return "\u265A";
    // if (p == 'q') return "\u265B";
    // if (p == 'r') return "\u265C";
    // if (p == 'b') return "\u265D";
    // if (p == 'n') return "\u265E";
    // if (p == 'p') return "\u265F";

    if (p == 'K') return "\u265A";
    if (p == 'Q') return "\u265B";
    if (p == 'R') return "\u265C";
    if (p == 'B') return "\u265D";
    if (p == 'N') return "\u265E";
    if (p == 'P') return "\u265F";
    if (p == 'k') return "\u265A";
    if (p == 'q') return "\u265B";
    if (p == 'r') return "\u265C";
    if (p == 'b') return "\u265D";
    if (p == 'n') return "\u265E";
    if (p == 'p') return "\u265F";
    return NULL;
}

void draw_piecess(SDL_Renderer *r, int b, int h, VARS game){
    SDL_Color white={255, 255, 255, 255};
    SDL_Color black={0, 0, 0, 255};
    float lcornor=(b/2)-(h/3.5);
    int offset=20;

    for(int i=0;i<8;i++){
        for(int j=0;j<8;j++){
            if(game.in_hand_x!=i || game.in_hand_y!=j){ 
                if(get_col(game.pattern[j][i])){
                    visuals_draw_piece(r, getUCode(game.pattern[j][i]), offset+i*(b/9.33333)+lcornor, offset+j*(b/9.33333), white);
                }
                else{
                    visuals_draw_piece(r, getUCode(game.pattern[j][i]), offset+i*(b/9.33333)+lcornor, offset+j*(b/9.33333), black);
                }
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
        // fprintf(stderr, "Figur konnte nicht gerendert werden: %s\n", TTF_GetError());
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

void draw_in_hand(int m_x, int m_y, SDL_Renderer *r, VARS g){
    SDL_Color white={255, 255, 255, 255};
    SDL_Color black={0, 0, 0, 255};
    if(!get_col(g.pattern[g.in_hand_y][g.in_hand_x])){
        visuals_draw_piece(r, getUCode(g.pattern[g.in_hand_y][g.in_hand_x]), m_x-40, m_y-40, black);
    }
    else{
        visuals_draw_piece(r, getUCode(g.pattern[g.in_hand_y][g.in_hand_x]), m_x-40, m_y-40, white);
    }
}

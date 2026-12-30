#include <SDL2/SDL.h>
#include <stdio.h>
#include "visuals.h"
#include "game.h"
#include "legal.h"
#include "datastructs.h"
#include <stdbool.h>

int main(void)
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        printf("SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow(
        "SDL Test",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        640*2,
        480*2,
        SDL_WINDOW_SHOWN | SDL_WINDOW_FULLSCREEN_DESKTOP
    );

    if (!window) {
        printf("Window creation failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, 0);

    if (!renderer) {
        printf("Renderer creation failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    //define vars
    int running = 1;
    SDL_Event e;
    VARS game=define_game_vars(true);
    int breite, hoehe;
    int mouse_x, mouse_y;

    LEGAL_PATTERN legal=define_legal_pattern();
    SDL_GetWindowSize(window, &breite, &hoehe);
    printf("Fenstergröße: %d x %d\n", breite, hoehe);
    visuals_init();
    while (running) {
        //VISUALS
        reset(renderer);
        draw_board(renderer, breite, hoehe);
        draw_piecess(renderer, breite, hoehe, game);
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) {
                running = 0;
            }
            else if (e.type == SDL_MOUSEBUTTONDOWN) {
                on_mouse_click(e.motion, breite, hoehe, &game, &legal);
            }
            mouse_y=e.motion.y;
            mouse_x=e.motion.x;
        }
        if(game.in_hand_x!=8 && game.in_hand_y!=8){
            draw_in_hand(mouse_x, mouse_y, renderer, game);
        }
        //GAME LOGIC
        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }
    // printf("\n%s\n", game.pattern);

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    visuals_quit();
    return 0;
}


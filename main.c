#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_mixer.h>
#include "bg.h"
#include <stdio.h>

int main(int argc, char *argv[])
{
    SDL_Window   *window   = NULL;
    SDL_Renderer *renderer = NULL;
    SDL_Event     e;
    Background    bg1, bg2;
    Uint8        *keys     = NULL;
    int           screen_w = 1920;
    int           screen_h = 900;
    int           isSplit  = 0;
    int           running  = 1;

    (void)argc;
    (void)argv;

    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO);
    IMG_Init(IMG_INIT_PNG);
    TTF_Init();

    window = SDL_CreateWindow(
        "Lot_background",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        screen_w, screen_h,
        SDL_WINDOW_SHOWN
    );

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    bg_init(&bg1, renderer, "backgroundg.png", screen_w, screen_h);
    bg_init(&bg2, renderer, "backgroundg.png", screen_w, screen_h);

    while (running)
    {
        while (SDL_PollEvent(&e))
        {
            if (e.type == SDL_QUIT)
                running = 0;
            if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE)
                running = 0;
            if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_m)
            {
                isSplit = !isSplit;
                if (isSplit)
                {
                    bg2.scrollX = bg1.scrollX;
                    bg2.scrollY = bg1.scrollY;
                }
            }
        }

        keys = (Uint8 *)SDL_GetKeyboardState(NULL);

        bg_split(&bg1, &bg2, keys, renderer, screen_w, screen_h, isSplit);

        SDL_Delay(16);
    }

    bg_free(&bg1);
    bg_free(&bg2);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_Quit();
    IMG_Quit();
    SDL_Quit();
    return 0;
}

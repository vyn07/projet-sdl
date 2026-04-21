#include "menu.h"
#include <stdio.h>

int main(void)
{
    GameState game = {0};

    if (!init(&game)) {
        printf("ERROR: Initialization failed.\n");
        return 1;
    }

    Uint32 ms_per_frame = 1000 / TARGET_FPS;

    while (game.running)
    {
        Uint32 frame_start = SDL_GetTicks();

        handle_input(&game);
        draw(&game);
        game.frame++;

        Uint32 frame_time = SDL_GetTicks() - frame_start;
        if (frame_time < ms_per_frame)
            SDL_Delay(ms_per_frame - frame_time);
    }

    cleanup(&game);
    return 0;
}

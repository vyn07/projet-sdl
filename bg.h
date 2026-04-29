#ifndef BG_H
#define BG_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_mixer.h>

typedef struct {
    SDL_Texture *bg;
    int          bg_w, bg_h;
    SDL_Texture *hole;
    int          hole_w, hole_h;
    int          hole_x, hole_y;
    SDL_Texture *rock;
    int          rock_w, rock_h;
    int          rock_x, rock_y;
    SDL_Texture *rain;
    int          rain_w, rain_h;
    float        rain_offset;
    float        scrollX, scrollY;
    TTF_Font    *font;
    SDL_Texture *timer_tex;
    int          timer_w, timer_h;
    Uint32       start_ticks;
    Uint32       total_time;
    int          screen_w, screen_h;
    int          view_w, view_h;
    int          scroll_speed;
    Mix_Music   *music;
} Background;

void bg_init        (Background *b, SDL_Renderer *ren, char *path,
                     int screen_w, int screen_h);
void bg_free        (Background *b);
void bg_update      (Background *b, Uint8 *keys,
                     SDL_Scancode up, SDL_Scancode down,
                     SDL_Scancode left, SDL_Scancode right,
                     int vw);
void bg_update_rain (Background *b);
void bg_update_timer(Background *b, SDL_Renderer *ren);
void bg_render      (Background *b, SDL_Renderer *ren, int vx, int vw);
void bg_split       (Background *bg1, Background *bg2, Uint8 *keys,
                     SDL_Renderer *ren, int screen_w, int screen_h,
                     int isSplit);

#endif

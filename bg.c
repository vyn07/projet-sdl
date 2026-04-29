#include "bg.h"
#include <stdio.h>
#include <stdlib.h>


void bg_init(Background *b, SDL_Renderer *ren, char *path,
             int screen_w, int screen_h)
{
    SDL_Surface *surf = NULL;
    SDL_Surface *s    = NULL;

    b->screen_w     = screen_w;
    b->screen_h     = screen_h;
    b->view_w       = screen_w / 2;
    b->view_h       = screen_h;
    b->scroll_speed = 5;

    
    surf = IMG_Load(path);
    if (!surf) {
        fprintf(stderr, "IMG_Load error: %s\n", IMG_GetError());
        exit(1);
    }
    b->bg   = SDL_CreateTextureFromSurface(ren, surf);
    b->bg_w = surf->w;
    b->bg_h = surf->h;
    SDL_FreeSurface(surf);

    
    s = IMG_Load("hole.png");
    if (!s) {
        fprintf(stderr, "IMG_Load hole error: %s\n", IMG_GetError());
        exit(1);
    }
    b->hole   = SDL_CreateTextureFromSurface(ren, s);
    SDL_FreeSurface(s);
    b->hole_w = 120;
    b->hole_h = 60;
    b->hole_x = 1350 - b->hole_w / 2;
    b->hole_y = b->bg_h - 180;

   
    s = IMG_Load("rock.png");
    if (!s) {
        fprintf(stderr, "IMG_Load rock error: %s\n", IMG_GetError());
        exit(1);
    }
    b->rock   = SDL_CreateTextureFromSurface(ren, s);
    SDL_FreeSurface(s);
    b->rock_w = 150;
    b->rock_h = 150;
    b->rock_x = 2700 - b->rock_w / 2;
    b->rock_y = b->bg_h - 200;

    
    s = IMG_Load("rain.png");
    if (!s) {
        fprintf(stderr, "IMG_Load rain error: %s\n", IMG_GetError());
        b->rain   = NULL;
        b->rain_w = 0;
        b->rain_h = 0;
    } else {
        b->rain   = SDL_CreateTextureFromSurface(ren, s);
        b->rain_w = s->w;
        b->rain_h = s->h;
        SDL_FreeSurface(s);
        SDL_SetTextureBlendMode(b->rain, SDL_BLENDMODE_ADD);
        SDL_SetTextureAlphaMod(b->rain, 180);
    }
    b->rain_offset = 0;

    
    b->scrollX = 0;
    b->scrollY = b->bg_h - b->view_h;
    if (b->scrollY < 0) b->scrollY = 0;

    
    b->font = TTF_OpenFont("Consolas-Regular.ttf", 24);
    if (!b->font) {
        fprintf(stderr, "TTF_OpenFont error: %s\n", TTF_GetError());
        exit(1);
    }

    b->start_ticks = SDL_GetTicks();
    b->total_time  = 0;
    b->timer_tex   = NULL;
    b->timer_w     = 0;
    b->timer_h     = 0;

    
    Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048);
    b->music = Mix_LoadMUS("music.mp3");
    if (b->music)
        Mix_PlayMusic(b->music, -1);
}


void bg_free(Background *b)
{
    SDL_DestroyTexture(b->bg);
    SDL_DestroyTexture(b->hole);
    SDL_DestroyTexture(b->rock);
    if (b->rain)      SDL_DestroyTexture(b->rain);
    if (b->timer_tex) SDL_DestroyTexture(b->timer_tex);
    TTF_CloseFont(b->font);
    if (b->music)
    {
        Mix_FreeMusic(b->music);
        Mix_CloseAudio();
    }
}

void bg_update(Background *b, Uint8 *keys,
               SDL_Scancode up, SDL_Scancode down,
               SDL_Scancode left, SDL_Scancode right,
               int vw)
{
    int max_x = b->bg_w - vw;
    int max_y = b->bg_h - b->view_h;

    if (max_x < 0) max_x = 0;
    if (max_y < 0) max_y = 0;

    if (keys[up]    && b->scrollY > 0)      b->scrollY -= b->scroll_speed;
    if (keys[down]  && b->scrollY < max_y)  b->scrollY += b->scroll_speed;
    if (keys[left]  && b->scrollX > 0)      b->scrollX -= b->scroll_speed;
    if (keys[right] && b->scrollX < max_x)  b->scrollX += b->scroll_speed;

    if (b->scrollX < 0)      b->scrollX = 0;
    if (b->scrollX > max_x)  b->scrollX = max_x;
    if (b->scrollY < 0)      b->scrollY = 0;
    if (b->scrollY > max_y)  b->scrollY = max_y;
}


void bg_update_rain(Background *b)
{
    if (!b->rain) return;
    b->rain_offset += 8.0f;
    if (b->rain_offset >= b->rain_h) b->rain_offset = 0;
}


void bg_update_timer(Background *b, SDL_Renderer *ren)
{
    SDL_Color    white = {255, 255, 255, 255};
    SDL_Surface *surf  = NULL;
    Uint32       elapsed;
    int          s, m;
    char         buf[32];

    elapsed = SDL_GetTicks() - b->start_ticks;
    if (b->timer_tex && elapsed / 1000 == b->total_time / 1000) return;
    b->total_time = elapsed;

    s = (elapsed / 1000) % 60;
    m = (elapsed / 60000);
    snprintf(buf, sizeof buf, "Time %02d:%02d", m, s);

    surf = TTF_RenderText_Solid(b->font, buf, white);
    if (!surf) return;

    if (b->timer_tex) SDL_DestroyTexture(b->timer_tex);
    b->timer_tex = SDL_CreateTextureFromSurface(ren, surf);
    b->timer_w   = surf->w;
    b->timer_h   = surf->h;
    SDL_FreeSurface(surf);
}


void bg_render(Background *b, SDL_Renderer *ren, int vx, int vw)
{
    SDL_Rect src, dst, hdst, rdst, rdst1, rdst2, tdst;
    int      sx, sy, sw, sh;
    int      hx, hy, rx, ry;
    int      rain_y1, rain_y2;

    sx = (int)b->scrollX;
    sy = (int)b->scrollY;
    sw = vw;
    sh = b->view_h;

    if (sx + sw > b->bg_w) sw = b->bg_w - sx;
    if (sy + sh > b->bg_h) sh = b->bg_h - sy;

    src.x = sx; src.y = sy; src.w = sw; src.h = sh;
    dst.x = vx; dst.y = 0;  dst.w = vw; dst.h = b->view_h;
    SDL_RenderCopy(ren, b->bg, &src, &dst);

    hx = b->hole_x - (int)b->scrollX;
    hy = b->hole_y - (int)b->scrollY;
    if (hx + b->hole_w > 0 && hx < vw &&
        hy + b->hole_h > 0 && hy < b->view_h)
    {
        hdst.x = vx + hx; hdst.y = hy;
        hdst.w = b->hole_w; hdst.h = b->hole_h;
        SDL_RenderCopy(ren, b->hole, NULL, &hdst);
    }

    rx = b->rock_x - (int)b->scrollX;
    ry = b->rock_y - (int)b->scrollY;
    if (rx + b->rock_w > 0 && rx < vw &&
        ry + b->rock_h > 0 && ry < b->view_h)
    {
        rdst.x = vx + rx; rdst.y = ry;
        rdst.w = b->rock_w; rdst.h = b->rock_h;
        SDL_RenderCopy(ren, b->rock, NULL, &rdst);
    }

    if (b->rain) {
        rain_y1 = (int)b->rain_offset - b->rain_h;
        rain_y2 = (int)b->rain_offset;
        rdst1.x = vx; rdst1.y = rain_y1;
        rdst1.w = vw; rdst1.h = b->rain_h;
        rdst2.x = vx; rdst2.y = rain_y2;
        rdst2.w = vw; rdst2.h = b->rain_h;
        SDL_RenderCopy(ren, b->rain, NULL, &rdst1);
        SDL_RenderCopy(ren, b->rain, NULL, &rdst2);
    }

    if (b->timer_tex) {
        tdst.x = vx + 10; tdst.y = 10;
        tdst.w = b->timer_w; tdst.h = b->timer_h;
        SDL_RenderCopy(ren, b->timer_tex, NULL, &tdst);
    }
}


void bg_split(Background *bg1, Background *bg2, Uint8 *keys,
              SDL_Renderer *ren, int screen_w, int screen_h,
              int isSplit)
{
    SDL_Rect sep;

    bg_update_rain(bg1);
    bg_update_rain(bg2);

    SDL_RenderClear(ren);

    if (!isSplit)
    {
        
        bg_update(bg1, keys,
                  SDL_SCANCODE_UP,   SDL_SCANCODE_DOWN,
                  SDL_SCANCODE_LEFT, SDL_SCANCODE_RIGHT,
                  screen_w);
        bg_update_timer(bg1, ren);
        bg_render(bg1, ren, 0, screen_w);
    }
    else
    {
        
        bg_update(bg2, keys,
                  SDL_SCANCODE_UP,   SDL_SCANCODE_DOWN,
                  SDL_SCANCODE_LEFT, SDL_SCANCODE_RIGHT,
                  screen_w / 2);

        bg_update(bg1, keys,
                  SDL_SCANCODE_W, SDL_SCANCODE_S,
                  SDL_SCANCODE_A, SDL_SCANCODE_D,
                  screen_w / 2);

        bg_update_timer(bg1, ren);
        bg_update_timer(bg2, ren);

        bg_render(bg1, ren, 0,            screen_w / 2);
        bg_render(bg2, ren, screen_w / 2, screen_w / 2);

      
        SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
        sep.x = screen_w / 2 - 2;
        sep.y = 0;
        sep.w = 4;
        sep.h = screen_h;
        SDL_RenderFillRect(ren, &sep);
        SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
    }

    SDL_RenderPresent(ren);
}

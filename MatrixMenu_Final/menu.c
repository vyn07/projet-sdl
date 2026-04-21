#include "menu.h"
#include <stdio.h>
#include <math.h>



static SDL_Texture *load_texture(SDL_Renderer *renderer, const char *filepath)
{
    SDL_Texture *texture = IMG_LoadTexture(renderer, filepath);
    if (texture == NULL)
        printf("WARNING: Could not load '%s': %s\n", filepath, IMG_GetError());
    return texture;
}

static SDL_Texture *load_texture_colorkey(SDL_Renderer *renderer, const char *filepath,
                                           Uint8 r, Uint8 g, Uint8 b)
{
    SDL_Surface *surface = IMG_Load(filepath);
    if (surface == NULL) {
        printf("WARNING: Could not load '%s': %s\n", filepath, IMG_GetError());
        return NULL;
    }
    SDL_SetColorKey(surface, SDL_TRUE, SDL_MapRGB(surface->format, r, g, b));
    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);
    return texture;
}

static void draw_texture(SDL_Renderer *renderer, SDL_Texture *texture, SDL_Rect *dst)
{
    if (texture != NULL)
        SDL_RenderCopy(renderer, texture, NULL, dst);
}

static void draw_fallback_button(SDL_Renderer *renderer, Button *btn)
{
    if (btn->is_hovered)
        SDL_SetRenderDrawColor(renderer, 0, 200, 60, 255);
    else
        SDL_SetRenderDrawColor(renderer, 0, 120, 30, 255);
    SDL_RenderFillRect(renderer, &btn->position);
    SDL_SetRenderDrawColor(renderer, 0, 255, 80, 255);
    SDL_RenderDrawRect(renderer, &btn->position);
}




static void build_submenu(GameState *game)
{
    SubMenu *sm = &game->submenu;
    sm->hovered = -1;

    switch (game->current_scene)
    {
        case SCENE_GAME:
            sm->count     = 4;
            sm->labels[0] = "[ NOUVELLE PARTIE ]";
            sm->labels[1] = "[ CONTINUER ]";
            sm->labels[2] = "[ CHARGER SAUVEGARDE ]";
            sm->labels[3] = "[ RETOUR ]";
            break;

        case SCENE_OPTIONS:
            sm->count     = 4;
            sm->labels[0] = "[ MUSIQUE ]";
            sm->labels[1] = "[ EFFETS SONORES ]";
            sm->labels[2] = "[ PLEIN ECRAN ]";
            sm->labels[3] = "[ RETOUR ]";
            break;

        case SCENE_SCORE:
            sm->count     = 2;
            sm->labels[0] = "[ EFFACER SCORES ]";
            sm->labels[1] = "[ RETOUR ]";
            break;

        default:
            sm->count = 0;
            return;
    }

    for (int i = 0; i < sm->count; i++)
    {
        sm->rects[i] = (SDL_Rect){
            SUBMENU_BTN_X,
            SUBMENU_BTN_Y0 + i * SUBMENU_BTN_GAP,
            SUBMENU_BTN_W,
            SUBMENU_BTN_H
        };
    }
}

static void draw_submenu(GameState *game,
                          const char *title,
                          SDL_Color accent)
{
    SDL_Renderer *r = game->renderer;
    SubMenu      *sm = &game->submenu;

    SDL_SetRenderDrawColor(r, 5, 20, 5, 255);
    SDL_RenderClear(r);

   
    int box_x = SUBMENU_BTN_X - 40;
    int box_y = SUBMENU_BOX_Y;
    int box_w = SUBMENU_BTN_W + 80;
    int box_h = 70 + sm->count * SUBMENU_BTN_GAP + 20;
    SDL_Rect box = { box_x, box_y, box_w, box_h };

    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(r, 0, 30, 0, 230);
    SDL_RenderFillRect(r, &box);

  
    SDL_Rect top_bar = { box_x, box_y, box_w, 65 };
    SDL_SetRenderDrawColor(r, accent.r / 3, accent.g / 3, accent.b / 3, 255);
    SDL_RenderFillRect(r, &top_bar);


    SDL_SetRenderDrawColor(r, accent.r, accent.g, accent.b, 255);
    SDL_RenderDrawRect(r, &box);
    SDL_Rect inner = { box_x + 3, box_y + 3, box_w - 6, box_h - 6 };
    SDL_SetRenderDrawColor(r, accent.r, accent.g, accent.b, 80);
    SDL_RenderDrawRect(r, &inner);

    
    SDL_Rect deco1 = { box_x + 20, box_y + 20, 22, 22 };
    SDL_Rect deco2 = { box_x + box_w - 42, box_y + 20, 22, 22 };
    SDL_SetRenderDrawColor(r, accent.r, accent.g, accent.b, 200);
    SDL_RenderFillRect(r, &deco1);
    SDL_RenderFillRect(r, &deco2);
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);


    for (int i = 0; i < sm->count; i++)
    {
        SDL_Rect *btn = &sm->rects[i];
        int is_back   = (i == sm->count - 1);  

        if (sm->hovered == i)
        {
            SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
            float pulse = 0.5f + 0.5f * sinf(game->frame * 0.12f);
            Uint8 ga    = (Uint8)(40 + 60 * pulse);
            SDL_Rect glow = { btn->x - 10, btn->y - 8,
                              btn->w + 20, btn->h + 16 };
            SDL_SetRenderDrawColor(r, accent.r, accent.g, accent.b, ga);
            SDL_RenderFillRect(r, &glow);
            SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);

            SDL_SetRenderDrawColor(r, accent.r / 2, accent.g / 2, accent.b / 2, 255);
        }
        else if (is_back)
        {
            SDL_SetRenderDrawColor(r, 0, 80, 0, 255);
        }
        else
        {
            SDL_SetRenderDrawColor(r, 0, 50, 0, 255);
        }
        SDL_RenderFillRect(r, btn);

        SDL_SetRenderDrawColor(r, accent.r, accent.g, accent.b, 255);
        SDL_RenderDrawRect(r, btn);
    }

    (void)title;  
}



int init(GameState *game)
{
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) != 0) {
        printf("ERROR: SDL_Init: %s\n", SDL_GetError());
        return 0;
    }
    if (!(IMG_Init(IMG_INIT_PNG | IMG_INIT_JPG) & (IMG_INIT_PNG | IMG_INIT_JPG))) {
        printf("ERROR: IMG_Init: %s\n", IMG_GetError());
        return 0;
    }
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0)
        printf("WARNING: Mix_OpenAudio: %s\n", Mix_GetError());

    game->window = SDL_CreateWindow(
        "THE MATRIX",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        WINDOW_WIDTH, WINDOW_HEIGHT,
        SDL_WINDOW_SHOWN
    );
    if (game->window == NULL) {
        printf("ERROR: SDL_CreateWindow: %s\n", SDL_GetError());
        return 0;
    }

    game->renderer = SDL_CreateRenderer(
        game->window, -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
    );
    if (game->renderer == NULL) {
        printf("ERROR: SDL_CreateRenderer: %s\n", SDL_GetError());
        return 0;
    }

    SDL_RenderSetLogicalSize(game->renderer, WINDOW_WIDTH, WINDOW_HEIGHT);

    game->bg_texture         = load_texture(game->renderer, "assets/background.png");
    game->matrixlogo_texture = load_texture_colorkey(game->renderer, "assets/matrixlogo.png", 255, 255, 255);
    game->badge_texture      = load_texture(game->renderer, "assets/logo.png");
    game->morpheus_texture   = load_texture_colorkey(game->renderer, "assets/morpheus.png", 255, 255, 255);
    game->neo_texture        = load_texture_colorkey(game->renderer, "assets/neo.png", 255, 255, 255);

    game->click_sound = Mix_LoadWAV("assets/click.wav");
    if (game->click_sound == NULL)
        printf("WARNING: click.wav not found\n");

    game->bg_music = Mix_LoadMUS("assets/music.mp3");
    if (game->bg_music != NULL) {
        Mix_VolumeMusic(80);
        Mix_PlayMusic(game->bg_music, -1);
    } else {
        printf("WARNING: music.mp3 not found\n");
    }

    /* Main menu buttons */
    game->buttons[JOUER].position   = (SDL_Rect){ BTN_CENTER_X, BTN_Y_JOUER,    BTN_W, BTN_H };
    game->buttons[JOUER].normal     = load_texture_colorkey(game->renderer, "assets/btn_jouer.png",   255, 255, 255);
    game->buttons[JOUER].hover      = load_texture_colorkey(game->renderer, "assets/btn_jouer_h.png", 255, 255, 255);
    game->buttons[JOUER].label      = "[ JOUER ]";
    game->buttons[JOUER].is_hovered = 0;

    game->buttons[OPTION].position   = (SDL_Rect){ BTN_CENTER_X, BTN_Y_OPTION,  BTN_W, BTN_H };
    game->buttons[OPTION].normal     = load_texture_colorkey(game->renderer, "assets/btn_option.png",   255, 255, 255);
    game->buttons[OPTION].hover      = load_texture_colorkey(game->renderer, "assets/btn_option_h.png", 255, 255, 255);
    game->buttons[OPTION].label      = "[ OPTION ]";
    game->buttons[OPTION].is_hovered = 0;

    game->buttons[SCORE].position   = (SDL_Rect){ BTN_CENTER_X, BTN_Y_SCORE,   BTN_W, BTN_H };
    game->buttons[SCORE].normal     = load_texture_colorkey(game->renderer, "assets/btn_score.png",   255, 255, 255);
    game->buttons[SCORE].hover      = load_texture_colorkey(game->renderer, "assets/btn_score_h.png", 255, 255, 255);
    game->buttons[SCORE].label      = "[ MEILLEUR SCORE ]";
    game->buttons[SCORE].is_hovered = 0;

    game->buttons[HISTOIRE].position   = (SDL_Rect){ BTN_CENTER_X, BTN_Y_HISTOIRE, BTN_W, BTN_H };
    game->buttons[HISTOIRE].normal     = load_texture_colorkey(game->renderer, "assets/btn_histoire.png",   255, 255, 255);
    game->buttons[HISTOIRE].hover      = load_texture_colorkey(game->renderer, "assets/btn_histoire_h.png", 255, 255, 255);
    game->buttons[HISTOIRE].label      = "[ HISTOIRE ]";
    game->buttons[HISTOIRE].is_hovered = 0;

    game->buttons[QUITTER].position   = (SDL_Rect){ BTN_QUIT_X, BTN_QUIT_Y, BTN_QUIT_W, BTN_QUIT_H };
    game->buttons[QUITTER].normal     = load_texture_colorkey(game->renderer, "assets/btn_quitter.png",   255, 255, 255);
    game->buttons[QUITTER].hover      = load_texture_colorkey(game->renderer, "assets/btn_quitter_h.png", 255, 255, 255);
    game->buttons[QUITTER].label      = "[ QUITTER ]";
    game->buttons[QUITTER].is_hovered = 0;

    game->running       = 1;
    game->frame         = 0;
    game->volume        = 64;
    game->fullscreenState = 0;
    game->current_scene = SCENE_MENU;
    game->submenu.count   = 0;
    game->submenu.hovered = -1;

    // Initialize Options Buttons
    game->opt_bg = load_texture(game->renderer, "assets/fond1.jpeg");
    
    // Using simple layouts from the original menu.c
    game->opt_buttons[0].normal = load_texture(game->renderer, "assets/a1.jpeg");
    game->opt_buttons[0].hover  = load_texture(game->renderer, "assets/a2.jpeg");
    game->opt_buttons[1].normal = load_texture(game->renderer, "assets/d1.jpeg");
    game->opt_buttons[1].hover  = load_texture(game->renderer, "assets/d2.jpeg");
    game->opt_buttons[2].normal = load_texture(game->renderer, "assets/p1.jpeg");
    game->opt_buttons[2].hover  = load_texture(game->renderer, "assets/p2.jpeg");
    game->opt_buttons[3].normal = load_texture(game->renderer, "assets/n1.jpeg");
    game->opt_buttons[3].hover  = load_texture(game->renderer, "assets/n2.jpeg");
    game->opt_buttons[4].normal = load_texture(game->renderer, "assets/re1.jpeg");
    game->opt_buttons[4].hover  = load_texture(game->renderer, "assets/re2.jpeg");
    game->opt_buttons[5].normal = load_texture(game->renderer, "assets/r1.jpeg");
    game->opt_buttons[5].hover  = load_texture(game->renderer, "assets/r2.jpeg");

    return 1;
}

static void draw_options(GameState *game)
{
    SDL_Renderer *r = game->renderer;
    int w = WINDOW_WIDTH;
    int h = WINDOW_HEIGHT;
    int mx, my;
    SDL_GetMouseState(&mx, &my);
    SDL_Point p = {mx, my};

    // Update positions dynamically if window size changes, but here we have fixed WINDOW_WIDTH/HEIGHT
    game->opt_buttons[0].position = (SDL_Rect){w/4, h/6, w/4, h/12}; // Volume Up
    game->opt_buttons[1].position = (SDL_Rect){w/4, h/3, w/4, h/12}; // Volume Down
    game->opt_buttons[5].position = (SDL_Rect){w/4, h/2, w/4, h/12}; // Retour
    game->opt_buttons[4].position = (SDL_Rect){w/2 + w/8, h/6, w/4, h/12}; // Reset
    game->opt_buttons[3].position = (SDL_Rect){w/2 + w/8, h/3, w/4, h/12}; // Normal
    game->opt_buttons[2].position = (SDL_Rect){w/2 + w/8, h/2, w/4, h/12}; // Fullscreen

    SDL_RenderClear(r);
    if (game->opt_bg)
        SDL_RenderCopy(r, game->opt_bg, NULL, NULL);
    else
        SDL_SetRenderDrawColor(r, 0, 0, 0, 255);

    for (int i = 0; i < 6; i++)
    {
        Button *btn = &game->opt_buttons[i];
        btn->is_hovered = SDL_PointInRect(&p, &btn->position);
        if (btn->is_hovered)
            SDL_RenderCopy(r, btn->hover, NULL, &btn->position);
        else
            SDL_RenderCopy(r, btn->normal, NULL, &btn->position);
    }
}




static void open_scene(GameState *game, Scene scene)
{
    if (game->click_sound != NULL)
        Mix_PlayChannel(-1, game->click_sound, 0);
    game->current_scene = scene;
    build_submenu(game);
}

void handle_input(GameState *game)
{
    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
       
        if (event.type == SDL_QUIT)
        {
            game->running = 0;
            return;
        }

        if (event.type == SDL_KEYDOWN)
        {
            SDL_Keycode sym = event.key.keysym.sym;

            if (sym == SDLK_ESCAPE)
            {
                if (game->current_scene != SCENE_MENU)
                    open_scene(game, SCENE_MENU);
                else
                    game->running = 0;
                return;
            }

           
            if (game->current_scene == SCENE_MENU)
            {
                if (sym == SDLK_j)        { open_scene(game, SCENE_GAME);    return; }
                if (sym == SDLK_o)        { open_scene(game, SCENE_OPTIONS); return; }
                if (sym == SDLK_m)        { open_scene(game, SCENE_SCORE);   return; }
            }
        }

     
        if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT)
        {
            SDL_Point click = { event.button.x, event.button.y };

           
            if (game->current_scene == SCENE_OPTIONS)
            {
                SDL_Point click = { event.button.x, event.button.y };
                
                // Volume +
                if (SDL_PointInRect(&click, &game->opt_buttons[0].position)) {
                    game->volume += 8;
                    if (game->volume > 128) game->volume = 128;
                    Mix_VolumeMusic(game->volume);
                }
                // Volume -
                if (SDL_PointInRect(&click, &game->opt_buttons[1].position)) {
                    game->volume -= 8;
                    if (game->volume < 0) game->volume = 0;
                    Mix_VolumeMusic(game->volume);
                }
                // Fullscreen
                if (SDL_PointInRect(&click, &game->opt_buttons[2].position)) {
                    SDL_SetWindowFullscreen(game->window, SDL_WINDOW_FULLSCREEN_DESKTOP);
                    game->fullscreenState = 1;
                }
                // Normal
                if (SDL_PointInRect(&click, &game->opt_buttons[3].position)) {
                    SDL_SetWindowFullscreen(game->window, 0);
                    SDL_SetWindowSize(game->window, WINDOW_WIDTH, WINDOW_HEIGHT);
                    game->fullscreenState = 0;
                }
                // Reset
                if (SDL_PointInRect(&click, &game->opt_buttons[4].position)) {
                    game->volume = 64;
                    Mix_VolumeMusic(game->volume);
                    SDL_SetWindowFullscreen(game->window, 0);
                    SDL_SetWindowSize(game->window, WINDOW_WIDTH, WINDOW_HEIGHT);
                    game->fullscreenState = 0;
                }
                // Retour
                if (SDL_PointInRect(&click, &game->opt_buttons[5].position)) {
                    open_scene(game, SCENE_MENU);
                }
                return;
            }

            if (game->current_scene != SCENE_MENU &&
                game->current_scene != SCENE_OPTIONS &&
                game->current_scene != SCENE_HISTOIRE)
            {
                SubMenu *sm = &game->submenu;
                for (int i = 0; i < sm->count; i++)
                {
                    if (SDL_PointInRect(&click, &sm->rects[i]))
                    {
                        if (game->click_sound != NULL)
                            Mix_PlayChannel(-1, game->click_sound, 0);

                        
                        if (i == sm->count - 1)
                        {
                            open_scene(game, SCENE_MENU);
                        }
                        else
                        {
                           
                            printf("Sous-menu action: %s\n", sm->labels[i]);
                        }
                        return;
                    }
                }
                return;  
            }

           
            if (game->current_scene == SCENE_HISTOIRE)
            {
                SDL_Rect back_btn = { WINDOW_WIDTH/2 - 150,
                                      WINDOW_HEIGHT/2 + 120, 300, 55 };
                if (SDL_PointInRect(&click, &back_btn))
                {
                    if (game->click_sound != NULL)
                        Mix_PlayChannel(-1, game->click_sound, 0);
                    open_scene(game, SCENE_MENU);
                }
                return;
            }

           
            for (int i = 0; i < BUTTON_COUNT; i++)
            {
                if (SDL_PointInRect(&click, &game->buttons[i].position))
                {
                    switch (i)
                    {
                        case JOUER:    open_scene(game, SCENE_GAME);    break;
                        case OPTION:   open_scene(game, SCENE_OPTIONS); break;
                        case SCORE:    open_scene(game, SCENE_SCORE);   break;
                        case HISTOIRE: open_scene(game, SCENE_HISTOIRE); break;
                        case QUITTER:
                            if (game->click_sound != NULL)
                                Mix_PlayChannel(-1, game->click_sound, 0);
                            game->running = 0;
                            break;
                    }
                    return;
                }
            }
        }
    }


    int mouse_x, mouse_y;
    SDL_GetMouseState(&mouse_x, &mouse_y);
    SDL_Point mouse = { mouse_x, mouse_y };

    if (game->current_scene == SCENE_MENU)
    {
        for (int i = 0; i < BUTTON_COUNT; i++)
            game->buttons[i].is_hovered = SDL_PointInRect(&mouse, &game->buttons[i].position);
    }
    else if (game->current_scene != SCENE_HISTOIRE)
    {
        SubMenu *sm = &game->submenu;
        sm->hovered = -1;
        for (int i = 0; i < sm->count; i++)
            if (SDL_PointInRect(&mouse, &sm->rects[i]))
                sm->hovered = i;
    }
}


static void draw_scene_histoire(SDL_Renderer *r, int frame)
{
    SDL_Color c = { 200, 0, 255, 255 };

    SDL_SetRenderDrawColor(r, 5, 20, 5, 255);
    SDL_RenderClear(r);

    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
    SDL_Rect box = { WINDOW_WIDTH/2 - 420, WINDOW_HEIGHT/2 - 220, 840, 440 };
    SDL_SetRenderDrawColor(r, 0, 30, 0, 230);
    SDL_RenderFillRect(r, &box);

    SDL_Rect top_bar = { box.x, box.y, box.w, 65 };
    SDL_SetRenderDrawColor(r, c.r/3, c.g/3, c.b/3, 255);
    SDL_RenderFillRect(r, &top_bar);

    SDL_SetRenderDrawColor(r, c.r, c.g, c.b, 255);
    SDL_RenderDrawRect(r, &box);
    SDL_Rect inner = { box.x+3, box.y+3, box.w-6, box.h-6 };
    SDL_SetRenderDrawColor(r, c.r, c.g, c.b, 80);
    SDL_RenderDrawRect(r, &inner);

    SDL_Rect deco1 = { box.x + 20, box.y + 20, 25, 25 };
    SDL_Rect deco2 = { box.x + box.w - 45, box.y + 20, 25, 25 };
    SDL_SetRenderDrawColor(r, c.r, c.g, c.b, 200);
    SDL_RenderFillRect(r, &deco1);
    SDL_RenderFillRect(r, &deco2);
    SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);

 
    float pulse     = 0.5f + 0.5f * sinf(frame * 0.12f);
    Uint8 bri       = (Uint8)(100 + 55 * pulse);
    SDL_Rect back   = { WINDOW_WIDTH/2 - 150, box.y + box.h - 80, 300, 55 };
    SDL_SetRenderDrawColor(r, 0, bri / 2, 0, 255);
    SDL_RenderFillRect(r, &back);
    SDL_SetRenderDrawColor(r, c.r, c.g, c.b, 255);
    SDL_RenderDrawRect(r, &back);
}

void draw(GameState *game)
{
    SDL_Renderer *r = game->renderer;

    if (game->current_scene == SCENE_GAME) {
        SDL_Color c = { 0, 255, 80, 255 };
        draw_submenu(game, "SAUVEGARDE & CHARGEMENT", c);
        SDL_RenderPresent(r);
        return;
    }
    if (game->current_scene == SCENE_OPTIONS) {
        draw_options(game);
        SDL_RenderPresent(r);
        return;
    }
    if (game->current_scene == SCENE_SCORE) {
        SDL_Color c = { 255, 200, 0, 255 };
        draw_submenu(game, "MEILLEURS SCORES", c);
        SDL_RenderPresent(r);
        return;
    }
    if (game->current_scene == SCENE_HISTOIRE) {
        draw_scene_histoire(r, game->frame);
        SDL_RenderPresent(r);
        return;
    }

 
    SDL_SetRenderDrawColor(r, 5, 20, 5, 255);
    SDL_RenderClear(r);

    SDL_Rect bg_rect    = { 0, 0, WINDOW_WIDTH, WINDOW_HEIGHT };
    draw_texture(r, game->bg_texture, &bg_rect);

    SDL_Rect morph_rect = { MORPH_X, MORPH_Y, MORPH_W, MORPH_H };
    draw_texture(r, game->morpheus_texture, &morph_rect);

    SDL_Rect neo_rect   = { NEO_X, NEO_Y, NEO_W, NEO_H };
    draw_texture(r, game->neo_texture, &neo_rect);

    SDL_Rect ml_rect    = { MATRIXLOGO_X, MATRIXLOGO_Y, MATRIXLOGO_W, MATRIXLOGO_H };
    draw_texture(r, game->matrixlogo_texture, &ml_rect);

    SDL_Rect badge_rect = { BADGE_X, BADGE_Y, BADGE_W, BADGE_H };
    draw_texture(r, game->badge_texture, &badge_rect);

    for (int i = 0; i < BUTTON_COUNT; i++) {
        Button *btn = &game->buttons[i];

        if (btn->is_hovered) {
            SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_BLEND);
            float pulse      = 0.5f + 0.5f * sinf(game->frame * 0.1f);
            Uint8 glow_alpha = (Uint8)(40 + 60 * pulse);
            SDL_Rect glow    = {
                btn->position.x - 12, btn->position.y - 12,
                btn->position.w + 24, btn->position.h + 24
            };
            SDL_SetRenderDrawColor(r, 0, 220, 60, glow_alpha);
            SDL_RenderFillRect(r, &glow);
            SDL_SetRenderDrawBlendMode(r, SDL_BLENDMODE_NONE);

            if (btn->hover != NULL)
                SDL_RenderCopy(r, btn->hover, NULL, &btn->position);
            else
                draw_fallback_button(r, btn);
        } else {
            if (btn->normal != NULL)
                SDL_RenderCopy(r, btn->normal, NULL, &btn->position);
            else
                draw_fallback_button(r, btn);
        }
    }

    SDL_RenderPresent(r);
}


void cleanup(GameState *game)
{
    for (int i = 0; i < BUTTON_COUNT; i++) {
        if (game->buttons[i].normal != NULL) SDL_DestroyTexture(game->buttons[i].normal);
        if (game->buttons[i].hover  != NULL) SDL_DestroyTexture(game->buttons[i].hover);
    }
    if (game->bg_texture)         SDL_DestroyTexture(game->bg_texture);
    if (game->matrixlogo_texture) SDL_DestroyTexture(game->matrixlogo_texture);
    if (game->badge_texture)      SDL_DestroyTexture(game->badge_texture);
    if (game->morpheus_texture)   SDL_DestroyTexture(game->morpheus_texture);
    if (game->neo_texture)        SDL_DestroyTexture(game->neo_texture);
    if (game->opt_bg)             SDL_DestroyTexture(game->opt_bg);
    for (int i = 0; i < 6; i++) {
        if (game->opt_buttons[i].normal) SDL_DestroyTexture(game->opt_buttons[i].normal);
        if (game->opt_buttons[i].hover)  SDL_DestroyTexture(game->opt_buttons[i].hover);
    }
    if (game->click_sound)        Mix_FreeChunk(game->click_sound);
    if (game->bg_music)         { Mix_HaltMusic(); Mix_FreeMusic(game->bg_music); }
    Mix_CloseAudio();
    IMG_Quit();
    SDL_DestroyRenderer(game->renderer);
    SDL_DestroyWindow(game->window);
    SDL_Quit();
}

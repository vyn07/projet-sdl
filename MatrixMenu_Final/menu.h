#ifndef MENU_H
#define MENU_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>

#define WINDOW_WIDTH    1280
#define WINDOW_HEIGHT    720
#define TARGET_FPS        60
#define BUTTON_COUNT       5

#define BTN_W            500
#define BTN_H             80
#define BTN_CENTER_X     ((WINDOW_WIDTH / 2) - (BTN_W / 2))
#define BTN_GAP           88
#define BTN_Y_JOUER      295
#define BTN_Y_OPTION     (BTN_Y_JOUER + BTN_GAP)
#define BTN_Y_SCORE      (BTN_Y_JOUER + BTN_GAP * 2)
#define BTN_Y_HISTOIRE   (BTN_Y_JOUER + BTN_GAP * 3)

#define BTN_QUIT_W       260
#define BTN_QUIT_H        70
#define BTN_QUIT_X       (WINDOW_WIDTH  - BTN_QUIT_W - 24)
#define BTN_QUIT_Y       (WINDOW_HEIGHT - BTN_QUIT_H - 16)

#define MATRIXLOGO_W     1100
#define MATRIXLOGO_H     320
#define MATRIXLOGO_X     ((WINDOW_WIDTH / 2) - (MATRIXLOGO_W / 2) - 60)
#define MATRIXLOGO_Y     15

#define BADGE_W          220
#define BADGE_H          220
#define BADGE_X          (WINDOW_WIDTH - BADGE_W - 10)
#define BADGE_Y          15

#define MORPH_W          240
#define MORPH_H          420
#define MORPH_X          10
#define MORPH_Y          (WINDOW_HEIGHT - MORPH_H)

#define NEO_W            240
#define NEO_H            420
#define NEO_X            (WINDOW_WIDTH - NEO_W - 10)
#define NEO_Y            (WINDOW_HEIGHT - NEO_H)

/* Sub-menu button geometry */
#define SUBMENU_BTN_W    380
#define SUBMENU_BTN_H     55
#define SUBMENU_BTN_X    ((WINDOW_WIDTH / 2) - (SUBMENU_BTN_W / 2))
#define SUBMENU_BTN_GAP   68
#define SUBMENU_BOX_Y    ((WINDOW_HEIGHT / 2) - 220)
#define SUBMENU_BTN_Y0   (SUBMENU_BOX_Y + 85)
#define SUBMENU_MAX        5

typedef enum {
    SCENE_MENU = 0,
    SCENE_GAME,
    SCENE_OPTIONS,
    SCENE_SCORE,
    SCENE_HISTOIRE
} Scene;

typedef enum {
    JOUER    = 0,
    OPTION   = 1,
    SCORE    = 2,
    HISTOIRE = 3,
    QUITTER  = 4
} ButtonID;

typedef struct {
    SDL_Rect    position;
    SDL_Texture *normal;
    SDL_Texture *hover;
    const char  *label;
    int          is_hovered;
} Button;

typedef struct {
    int        count;
    SDL_Rect   rects[SUBMENU_MAX];
    const char *labels[SUBMENU_MAX];
    int        hovered;
} SubMenu;

typedef struct {
    SDL_Window   *window;
    SDL_Renderer *renderer;
    SDL_Texture  *bg_texture;
    SDL_Texture  *matrixlogo_texture;
    SDL_Texture  *badge_texture;
    SDL_Texture  *morpheus_texture;
    SDL_Texture  *neo_texture;
    Button        buttons[BUTTON_COUNT];
    Mix_Chunk    *click_sound;
    Mix_Music    *bg_music;
    SDL_Texture  *opt_bg;
    int           running;
    int           frame;
    int           volume;
    int           fullscreenState;
    Scene         current_scene;
    SubMenu       submenu;
    Button        opt_buttons[6]; // VolumeUp, VolumeDown, Fullscreen, NormalScreen, Reset, Retour
} GameState;

int  init(GameState *game);
void handle_input(GameState *game);
void draw(GameState *game);
void cleanup(GameState *game);

#endif

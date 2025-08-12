#include "CL/cl.h"
#define SDL_MAIN_HANDLED
#include "SDL2/SDL.h"
#include "SDL2/SDL_ttf.h"
#include "game_local.h"
#include "game.h"



int game_draw_ui(struct game *g);



int game_draw_connect(struct game *g)
{
    SDL_Surface *surface;

    // textures
    surface = SDL_LoadBMP("resources/ui/menu_texturemap.bmp");
    if (!surface) {SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "SDL_LoadBMP returned NULL: %s", SDL_GetError());}
    g->gfx.textures[TEXTURE_TOP_MENU_MAP] = SDL_CreateTextureFromSurface(g->gfx.render, surface);
    if (!g->gfx.textures[TEXTURE_TOP_MENU_MAP]) {SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "SDL_CreateTextureFromSurface returned NULL: %s", SDL_GetError());}


    // cursors
    surface = SDL_LoadBMP("resources/ui/cursors/base.bmp");
    if (!surface) {SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "SDL_LoadBMP returned NULL: %s", SDL_GetError());}
    g->gfx.cursors[CURSOR_BASE] = SDL_CreateColorCursor(surface, 5, 1);
    if (!g->gfx.cursors[CURSOR_BASE]) {SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "SDL_CreateColorCursor returned NULL: %s", SDL_GetError());}

    surface = SDL_LoadBMP("resources/ui/cursors/wait.bmp");
    if (!surface) {SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "SDL_LoadBMP returned NULL: %s", SDL_GetError());}
    g->gfx.cursors[CURSOR_WAIT] = SDL_CreateColorCursor(surface, 5, 1);
    if (!g->gfx.cursors[CURSOR_WAIT]) {SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "SDL_CreateColorCursor returned NULL: %s", SDL_GetError());}

    surface = SDL_LoadBMP("resources/ui/cursors/resize.bmp");
    if (!surface) {SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "SDL_LoadBMP returned NULL: %s", SDL_GetError());}
    g->gfx.cursors[CURSOR_RESIZE] = SDL_CreateColorCursor(surface, 10, 10);
    if (!g->gfx.cursors[CURSOR_RESIZE]) {SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "SDL_CreateColorCursor returned NULL: %s", SDL_GetError());}

    SDL_SetCursor(g->gfx.cursors[CURSOR_BASE]);

    // fonts
    font_init(g->gfx.fonts + 0, g->gfx.render, "resources/ui/menu.ttf", 128);

    // left bar size
    g->ui.i.left_bar_size = g->gfx.w / 10;
    if (g->ui.i.left_bar_size < 300) g->ui.i.left_bar_size = 300;

    g->ui.i.cam = (SDL_FPoint){0.0, 0.0};
    g->ui.i.scale = 1.0;
    g->ui.i.fps_lock = 1;
    g->ui.i.draw_field = 1;
    g->ui.i.preferred_fps = 10;
    g->ui.prev_step = 0;
    g->ui.prev_step_time = 0;

    return 0;
}



int game_draw(struct game *g)
{
    int err;

    SDL_SetRenderDrawColor(g->gfx.render, 0, 0, 0, 255);
    SDL_RenderClear(g->gfx.render);

    err = game_draw_ui(g);
    if (err) { SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error [%d] in draw_ui() ...", err);}

    if (g->ui.i.draw_field)
    {
        err = game_draw_state(g);
        if (err) { SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error [%d] in draw_state() ...", err);}
    }

    SDL_RenderPresent(g->gfx.render);

    return 0;
}


int game_draw_ui(struct game *g)
{
    int err;

    // mouse actions
    {
        int x, y;
        SDL_GetMouseState(&x, &y);
        if (abs(x - g->ui.i.left_bar_size) < MARGIN_TO_DRAG)
        {
            SDL_SetCursor(g->gfx.cursors[CURSOR_RESIZE]);
        }
        else
        {
            SDL_SetCursor(g->gfx.cursors[CURSOR_BASE]);
        }
    }

    // other draw

    int used_pos = 0;

    { // left bar body
        SDL_Rect dest = {0, 0, g->ui.i.left_bar_size, g->gfx.h};
        RN(SDL_SetRenderDrawColor(g->gfx.render, 255, 255, 255, 255))
        RN(SDL_RenderDrawRect(g->gfx.render, &dest))
    }
    { // left bar file io.
        const int PAD = 10;
        int size = g->ui.i.left_bar_size - 2*PAD;
        int x = PAD, y = PAD, texture_id = 0;
        if (size > 100) size = 100;
        #define BUTTON(BTN_TYPE) { \
            SDL_Rect src = {50 * texture_id++, 0, 50, 50}; \
            g->ui.buttons[BTN_TYPE] = (SDL_Rect){x, y, size, size}; \
            RN(SDL_RenderCopy(g->gfx.render, g->gfx.textures[TEXTURE_TOP_MENU_MAP], &src, g->ui.buttons + BTN_TYPE)) \
            x += size + 2*PAD; if (x + size > g->ui.i.left_bar_size - PAD) {x = PAD; y += size + 2*PAD;} \
        }
        BUTTON(UI_BUTTON_NEW_FILE)
        BUTTON(UI_BUTTON_OPEN_FILE)
        BUTTON(UI_BUTTON_SAVE_FILE)
        SDL_SetTextureColorMod(g->gfx.textures[TEXTURE_TOP_MENU_MAP], 255 * (1-g->ui.i.fps_lock), 255 * g->ui.i.fps_lock, 0);
        BUTTON(UI_BUTTON_FPS_LOCK)
        SDL_SetTextureColorMod(g->gfx.textures[TEXTURE_TOP_MENU_MAP], 255 * (1-g->ui.i.draw_field), 255 * g->ui.i.draw_field, 0);
        BUTTON(UI_BUTTON_DRAW_FIELD)
        SDL_SetTextureColorMod(g->gfx.textures[TEXTURE_TOP_MENU_MAP], 255, 255, 255);
        #undef BUTTON
        used_pos = y + size + PAD;
    }
    { // left bar stats window
        char s[32];
        SDL_Rect dest = {10, used_pos + 10, g->ui.i.left_bar_size - 20, 30};
        sprintf(s, "Age: %d", g->g.step);
        font_render_line(g->gfx.fonts[0], g->gfx.render, s, &dest, (SDL_Color){255, 255, 255});
        used_pos += dest.h + 20;

        float years_milisec;
        Uint64 t = SDL_GetTicks64();
        dest = (SDL_Rect){10, used_pos + 10, g->ui.i.left_bar_size - 20, 30};
        if (t - g->ui.prev_step_time)
            years_milisec = (float)(g->g.step - g->ui.prev_step) / (t - g->ui.prev_step_time);
        else
            years_milisec = INFINITY;
        g->ui.prev_step_time = t;
        g->ui.prev_step = g->g.step;
        if (years_milisec > 0.1)
            sprintf(s, "%.1fk years/sec.", years_milisec);
        else
            sprintf(s, "%.1f years/sec.", years_milisec * 1000.0);
        font_render_line(g->gfx.fonts[0], g->gfx.render, s, &dest, (SDL_Color){255, 255, 255});
        used_pos += dest.h + 20;
    }


    return 0;
}

#include "CL/cl.h"
#define SDL_MAIN_HANDLED
#include "SDL2/SDL.h"
#include "SDL2/SDL_ttf.h"
#include "game_local.h"
#include "game.h"




int game_connect(struct game **g)
{
    int err;

    { // initialize libraries
        *g = calloc(sizeof(**g), 1);
        if(!*g) { SDL_LogCritical(SDL_LOG_CATEGORY_APPLICATION, "Error [malloc] at allocation of game structure..."); return 1;}

        err = SDL_Init(SDL_INIT_EVERYTHING);
        if (err) { SDL_LogCritical(SDL_LOG_CATEGORY_APPLICATION, "Error [%d] at SDL_Init [%s]...", err, SDL_GetError()); return err;}

        err = TTF_Init();
        if (err) { SDL_LogCritical(SDL_LOG_CATEGORY_APPLICATION, "Error [%d] at SDL_Init [%s]...", err, TTF_GetError()); return err;}

        (*g)->gfx.w = 1920;
        (*g)->gfx.h = 1080;

        (*g)->gfx.window = SDL_CreateWindow("Game of live",
                                           SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                           (*g)->gfx.w, (*g)->gfx.h,
                                           SDL_WINDOW_SHOWN);
        if (!(*g)->gfx.window) { SDL_LogCritical(SDL_LOG_CATEGORY_APPLICATION, "Error [NULL] at SDL_Init [%s]...", SDL_GetError()); return err;}

        (*g)->gfx.render = SDL_CreateRenderer((*g)->gfx.window,
                                              -1,
                                              SDL_RENDERER_SOFTWARE
                                              //SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
        );
        if (!(*g)->gfx.render) { SDL_LogCritical(SDL_LOG_CATEGORY_APPLICATION, "Error [NULL] at SDL_Init [%s]...", SDL_GetError()); return err;}
    }
    { // gpu setup
        SL_init(CL_DEVICE_TYPE_ALL);

        (*g)->gpu.platform = SL_use_platform(SL_PLATFORM_BEST);
        (*g)->gpu.device = 0;

        SL_init_from_platform((*g)->gpu.platform);
        SL_init_queues_on_platform((*g)->gpu.platform);
    }

    game_draw_connect(*g);

    char buff[10][10] = {
        0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,
        0,1,1,1,0,0,0,0,0,0,
        0,0,0,1,0,0,0,0,0,0,
        0,0,1,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,
    };
    game_start_new_ex(*g, 10, 10, buff);

    return 0;
}



void game_exit(struct game *g, int errorcode)
{
    if (!errorcode)
    {
        // ask for confirmation
        int res = MessageBox(NULL,
                             "You will loss all unsaved progress. Exit?",
                             "exit",
                             MB_YESNO | MB_ICONWARNING
        );
        if (res == IDNO)
        {
            return 0; // not confirmed
        }
    }
    TTF_Quit();
    SDL_Quit();
    SL_quit();
    exit(errorcode);
}



int game_events(struct game *g)
{
    int err;
    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
        int processed = 0;
        if (event.type == SDL_QUIT)
        {
            game_exit(g, 0);
        }
        else if (event.type == SDL_KEYDOWN)
        {
        }
        else if (event.type == SDL_MOUSEBUTTONDOWN)
        {
            SDL_Point mouse = (SDL_Point){event.button.x, event.button.y};
            if (g->ui.action == UI_ACTION_NONE)
            {
                if (abs(mouse.x - g->ui.i.left_bar_size) < MARGIN_TO_DRAG)
                {
                    g->ui.action = UI_ACTION_RESIZE_BAR;
                    processed = 1;
                }
                else if (SDL_PointInRect(&mouse, g->ui.buttons + UI_BUTTON_NEW_FILE))
                {
                    SDL_SetCursor(g->gfx.cursors[CURSOR_WAIT]);
                    game_new_file(g);
                    SDL_SetCursor(g->gfx.cursors[CURSOR_BASE]);
                    processed = 1;
                }
                else if (SDL_PointInRect(&mouse, g->ui.buttons + UI_BUTTON_OPEN_FILE))
                {
                    SDL_SetCursor(g->gfx.cursors[CURSOR_WAIT]);
                    game_open_file(g);
                    SDL_SetCursor(g->gfx.cursors[CURSOR_BASE]);
                    processed = 1;
                }
                else if (SDL_PointInRect(&mouse, g->ui.buttons + UI_BUTTON_SAVE_FILE))
                {
                    SDL_SetCursor(g->gfx.cursors[CURSOR_WAIT]);
                    game_save_file(g);
                    SDL_SetCursor(g->gfx.cursors[CURSOR_BASE]);
                    processed = 1;
                }
                else if (SDL_PointInRect(&mouse, g->ui.buttons + UI_BUTTON_FPS_LOCK))
                {
                    g->ui.i.fps_lock ^= 1;
                    processed = 1;
                }
                else if (SDL_PointInRect(&mouse, g->ui.buttons + UI_BUTTON_DRAW_FIELD))
                {
                    g->ui.i.draw_field ^= 1;
                    processed = 1;
                }
            }
        }
        else if (event.type == SDL_MOUSEBUTTONUP)
        {
            if (g->ui.action == UI_ACTION_RESIZE_BAR)
            {
                g->ui.action = UI_ACTION_NONE;
                processed = 1;
            }
        }
        else if (event.type == SDL_MOUSEMOTION)
        {
            if (g->ui.action == UI_ACTION_RESIZE_BAR)
            {
                g->ui.i.left_bar_size = event.motion.x;
                if (g->ui.i.left_bar_size < 100) g->ui.i.left_bar_size = 100;
                processed = 1;
            }
            else if (g->ui.action == UI_ACTION_NONE)
            {
                if (event.motion.state & SDL_BUTTON_RMASK)
                {
                    g->ui.i.cam.x -= event.motion.xrel / g->ui.i.scale;
                    g->ui.i.cam.y -= event.motion.yrel / g->ui.i.scale;
                }
            }
        }
        else if (event.type == SDL_MOUSEWHEEL)
        {
            g->ui.i.scale *= 1.0 + 0.1 * event.wheel.y;
        }
        if (!processed)
        {
            err = game_custom_event(g, &event);
            if (err) { SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error [%d] in game_custom_event() ...", err);}
        }
    }
    return 0;
}



int game_run(struct game *g)
{
    while (1)
    {
        Uint32 time = SDL_GetTicks64(), t = time;
        do
        {
            game_process_move(g);
            t = SDL_GetTicks64();
        }
        while ((t - time) * g->ui.i.preferred_fps < 1000 && !g->ui.i.fps_lock);

        game_draw(g);
        game_events(g);
    }
    return 0;
}


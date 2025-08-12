#include "CL/cl.h"
#define SDL_MAIN_HANDLED
#include "SDL2/SDL.h"
#include "game_local.h"
#include "game.h"



int game_custom_event(struct game *g, SDL_Event *event)
{
    if (event->type == SDL_MOUSEBUTTONDOWN)
    {
        if (event->button.button == SDL_BUTTON_LEFT)
        {
            SDL_Point screen_shift = {g->ui.i.left_bar_size - g->ui.i.scale * g->ui.i.cam.x, - g->ui.i.scale * g->ui.i.cam.y};
            int x = event->button.x - screen_shift.x;
            int y = event->button.y - screen_shift.y;


            int cx = x / g->ui.i.scale;
            int cy = y / g->ui.i.scale;
            if (0 <= cx && cx < g->g.w && 0 <= cy && cy < g->g.h)
            {
                g->g.field[cy * g->g.w + cx] ^= 1;
                g->gpu.dirty = 1;
            }
        }
    }
    if (event->type == SDL_MOUSEMOTION)
    {
        if (event->motion.state & SDL_BUTTON_LMASK)
        {
            SDL_Point screen_shift = {g->ui.i.left_bar_size - g->ui.i.scale * g->ui.i.cam.x, - g->ui.i.scale * g->ui.i.cam.y};
            int x = event->button.x - screen_shift.x;
            int y = event->button.y - screen_shift.y;
            int px = event->motion.x - event->motion.xrel - screen_shift.x;
            int py = event->motion.y - event->motion.yrel - screen_shift.y;


            int cx = x / g->ui.i.scale;
            int cy = y / g->ui.i.scale;
            int cpx = px / g->ui.i.scale;
            int cpy = py / g->ui.i.scale;
            if (cx != cpx || cy != cpy)
            {
                if (0 <= cx && cx < g->g.w && 0 <= cy && cy < g->g.h)
                {
                    g->g.field[cy * g->g.w + cx] ^= 1;
                    g->gpu.dirty = 1;
                }
            }
        }
    }
    if (event->type == SDL_KEYDOWN)
    {
        if (event->key.keysym.scancode == SDL_SCANCODE_SPACE)
        {
            g->gpu.pause ^= 1;
        }
    }
    return 0;
}

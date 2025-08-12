#include "CL/cl.h"
#define SDL_MAIN_HANDLED
#include "SDL2/SDL.h"
#include "SDL2/SDL_ttf.h"
#include "game_local.h"
#include "game.h"




int game_draw_state(struct game *g)
{
    // load field
    if (!g->gpu.pause)
    {
        cl_char *ptr;
        ptr = (cl_float *) clEnqueueMapBuffer( SL_queues[g->gpu.platform][g->gpu.device],
                                              g->gpu.field[0],
                                              CL_TRUE,
                                              CL_MAP_READ,
                                              0,
                                              sizeof(cl_char) * g->g.w * g->g.h,
                                              0, NULL, NULL, NULL );

        memcpy(g->g.field, ptr, sizeof(cl_char) * g->g.w * g->g.h);

        clEnqueueUnmapMemObject(SL_queues[g->gpu.platform][g->gpu.device],
                                g->gpu.field[0],
                                ptr,
                                0, NULL, NULL);
    }
    // draw game
    SDL_SetRenderDrawColor(g->gfx.render, 255, 255, 255, 255);

    // clip
    SDL_Rect clip = {g->ui.i.left_bar_size, 0, g->gfx.w, g->gfx.h};
    clip.w -= clip.x;
    SDL_RenderSetClipRect(g->gfx.render, &clip);

    // screen
    SDL_Rect screen;
    SDL_Point screen_shift = {g->ui.i.left_bar_size - g->ui.i.scale * g->ui.i.cam.x, - g->ui.i.scale * g->ui.i.cam.y};
    {
        screen.x = 0;
        screen.y = 0;
        screen.w = g->g.w * g->ui.i.scale;
        screen.h = g->g.h * g->ui.i.scale;
        screen.x += screen_shift.x;
        screen.y += screen_shift.y;
        SDL_RenderDrawRect(g->gfx.render, &screen);
    }

    int pos = 0;
    for (int y = 0; y < g->g.h; ++y)
    {
        for (int x = 0; x < g->g.w; ++x, ++pos)
        {
            if (g->g.field[pos] != 0)
            {
                SDL_Rect r = {x,y,x+1,y+1};
                r.x = r.x * g->ui.i.scale + screen_shift.x;
                r.y = r.y * g->ui.i.scale + screen_shift.y;
                r.w = r.w * g->ui.i.scale + screen_shift.x;
                r.h = r.h * g->ui.i.scale + screen_shift.y;
                r.w -= r.x;
                r.h -= r.y;
                SDL_RenderFillRect(g->gfx.render, &r);
            }
        }
    }

    Sleep(10);

    // unclip
    SDL_RenderSetClipRect(g->gfx.render, NULL);
    return 0;
}

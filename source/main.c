#include "CL/cl.h"
#define SDL_MAIN_HANDLED
#include "SDL2/SDL.h"
#include "game.h"



int main()
{
    int err;
    struct game *g;

    err = game_connect(&g);
    if (err) { SDL_LogCritical(SDL_LOG_CATEGORY_APPLICATION, "Error [%d] at game connection...", err); return err;}

    err = game_run(g);
    if (err) { SDL_LogCritical(SDL_LOG_CATEGORY_APPLICATION, "Error [%d] at game run...", err); return err;}

    return 0;
}

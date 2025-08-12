#include "CL/cl.h"
#define SDL_MAIN_HANDLED
#include "SDL2/SDL.h"
#include "SDL2/SDL_ttf.h"
#include "game_local.h"
#include "game.h"


int game_start_new_ex(struct game *g, int w, int h, void *buffer)
{
    int err;

    g->g.w = w;
    g->g.h = h;
    g->g.field = malloc(sizeof(*g->g.field) * g->g.w * g->g.h);

    g->gpu.kernel = SL_compile_file(g->gpu.platform, g->gpu.device, "live_kernel", "source/kernel.cl", &err);
    if (err)
    {
        SDL_LogCritical(SDL_LOG_CATEGORY_APPLICATION, "Error [%d] in file compilation. try to create game later.", err);
        return 1;
    }

    g->gpu.field[0] = SL_alloc(sizeof(*g->g.field) * g->g.w * g->g.h, CL_MEM_READ_WRITE, &err);
    g->gpu.field[1] = SL_alloc(sizeof(*g->g.field) * g->g.w * g->g.h, CL_MEM_READ_WRITE, &err);

    clSetKernelArg(g->gpu.kernel, 0, sizeof(g->gpu.field[0]), &g->gpu.field[0]);
    clSetKernelArg(g->gpu.kernel, 1, sizeof(g->gpu.field[1]), &g->gpu.field[1]);
    clSetKernelArg(g->gpu.kernel, 2, sizeof(g->g.w), &g->g.w);
    clSetKernelArg(g->gpu.kernel, 3, sizeof(g->g.h), &g->g.h);


    // initialize state of game

    memcpy(g->g.field, buffer, sizeof(*g->g.field) * g->g.w * g->g.h);

    // load state on gpu
    err = clEnqueueWriteBuffer( SL_queues[g->gpu.platform][g->gpu.device],
                          g->gpu.field[0],
                          CL_TRUE,
                          0,
                          sizeof(*g->g.field) * g->g.w * g->g.h,
                          g->g.field,
                          0, NULL, NULL );

    // set camera
    g->ui.i.cam = (SDL_FPoint){-10.0, -10.0};
    g->ui.i.scale = ((float)g->gfx.w - g->ui.i.left_bar_size) / (g->g.w+20);
    if (g->ui.i.scale > (float)g->gfx.h / (g->g.h+20))
    {
        g->ui.i.scale = (float)g->gfx.h / (g->g.h+20);
    }
    return 0;
}


int game_start_new(struct game *g)
{
    int err;

    int w, h, type;

    err = system("powershell -c \"./forms/input_size.ps1; exit $LASTEXITCODE\"");

    w = err >> 16;
    h = (err & 0xFFFC) >> 2;
    type = err & 0x3;

    char *ptr = calloc(sizeof(*g->g.field),w*h);

    if (type == 0)
    {

    }
    else if (type == 1)
    {
        for (int i = 0; i < w * h / 2; ++i)
        {
            ptr[rand() % w + (rand() % h) * w] = 1;
        }
    }
    else if (type == 2)
    {
        int dx = w / 7;
        int dy = h / 7;
        int x = w * 3 / 7;
        int y = h * 3 / 7;
        for (int i = 0; i < dx * dy * 2 / 3; ++i)
        {
            ptr[rand() % dx + x + (rand() % dy + y) * w] = 1;
        }
    }

    err = game_start_new_ex(g, w, h, ptr);
    free(ptr);
    return err;
}



int game_process_move(struct game *g)
{
    int err;

    if (g->gpu.pause)
    {
        return 0;
    }
    if (g->gpu.dirty)
    {
        g->gpu.dirty = 0;
        int err = clEnqueueWriteBuffer( SL_queues[g->gpu.platform][g->gpu.device],
                              g->gpu.field[0],
                              CL_TRUE,
                              0,
                              sizeof(*g->g.field) * g->g.w * g->g.h,
                              g->g.field,
                              0, NULL, NULL );
    }

    g->g.step++;

    struct shape_t shape = {};
    shape.dim = 2;
    shape.global_size[0] = g->g.w;
    shape.global_size[1] = g->g.h;

    { // swap kernels
        cl_mem tmp = g->gpu.field[0];
        g->gpu.field[0] = g->gpu.field[1];
        g->gpu.field[1] = tmp;
    }

    clSetKernelArg(g->gpu.kernel, 0, sizeof(g->gpu.field[0]), &g->gpu.field[0]);
    clSetKernelArg(g->gpu.kernel, 1, sizeof(g->gpu.field[1]), &g->gpu.field[1]);

    err = SL_run(g->gpu.platform, g->gpu.device, g->gpu.kernel, shape);
    if (err) {SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Kernel run return error [%d].", err); return 0;}
    SL_finish_queues_on_platform(g->gpu.platform);

    return 0;
}



int game_end_game(struct game *g)
{
    clReleaseMemObject(g->gpu.field[0]);
    clReleaseMemObject(g->gpu.field[1]);
    clReleaseKernel(g->gpu.kernel);
    free(g->g.field);
    return 0;
}

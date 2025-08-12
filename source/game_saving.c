#include "CL/cl.h"
#define SDL_MAIN_HANDLED
#include "SDL2/SDL.h"
#include "SDL2/SDL_ttf.h"
#include "game_local.h"
#include "game.h"


int game_load_buffer(struct game *g, char *buf, size_t size)
{
    int w = *(int *)(buf+sizeof(int));
    int h = *(int *)(buf+sizeof(int)*2);
    g->g.step = *(int *)buf;

    game_end_game(g);
    game_start_new_ex(g, w, h, buf + sizeof(int)*3);

    return 0;
}

int game_dump_buffer(struct game *g, char **buf_ptr, size_t *size_ptr)
{
    size_t size = *size_ptr = sizeof(*g->g.field) * g->g.w * g->g.h + sizeof(int)*3;
    char *buf = *buf_ptr = malloc(size);

    *(int *)buf = g->g.step;
    *(int *)(buf+sizeof(int)) = g->g.w;
    *(int *)(buf+sizeof(int)*2) = g->g.h;
    memcpy(buf + sizeof(int)*3, g->g.field, sizeof(*g->g.field) * g->g.w * g->g.h);

    return 0;
}


int game_new_file(struct game *g)
{
    // ask for confirmation
    int res = MessageBox(NULL,
                         "You will loss all unsaved progress. Continue?",
                         "start new game",
                         MB_YESNO | MB_ICONWARNING
    );

    if (res == IDNO)
    {
        return 0; // not confirmed
    }
    // else - IDOK
    return game_start_new(g);
}

int game_open_file(struct game *g)
{
    void *buffer = NULL;
    size_t buffer_len = 0;

    // load game
    char *name = file_io_select_file("*" FILE_SUFFIX);
    if (!name || *name == 0) return 0; // refused to open

    FILE *file = fopen(name, "rb");
    if (!file) {SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error at opening file. returned NULL.");return 1;}
    Uint32 x = 0;
    fread(&x, sizeof(GAME_VERSION_MARK), 1, file);
    if (x != GAME_VERSION_MARK)
    {
        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "Game version mark is diffrent in this file. Program may crash.");
    }
    fread(&buffer_len, sizeof(buffer_len), 1, file);
    if (buffer_len > 1000000000)
    {
        fclose(file);
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Game buffer size is greater than 1GB. Change constant to increase max value [defend from broken files].");
        return 1;
    }
    buffer = malloc(buffer_len);
    size_t read = fread(buffer, 1, buffer_len, file);
    fclose(file);

    if (read != buffer_len)
    {
        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "count of bytes in file is less than size of game structure (%lld < %lld). Program may crash.", read, buffer_len);
    }

    game_load_buffer(g, buffer, buffer_len);

    free(buffer);
    free(name);
    return 0;
}

int game_save_file(struct game *g)
{
    void *buffer = NULL;
    size_t buffer_len = 0;
    game_dump_buffer(g, &buffer, &buffer_len);

    // save game
    char *name = file_io_select_name("*" FILE_SUFFIX);
    if (!name || *name == 0) return 0; // refused to save
    char *last_ = strrchr(name, '/');
    if (!last_) last_ = name;
    char *dot = strchr(last_, '.');
    if (!dot)
    {
        strcat(name, FILE_SUFFIX);
    }

    FILE *file = fopen(name, "wb");
    if (!file) {SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error at opening file. returned NULL.");return 1;}
    Uint32 x = GAME_VERSION_MARK;
    fwrite(&x, sizeof(GAME_VERSION_MARK), 1, file);
    fwrite(&buffer_len, sizeof(buffer_len), 1, file);
    fwrite(buffer, buffer_len, 1, file);
    fclose(file);

    free(buffer);
    free(name);
    return 0;
}


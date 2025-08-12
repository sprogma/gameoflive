#ifndef GAME_LOCAL_H_INCLUDED
#define GAME_LOCAL_H_INCLUDED

#include "stdlib.h"
#include "stdio.h"
#include "string.h"
#include "inttypes.h"
#include "time.h"
#include "math.h"

#include "game_content.h"
#include "gpgpu.h"

#ifdef WIN32
    #include "windows.h"
#endif // WIN32


#define RN(x) err = x; if (err){SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error: <" #x "> [file %s, function %s, line %d] returned %d : %s", __FILE__, __FUNCTION__, __LINE__, err, SDL_GetError());}


#define MARGIN_TO_DRAG 15


struct game_font;

enum
{
    TEXTURE_TOP_MENU_MAP,
    TEXTURE_LEN,
};

enum
{
    CURSOR_BASE,
    CURSOR_WAIT,
    CURSOR_RESIZE,
    CURSOR_LEN,
};

enum
{
    UI_ACTION_NONE,
    UI_ACTION_RESIZE_BAR,
};


enum
{
    UI_BUTTON_NEW_FILE,
    UI_BUTTON_OPEN_FILE,
    UI_BUTTON_SAVE_FILE,
    UI_BUTTON_FPS_LOCK,
    UI_BUTTON_DRAW_FIELD,
    UI_BUTTON_LEN,
};


struct game_gfx
{
    SDL_Texture *textures[TEXTURE_LEN];
    SDL_Cursor *cursors[CURSOR_LEN];
    struct game_font *fonts[4];
    SDL_Window *window;
    SDL_Renderer *render;
    int w, h;
};


struct game_ui_info
{
    int left_bar_size;
    SDL_FPoint cam;
    float scale;
    int steps;
    int fps_lock;
    int draw_field;
    int preferred_fps;
};


struct game_ui
{
    struct game_ui_info i;
    int action;
    // layout
    SDL_Rect buttons[UI_BUTTON_LEN];
    // time
    Uint64 prev_step;
    Uint64 prev_step_time;
};


struct game
{
    struct game_ui ui;
    struct game_gfx gfx;
    struct game_content g;
    struct game_gpu gpu;
};


// game functions
int game_draw(struct game *g);
int game_draw_connect(struct game *g);
void game_exit(struct game *g, int errorcode);
int game_events(struct game *g);
int game_custom_event(struct game *g, SDL_Event *event);
int game_draw_state(struct game *g);

// file io
char *file_io_select_file(const char *pattern);
char *file_io_select_name(const char *pattern);

// fonts
int font_init(struct game_font **lppfont, SDL_Renderer *render, char *font_file_name, int size);
int font_render_line(struct game_font *f, SDL_Renderer *render, const char *s, SDL_Rect *dest_ptr, SDL_Color c);

// start/process/end games
int game_start_new(struct game *g);
int game_start_new_ex(struct game *g, int w, int h, void *buffer);
int game_process_move(struct game *g);
int game_end_game(struct game *g);

#endif // GAME_LOCAL_H_INCLUDED

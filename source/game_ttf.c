#include "CL/cl.h"
#define SDL_MAIN_HANDLED
#include "SDL2/SDL.h"
#include "SDL2/SDL_ttf.h"
#include "game_local.h"
#include "game.h"


#define ALPHABET 128


struct game_font
{
    SDL_Rect glyphs[ALPHABET];
    SDL_Texture *texture;
    int line_skip;
};


int font_init(struct game_font **lppfont, SDL_Renderer *render, char *font_file_name, int size)
{
    struct game_font *f = *lppfont = calloc(1, sizeof(*f));
    int err;
    TTF_Font *font;

    font = TTF_OpenFont(font_file_name, size);
    if (!font)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error TTF_OpenFont return NULL when load %s: %s", font_file_name, TTF_GetError());
        return 1;
    }

    // calculate rects
    int w, h, res_w = 0, res_h = 0;

    f->line_skip = TTF_FontLineSkip(font);

    unsigned char c[2] = {};
    for (*c = 32; *c < ALPHABET; ++*c)
    {
        err = TTF_SizeText(font, c, &w, &h);
        if (err) {SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error TTF_SizeText return %d when load [%c]: %s", err, *c, TTF_GetError()); return 2;}
        f->glyphs[*c] = (SDL_Rect){res_w, 0, w, -1};
        res_w += w;
        if (h > res_h) { res_h = h; }
    }
    for (*c = 32; *c < ALPHABET; ++*c)
    {
        f->glyphs[*c].h = res_h;
    }

    // generate textures
    SDL_Surface *surface, *text;
    #if SDL_BYTEORDER == SDL_BIG_ENDIAN
        surface = SDL_CreateRGBSurface(0, res_w, res_h, 32, 0xFF000000, 0x00FF0000, 0x0000FF00, 0x000000FF);
    #else
        surface = SDL_CreateRGBSurface(0, res_w, res_h, 32, 0x000000FF, 0x0000FF00, 0x00FF0000, 0xFF000000);
    #endif
    if (!surface){SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error SDL_CreateRGBSurface return NULL: %s", SDL_GetError()); return 3;}

    for (*c = 32; *c < ALPHABET; ++*c)
    {
        text = TTF_RenderText_Blended(font, c, (SDL_Color){255, 255, 255, 255});
        if (!text){SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error TTF_RenderText_Blended return NULL at char [%c]: %s", *c, TTF_GetError()); return 4;}
        SDL_BlitSurface(text, NULL, surface, f->glyphs + *c);
        SDL_FreeSurface(text);
    }

    f->texture = SDL_CreateTextureFromSurface(render, surface);
    if (!f->texture){SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error SDL_CreateTextureFromSurface return NULL: %s", SDL_GetError()); return 5;}

    err = SDL_SetTextureBlendMode(f->texture, SDL_BLENDMODE_BLEND);
    if (err){SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error SDL_SetTextureBlendMode return %d: %s", err, SDL_GetError()); return 6;}

    // close font
    TTF_CloseFont(font);
    return 0;
}


int font_render_line(struct game_font *f, SDL_Renderer *render, const char *s, SDL_Rect *dest_ptr, SDL_Color c)
{
    int i;
    float scale;
    SDL_Rect *glyph, dest = *dest_ptr;

    SDL_SetTextureColorMod(f->texture, c.r, c.g, c.b);
    scale = (float)dest.h / (float)f->glyphs['a'].h;

    while ((i = *s++))
    {
        glyph = f->glyphs + i;
        dest.w = glyph->w * scale;
        SDL_RenderCopy(render, f->texture, glyph, &dest);
        dest.x += dest.w;
    }
    return 0;
}

/*
void Fonts_render(int font_type, const char *s, SDL_Rect dest, SDL_Color c)
{
    int i;
    SDL_Rect *glyph;

    SDL_SetTextureColorMod(open_font_textures[font_type], c.r, c.g, c.b);
    dest.h = open_glyphs_rects[font_type]['a'].h; // assume all glyph is same height

    while ((i = *s++))
    {
        glyph = open_glyphs_rects[font_type] + i;
        dest.w = glyph->w;
        SDL_RenderCopy(m_renderer, open_font_textures[font_type], glyph, &dest);
        dest.x += dest.w;
    }
}

void Fonts_render_fit(int font_type, const char *s, SDL_Rect dest, SDL_Color c)
{
    const char *ss = s;
    int i, w = 0;
    float scale_x;
    SDL_Rect *glyph;

    SDL_SetTextureColorMod(open_font_textures[font_type], c.r, c.g, c.b);
    /// ! DON'T CHANGE INPUT HEIGHT

    while ((i = *s++)) w += open_glyphs_rects[font_type][i].w;
    if (!w) return;
    s = ss;
    scale_x = (float)dest.w / (float)w;
    while ((i = *s++))
    {
        glyph = open_glyphs_rects[font_type] + i;
        dest.w = glyph->w * scale_x;
        SDL_RenderCopy(m_renderer, open_font_textures[font_type], glyph, &dest);
        dest.x += dest.w;
    }
}

void Fonts_render_center_y_fit(int font_type, const char *s, SDL_Rect dest, SDL_Color c)
{
    const char *ss = s;
    int i, w = 0;
    float scale;
    SDL_Rect *glyph;

    SDL_SetTextureColorMod(open_font_textures[font_type], c.r, c.g, c.b);
    /// ! DON'T CHANGE INPUT HEIGHT
    scale = (float)dest.h / (float)open_glyphs_rects[font_type]['a'].h;

    while ((i = *s++)) w += open_glyphs_rects[font_type][i].w;
    if (!w) return;

    dest.x = dest.x + dest.w / 2 - scale * w / 2;
    s = ss;
    while ((i = *s++))
    {
        glyph = open_glyphs_rects[font_type] + i;
        dest.w = glyph->w * scale;
        SDL_RenderCopy(m_renderer, open_font_textures[font_type], glyph, &dest);
        dest.x += dest.w;
    }
}

void Fonts_render_y_fit(int font_type, const char *s, SDL_Rect dest, SDL_Color c)
{
    int i;
    float scale;
    SDL_Rect *glyph;

    SDL_SetTextureColorMod(open_font_textures[font_type], c.r, c.g, c.b);
    /// ! DON'T CHANGE INPUT HEIGHT
    scale = (float)dest.h / (float)open_glyphs_rects[font_type]['a'].h;

    while ((i = *s++))
    {
        glyph = open_glyphs_rects[font_type] + i;
        dest.w = glyph->w * scale;
        SDL_RenderCopy(m_renderer, open_font_textures[font_type], glyph, &dest);
        dest.x += dest.w;
    }
}

void Fonts_render_y_fit_with_cursor(int font_type, const char *s, SDL_Rect dest, SDL_Color c, int cursor_position)
{
    int i;
    float scale;
    SDL_Rect *glyph;

    SDL_SetTextureColorMod(open_font_textures[font_type], c.r, c.g, c.b);
    /// ! DON'T CHANGE INPUT HEIGHT
    scale = (float)dest.h / (float)open_glyphs_rects[font_type]['a'].h;

    while ((i = *s++))
    {
        glyph = open_glyphs_rects[font_type] + i;
        dest.w = glyph->w * scale;
        SDL_RenderCopy(m_renderer, open_font_textures[font_type], glyph, &dest);
        dest.x += dest.w;
        if (!cursor_position--)
        {
            if ((open_time_ticks / CFI(window_refresh_rate)) & 1)
            {
                SDL_SetRenderDrawColor(m_renderer, c.r, c.g, c.b, c.a);
                dest.w = max(1, open_glyphs_rects[font_type]['a'].w * 0.06 * scale);
                SDL_RenderDrawRect(m_renderer, &dest);
                dest.x += dest.w;
            }
        }
    }
    if (cursor_position >= 0 && ((open_time_ticks / CFI(window_refresh_rate)) & 1))
    {
        SDL_SetRenderDrawColor(m_renderer, c.r, c.g, c.b, c.a);
        dest.w = max(1, open_glyphs_rects[font_type]['a'].w * 0.06 * scale);
        SDL_RenderDrawRect(m_renderer, &dest);
    }
}

// return remaining string
const char *Fonts_render_cut(int font_type, const char *s, SDL_Rect dest, SDL_Color c, char end_symbol)
{
    int i, w = dest.w, startx = dest.x;
    SDL_Rect *glyph;

    SDL_SetTextureColorMod(open_font_textures[font_type], c.r, c.g, c.b);
    dest.h = open_glyphs_rects[font_type]['a'].h; // assume all glyph is same height

    while ((i = *s++))
    {
        glyph = open_glyphs_rects[font_type] + i;
        dest.w = glyph->w;
        if (dest.x - startx + dest.w > w)
        {
            if (end_symbol)
            {
                glyph = open_glyphs_rects[font_type] + end_symbol;
                dest.w = glyph->w;
                SDL_RenderCopy(m_renderer, open_font_textures[font_type], glyph, &dest);
            }
            return s - 1;
        }
        SDL_RenderCopy(m_renderer, open_font_textures[font_type], glyph, &dest);
        dest.x += dest.w;
    }
    return s - 1;
}

// return remaining string
const char *Fonts_render_fitcut(int font_type, const char *s, SDL_Rect dest, SDL_Color c, char end_symbol)
{
    int i, w = dest.w, startx = dest.x;
    float scale = (float)dest.h / (float)open_glyphs_rects[font_type]['a'].h; // assume all glyph is same height
    SDL_Rect *glyph;

    SDL_SetTextureColorMod(open_font_textures[font_type], c.r, c.g, c.b);
    /// ! DON'T CHANGE INPUT HEIGHT

    while ((i = *s++))
    {
        glyph = open_glyphs_rects[font_type] + i;
        dest.w = glyph->w * scale;
        if (dest.x - startx + dest.w > w)
        {
            if (end_symbol)
            {
                glyph = open_glyphs_rects[font_type] + end_symbol;
                dest.w = glyph->w * scale;
                SDL_RenderCopy(m_renderer, open_font_textures[font_type], glyph, &dest);
            }
            return s - 1;
        }
        SDL_RenderCopy(m_renderer, open_font_textures[font_type], glyph, &dest);
        dest.x += dest.w;
    }
    return s - 1;
}

// return remaining string
const char *Fonts_render_fitcut_words(int font_type, const char *s, SDL_Rect dest, SDL_Color c, char end_symbol)
{
    int i, w, x, first_word, output_w = dest.w;
    float scale = (float)dest.h / (float)open_glyphs_rects[font_type]['a'].h; // assume all glyph is same height
    SDL_Rect *glyph;

    SDL_SetTextureColorMod(open_font_textures[font_type], c.r, c.g, c.b);
    /// ! DON'T CHANGE INPUT HEIGHT

    x = 0;
    first_word = 1;
    while (*s)
    {
        // find next word...
        i = 0;
        w = 0;
        while (s[i] && !isspace(s[i])) { w += open_glyphs_rects[font_type][(int)s[i]].w * scale; ++i; }
        // draw word
        if (x + w < output_w)
        {
            for (int z = 0; z < i; ++z)
            {
                glyph = open_glyphs_rects[font_type] + *s;
                dest.w = glyph->w * scale;
                SDL_RenderCopy(m_renderer, open_font_textures[font_type], glyph, &dest);
                dest.x += dest.w; x += dest.w;
                s++;
            }
            if (*s == '\n')
            {
                return s + 1;
            }
            else if (!*s)
            {
                return s;
            }
            else // s == ' ' (or '\t', '\r', ... but we will blit them as single space.)
            {
                dest.x += open_glyphs_rects[font_type][' '].w * scale;
                x += open_glyphs_rects[font_type][' '].w * scale;
            }
            s++; // get net letter.
        }
        else if (first_word)
        {
            return Fonts_render_fitcut(font_type, s, dest, c, end_symbol);
        }
        else
        {
            return s;
        }
        first_word = 0;
    }
    return s;
}







void Fonts_render_decimal(int font_type, int n, SDL_Rect dest, SDL_Color c)
{
    int i, t = n;
    SDL_Rect *glyph;
    SDL_SetTextureColorMod(open_font_textures[font_type], c.r, c.g, c.b);
    dest.h = open_glyphs_rects[font_type]['a'].h; // assume all glyph is same height
    if (!n)
    {
        glyph = open_glyphs_rects[font_type] + '0';
        dest.w = glyph->w;
        SDL_RenderCopy(m_renderer, open_font_textures[font_type], glyph, &dest);
        return;
    }
    while (n)
    {
        i = n % 10;
        n /= 10;
        dest.x += open_glyphs_rects[font_type]['0' | i].w;
    }
    n = t;
    while (n)
    {
        i = n % 10;
        n /= 10;
        glyph = open_glyphs_rects[font_type] + ('0' | i);
        dest.x -= (dest.w = glyph->w);
        SDL_RenderCopy(m_renderer, open_font_textures[font_type], glyph, &dest);
    }
}

void Fonts_render_decimal_left(int font_type, int n, SDL_Rect dest, SDL_Color c)
{
    int i, t = n;
    SDL_Rect *glyph;
    SDL_SetTextureColorMod(open_font_textures[font_type], c.r, c.g, c.b);
    dest.h = open_glyphs_rects[font_type]['a'].h; // assume all glyph is same height
    if (!n)
    {
        glyph = open_glyphs_rects[font_type] + '0';
        dest.w = glyph->w;
        SDL_RenderCopy(m_renderer, open_font_textures[font_type], glyph, &dest);
        return;
    }
    while (n)
    {
        i = n % 10;
        n /= 10;
    }
    n = t;
    while (n)
    {
        i = n % 10;
        n /= 10;
        glyph = open_glyphs_rects[font_type] + ('0' | i);
        dest.x -= (dest.w = glyph->w);
        SDL_RenderCopy(m_renderer, open_font_textures[font_type], glyph, &dest);
    }
}


int Fonts_render_get_width(int font_type, const char *s)
{
    int w = 0, i;
    while ((i = *s++)) w += open_glyphs_rects[font_type][i].w;
    return w;
}
int Fonts_render_scale_to_y_get_width(int font_type, const char *s, float h)
{
    int w = 0, i;
    while ((i = *s++)) w += open_glyphs_rects[font_type][i].w;
    return w * h / open_glyphs_rects[font_type]['a'].h;
}
*/

#include "CL/cl.h"
#define SDL_MAIN_HANDLED
#include "SDL2/SDL.h"
#include "SDL2/SDL_ttf.h"
#include "game_local.h"
#include "game.h"



#if WIN32
    char *file_io_select_file(const char *pattern)
    {


        const int max_file_name_size = 1024;
        char *file_name = calloc(max_file_name_size, 1);
        OPENFILENAME open_file = {};
        char filter[256];
        int n = 0, k = 0;
        memcpy(filter + n, "Live World Files\0", k += sizeof("Live World Files\0")-1); n = k;
        memcpy(filter + n, pattern, k += strlen(pattern)); n = k;
        memcpy(filter + n, "\0All\0*\0", k += sizeof("\0All\0*\0")); n = k;

        open_file.lStructSize = sizeof (open_file);
        open_file.hwndOwner = NULL;
        open_file.lpstrFile = file_name;
        open_file.nMaxFile = max_file_name_size;
        open_file.lpstrFilter = filter;
        open_file.nFilterIndex = 1;
        open_file.Flags = OFN_EXPLORER | OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;
        if (!SUCCEEDED(GetOpenFileName(&open_file)))
        {
            SDL_LogCritical(SDL_LOG_CATEGORY_APPLICATION, "Error in GetOpenFileName api call.\n");
            return NULL;
        }
        return open_file.lpstrFile;
    }
    char *file_io_select_name(const char *pattern)
    {


        const int max_file_name_size = 1024;
        char *file_name = calloc(max_file_name_size, 1);
        OPENFILENAME open_file = {};
        char szFile[100];
        char filter[256];
        int n = 0, k = 0;
        memcpy(filter + n, "Live World Files\0", k += sizeof("Live World Files\0")-1); n = k;
        memcpy(filter + n, pattern, k += strlen(pattern)); n = k;
        memcpy(filter + n, "\0All\0*\0", k += sizeof("\0All\0*\0")); n = k;

        open_file.lStructSize = sizeof (open_file);
        open_file.hwndOwner = NULL;
        open_file.lpstrFile = file_name;
        open_file.nMaxFile = max_file_name_size;
        open_file.lpstrFilter = filter;
        open_file.nFilterIndex = 1;
        open_file.Flags = OFN_EXPLORER | OFN_PATHMUSTEXIST;
        if (!SUCCEEDED(GetSaveFileName(&open_file)))
        {
            SDL_LogCritical(SDL_LOG_CATEGORY_APPLICATION, "Error in GetSaveFileName api call.\n");
            return NULL;
        }
        return open_file.lpstrFile;
    }
#endif // 0

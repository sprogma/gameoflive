#ifndef GAME_CONTENT_H_INCLUDED
#define GAME_CONTENT_H_INCLUDED


#define GAME_VERSION_MARK ((Uint32)0x00000001)
#define FILE_SUFFIX ".lw"


struct game_content
{
    char *field;
    Uint64 step;
    int w;
    int h;
};


struct game_gpu
{
    int platform;
    int device;
    cl_mem field[2]; // two buffers
    cl_kernel kernel;
    int dirty; // need to upload to gpu before calculations
    int pause;
};


#endif // GAME_CONTENT_H_INCLUDED

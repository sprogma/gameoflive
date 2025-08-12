

kernel void live_kernel( __global char *dest,
                         __global char *src,
                                    int w,
                                    int h
)
{
    int x = get_global_id(0), y = get_global_id(1);
    int pos = y * w + x;

    int sum = 0;
    for (int dx = -1; dx <= 1; ++dx)
    {
        for (int dy = -1; dy <= 1; ++dy)
        {
            if (dx | dy)
            {
                int rx = (x + dx + w) % w;
                int ry = (y + dy + h) % h;
                sum += src[ry * w + rx];
            }
        }
    }

    if (sum == 3)
    {
        dest[pos] = 1;
    }
    else if (sum == 2)
    {
        dest[pos] = src[pos];
    }
    else
    {
        dest[pos] = 0;
    }
    return;
}

#include "anl_string.h"

void *memcpy(void *dest, const void *src, int n)
{
    for (int i = 0; i < n; i++)
    {
        ((char*)dest)[i] = ((char*)src)[i];
    }
    return dest;
}

typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
#include <math.h>
typedef struct { float x, y, z; } V;
float sub_140834d20(V *a, V *b)
{
    float x = b->x - a->x, y = b->y - a->y, z = b->z - a->z;
    return sqrtf(y*y + x*x + z*z);
}

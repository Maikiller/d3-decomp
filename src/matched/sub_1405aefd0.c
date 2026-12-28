#include <math.h>
#pragma intrinsic(sqrtf)
typedef struct { float x, y, z, w; } Q;
void sub_1405aefd0(Q *q)
{
    float x = q->x, y = q->y, z = q->z, w = q->w;
    float s = 1.0f / sqrtf(w * w + z * z + (x * x + y * y));
    q->z = z * s;
    q->w = w * s;
    q->x = x * s;
    q->y = y * s;
}

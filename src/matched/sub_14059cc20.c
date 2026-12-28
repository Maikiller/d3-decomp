#include <math.h>
extern float f_140fce4fc;
void sub_14059cc20(float *best, float *a, float r, float s, float *b)
{
    float dx, dy, dz, d;
    float t = r;
    if (s > f_140fce4fc)
        t = r * s;
    dx = a[0] - b[0];
    dy = a[1] - b[1];
    dz = a[2] - b[2];
    d = sqrtf(dx * dx + dy * dy + dz * dz) + t;
    if (d > *best)
        *best = d;
}

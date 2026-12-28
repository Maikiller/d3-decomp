#include <math.h>
#pragma intrinsic(sqrtf)
typedef struct { float ox, oy, dx, dy; } R;
typedef struct { float x, y, r; } C;
int sub_140eaee20(const R *ray, const C *c, float *out)
{
    float lx = c->x - ray->ox, ly = c->y - ray->oy;
    float r2 = c->r * c->r;
    float b = lx * ray->dx + ly * ray->dy;
    float l2 = lx * lx + ly * ly;
    float d, q, t;
    if (b < 0 && l2 > r2) return 0;
    d = l2 - b * b;
    if (d > r2) return 0;
    q = sqrtf(r2 - d);
    if (l2 > r2) t = b - q; else t = b + q;
    *out = t > 0 ? t : 0;
    return 1;
}

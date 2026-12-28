#include <math.h>
#pragma intrinsic(sqrtf)
typedef struct { float ox, oy, oz, dx, dy, dz; } R;
typedef struct { float x, y, z, r; } C;
int sub_140eaf3a0(const R *ray, const C *c, float *out)
{
    float ly = c->y - ray->oy, lz = c->z - ray->oz, lx = c->x - ray->ox;
    float b = ly * ray->dy; b += lx * ray->dx; b += lz * ray->dz;
    float l2 = lx * lx + ly * ly + lz * lz;
    float r2 = c->r * c->r;
    float d, q, t;
    if (b < 0 && l2 > r2) return 0;
    d = l2 - b * b;
    if (d > r2) return 0;
    q = sqrtf(r2 - d);
    if (l2 > r2) t = b - q; else t = b + q;
    *out = t > 0 ? t : 0;
    return 1;
}

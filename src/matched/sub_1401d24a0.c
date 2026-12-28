#include <math.h>
typedef struct { float x, y, z; } V;
float sub_1401d24a0(V *b, V *a, V *p, V *o, V *n)
{
    float dz = b->z - a->z;
    float t = 0.0f;
    float cx, cy, cz, k;
    if (fabsf(dz) > 1e-06f) t = (p->z - a->z) / dz;
    cz = dz * t + a->z;
    cy = (b->y - a->y) * t + a->y;
    cx = (b->x - a->x) * t + a->x;
    k = (cy - o->y) * n->y + (cx - o->x) * n->x + (cz - o->z) * n->z;
    {
        float ex = cx - (n->x * k + o->x);
        float ey = cy - (n->y * k + o->y);
        float ez = cz - (n->z * k + o->z);
        return ey * ey + ex * ex + ez * ez;
    }
}

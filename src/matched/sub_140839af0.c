#include <math.h>
typedef struct { float x, y, z; } V;
typedef struct { char p[0x5c]; float r; char q[0x20]; float t; } S;
typedef struct { void *a; } H;
int sub_140839af0(S *s, H *h, V *o, H *out, V *p)
{
    float r = s->r;
    if (r >= 1e-06f) {
        float dx = p->x - o->x;
        float dy = p->y - o->y;
        float d = sqrtf(dy * dy + dx * dx);
        if (d > 1e-06f) {
            float prev = s->t;
            if (d > r - prev) {
                float k = (r - prev) / d;
                float nz = (p->z - o->z) * k + o->z;
                float nx = k * dx + o->x;
                float ny = k * dy + o->y;
                p->z = nz;
                p->x = nx;
                p->y = ny;
                p->z = o->z;
                out->a = h->a;
                s->t = s->r;
                return 0;
            }
            s->t = prev + d;
        }
    }
    return 1;
}

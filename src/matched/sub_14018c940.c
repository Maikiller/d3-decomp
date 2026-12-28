#include <math.h>
typedef struct { float x, y, z; } V3;
typedef struct { int a, b, c; } I3;
typedef struct { float x, y, z, w; } Q;
extern I3 *sub_14018c7b0(Q *q, void *tmp, I3 *v);

void sub_14018c940(V3 *axis, float angle, I3 *v)
{
    Q q;
    I3 tmp;
    float h = angle * 0.5f;
    float s = sinf(h);
    float c = cosf(h);
    q.x = s * axis->x;
    q.y = s * axis->y;
    q.z = s * axis->z;
    q.w = c;
    {
        I3 *r = sub_14018c7b0(&q, &tmp, v);
        v->a = r->a;
        v->b = r->b;
        v->c = r->c;
    }
}

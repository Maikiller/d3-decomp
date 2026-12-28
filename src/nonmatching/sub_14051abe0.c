#include <math.h>
#include <xmmintrin.h>
typedef struct C { char p0[0xa60]; int mode; char p1[0xc]; float x; float y; char p2[8]; float v; } C;
typedef struct S { char p[0x4fc]; float a, b, c, d; } S;
extern float __real_thresh;
void sub_14051abe0(C *o, S *s)
{
    struct Q { float a, b, c, d; } q = *(struct Q*)&s->a;
    float v = o->v;
    if (o->mode) {
        o->v = q.c > v ? q.c : v;
        if (fabsf(q.b - o->y) >= 0.1f) return;
        o->v = q.c;
    } else {
        o->v = q.d > v ? q.d : v;
        if (fabsf(q.a - o->x) >= 0.1f) return;
        o->v = q.d;
    }
}

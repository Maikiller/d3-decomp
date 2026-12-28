#include <xmmintrin.h>
typedef struct { float x, y; } V2;
typedef union { __m128 m; float f[4]; } V4;
void F(V4 *p, float z);
void G(char *o, V2 *v);
void sub_1401ec980(char *o)
{
    V4 t;
    V2 r;
    t.m = _mm_loadu_ps((float *)(o + 0x498));
    F(&t, 0.0f);
    r.x = t.f[0];
    r.y = t.f[1];
    if (r.x != *(float *)(o + 0x4fc) || r.y != *(float *)(o + 0x500)) G(o, &r);
}

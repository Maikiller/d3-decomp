#include <string.h>
#include <xmmintrin.h>
typedef struct { float x, y, z, w, h, k; } In;
typedef struct { int v[6]; } B6;
typedef struct { int a, b; float c, d; int pad[2]; B6 e; } Out;
static __forceinline int cvt(float x)
{
    union { float f[4]; } u;
    memset(&u.f[1], 0, 12);
    u.f[0] = x;
    return _mm_cvttss_si32(_mm_load_ss(&u.f[0]));
}
void sub_1404c1f70(Out *o, In *in)
{
    float x, y;
    o->a = cvt(in->w * 0.4f);
    o->b = cvt(in->h * 0.4f);
    y = in->y - in->h;
    x = in->x - in->w;
    o->d = y;
    o->c = x;
    o->e.v[0] = ((int *)in)[0];
    o->e.v[1] = ((int *)in)[1];
    o->e.v[2] = ((int *)in)[2];
    o->e.v[3] = ((int *)in)[3];
    o->e.v[4] = ((int *)in)[4];
    o->e.v[5] = ((int *)in)[5];
}

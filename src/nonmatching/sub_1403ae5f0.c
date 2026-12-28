#include <xmmintrin.h>
typedef struct { char p[0xa0]; float q[4]; char p2[0x1d8 - 0xb0]; float ang; } S;
__m128 __vectorcall sub_140c71c40(__m128);
extern float g_1413e0c60[3];
void sub_1403ae5f0(S *s, float a)
{
    __m128 r;
    s->ang = a;
    r = sub_140c71c40(_mm_set_ss(a * 0.5f));
    s->q[0] = r.m128_f32[0] * g_1413e0c60[0];
    s->q[1] = r.m128_f32[0] * g_1413e0c60[1];
    s->q[2] = r.m128_f32[0] * g_1413e0c60[2];
    s->q[3] = r.m128_f32[1];
}

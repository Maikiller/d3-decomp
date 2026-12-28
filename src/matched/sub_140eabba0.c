/* 0x140eabba0 */
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
typedef unsigned long long u64;
typedef unsigned char u8;
#define SH(v,i) _mm_shuffle_ps(v,v,i)
void sub_140eabba0(float *b, const float *l, float m)
{
    float d;
    d = b[0] - l[0] - m;
    if (d < 0.0f) { b[0] -= d; b[2] -= d; }
    d = b[2] - l[2] + m;
    if (d > 0.0f) { b[0] -= d; b[2] -= d; }
    d = b[1] - l[1] - m;
    if (d < 0.0f) { b[1] -= d; b[3] -= d; }
    d = b[3] - l[3] + m;
    if (d > 0.0f) { b[1] -= d; b[3] -= d; }
}

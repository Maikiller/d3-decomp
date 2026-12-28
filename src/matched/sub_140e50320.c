/* 0x140e50320 */
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
typedef unsigned long long u64;
typedef unsigned char u8;
#define SH(v,i) _mm_shuffle_ps(v,v,i)
#define V(p,o) (*(__m128*)((char*)(p)+(o)))
#define I(p,o) (*(int*)((char*)(p)+(o)))
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define B(p,o) (*(char*)((char*)(p)+(o)))
#define FL(p,o) (*(float*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
#define LD(p,o) _mm_loadu_ps((float*)((char*)(p)+(o)))
#define ST(p,o,v) _mm_storeu_ps((float*)((char*)(p)+(o)),v)
__m128 *sub_140e50320(void *self, __m128 *out, char *p)
{
    char *q = P(P(p,0x20),8);
    char *r = P(p,8);
    __m128 m = _mm_mul_ps(LD(q,0x30), V(r,0x20));
    *out = _mm_sub_ps(_mm_add_ps(_mm_add_ps(SH(m,0x55), SH(m,0)), SH(m,0xaa)), V(r,0x50));
    return out;
}

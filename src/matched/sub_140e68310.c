/* 0x140e68310 */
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
void sub_140e68310(char *d, const __m128 *s)
{
    __m128 r;
    V(d,0x50) = _mm_mul_ps(*s, V(d,0x50));
    r = _mm_rcp_ps(*s);
    r = _mm_sub_ps(_mm_add_ps(r, r), _mm_mul_ps(_mm_mul_ps(r, r), *s));
    V(d,0x60) = _mm_mul_ps(r, V(d,0x60));
}

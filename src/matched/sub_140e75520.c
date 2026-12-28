/* 0x140e75520 */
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
void sub_140e75520(char *d, char *s)
{
    __m128 z;
    ST(d,0x10,LD(s,0x30)); ST(d,0x20,LD(s,0x40)); ST(d,0x30,LD(s,0x50)); ST(d,0x40,LD(s,0x60));
    z = _mm_setzero_ps();
    ST(d,0xb0,z); ST(d,0x100,z);
    I(d,0x1d0) = I(s,0x70);
    I(d,0x1d4) = I(s,0x78);
    I(d,0x1d8) = I(s,0x74);
    I(d,0x1dc) = I(s,0x7c);
}

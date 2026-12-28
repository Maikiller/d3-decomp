/* 0x140e4e990 */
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
void *sub_140e4e990(char *p)
{
    Q(p,0) = 0; I(p,8) = 0; Q(p,0x10) = 0; I(p,0x18) = 0; I(p,0x420) = 0; I(p,0xc28) = 0;
    Q(p,0xc30) = 0; Q(p,0xc38) = 0; Q(p,0xc40) = 0;
    ST(p,0xc50,_mm_setzero_ps());
    return p;
}

/* 0x140e66300 */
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
void sub_140e66300(char *d, char *s)
{
    I(d,0x20) = I(s,8);
    I(d,0x18) = I(s,0);
    I(d,0x1c) = I(s,4);
    Q(d,0x30) = Q(s,0x10);
    I(d,0x28) = I(s,0x1c);
    I(d,0x24) = I(s,0x18);
    I(d,0x14) = (I(d,0x18) * 2 - 2) * (I(d,0x1c) - 1);
}

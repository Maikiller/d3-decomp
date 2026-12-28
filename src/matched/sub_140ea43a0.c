/* 0x140ea43a0 */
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
void sub_140ea43a0(char *p)
{
    int n = I(p,0x2508);
    int *out = *(int **)(p + 0x3570);
    int *in = (int *)(*(char **)(p + 0x2568) + (I(p,0x278) - I(p,0x2b8)) * 8);
    for (; n > 0; n--) {
        out[0] = in[0];
        out[1] = in[1];
        out += 2;
        in += 16;
    }
}

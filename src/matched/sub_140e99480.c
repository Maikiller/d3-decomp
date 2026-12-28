/* 0x140e99480 */
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
typedef unsigned long long u64;
typedef unsigned char u8;
#define SH(v,i) _mm_shuffle_ps(v,v,i)
void sub_140e99480(u8 *out, const u8 *in, int n)
{
    for (; n; n--) {
        unsigned r = in[0], g = in[1], b = in[2];
        *out++ = (u8)((r * 0x4c8b + g * 0x9646 + b * 0x1d2f + 0x8000) >> 16);
        in += 4;
    }
}

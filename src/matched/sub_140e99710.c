/* 0x140e99710 */
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
typedef unsigned long long u64;
typedef unsigned char u8;
#define SH(v,i) _mm_shuffle_ps(v,v,i)
void sub_140e99710(u8 *out, const u8 *in, int n)
{
    for (; n; n--) {
        out[0] = *in++;
        out[1] = 0x80;
        out[2] = 0x80;
        out += 3;
    }
}

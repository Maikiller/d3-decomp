/* 0x140e8cfe0 */
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
typedef unsigned long long u64;
typedef unsigned char u8;
#define SH(v,i) _mm_shuffle_ps(v,v,i)
void sub_140e8cfe0(const void *enc, const char **fromP, const char *fromLim, unsigned short **toP, const unsigned short *toLim)
{
    if (fromLim - *fromP > ((toLim - *toP) << 1) && (fromLim[-2] & 0xf8) == 0xd8)
        fromLim -= 2;
    for (; *fromP != fromLim && *toP != toLim; *fromP += 2)
        *(*toP)++ = (unsigned short)(((unsigned char)(*fromP)[0] << 8) | (unsigned char)(*fromP)[1]);
}

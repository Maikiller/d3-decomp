/* 0x140ea2c60 */
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
typedef unsigned long long u64;
typedef unsigned char u8;
#define SH(v,i) _mm_shuffle_ps(v,v,i)
typedef struct { char pad[0x2570]; int rr[256], bb[256], rg[256], bg[256]; } S;
void sub_140ea2c60(S *s)
{
    int i, x;
    for (i = 0; i <= 255; i++) {
        x = i - 128;
        s->rr[i] = (91881 * x + 32768) >> 16;
        s->bb[i] = (116130 * x + 32768) >> 16;
        s->rg[i] = -46802 * x;
        s->bg[i] = -22554 * x + 32768;
    }
}

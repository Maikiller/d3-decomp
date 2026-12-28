/* 0x140e9b590 */
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
typedef unsigned long long u64;
typedef unsigned char u8;
#define SH(v,i) _mm_shuffle_ps(v,v,i)
typedef struct { char pad[0x48]; u8 *rows[8]; char pad2[0xcc - 0x88]; int ws[64]; } S;
void sub_140e9b590(S *s, int col)
{
    int *w = s->ws;
    int r;
    col *= 8;
    r = 0;
    do {
        u8 *e = s->rows[r] + col;
        int i;
        for (i = 0; i < 8; i++) *w++ = *e++ - 128;
    } while (++r < 8);
}

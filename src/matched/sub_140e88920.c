/* 0x140e88920 */
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
typedef unsigned long long u64;
typedef unsigned char u8;
#define SH(v,i) _mm_shuffle_ps(v,v,i)
typedef struct N { u64 pad; struct N *next; } N;
void sub_140e88920(char *pool, N *p)
{
    while (p) {
        N **link = &p->next;
        N *cur = p;
        p = *link;
        *link = *(N **)(pool + 0x2d0);
        *(N **)(pool + 0x2d0) = cur;
    }
}

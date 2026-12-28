#include <xmmintrin.h>
typedef struct V V; typedef struct { V *vt; } O;
typedef struct { __m128 v; } Q;
struct V { void *f[28]; void (*m)(O *, Q *); };
int sub_14019cd20(void *); O *sub_140198170(void *);
void sub_14051aab0(char *a)
{
    if (sub_14019cd20(a + 0xf58)) {
        O *o = sub_140198170(a + 0xf58);
        Q q;
        q.v = _mm_loadu_ps((float *)(a + 0x498));
        o->vt->m(o, &q);
    }
}

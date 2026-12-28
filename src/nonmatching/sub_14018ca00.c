#include <xmmintrin.h>
struct S { int a; float m[12]; float x, y, z; };
S *sub_14018ca00(S *d, const S *s)
{
    int a = s->a;
    __m128 r0 = _mm_loadu_ps(s->m), r1 = _mm_loadu_ps(s->m + 4), r2 = _mm_loadu_ps(s->m + 8);
    float x = s->x, y = s->y, z = s->z;
    d->z = z; d->x = x; d->y = y; d->a = a;
    _mm_storeu_ps(d->m + 8, r2);
    _mm_storeu_ps(d->m, r0);
    _mm_storeu_ps(d->m + 4, r1);
    return d;
}

#include <emmintrin.h>
typedef struct S { int g[4]; int e; int f; } S;
extern void sub_14065e290(void *p, S *s);

void sub_14065e250(void *p)
{
    S s;
    _mm_storeu_si128((__m128i *)s.g, _mm_set_epi32(-1, -1, 0, 0));
    s.e = 1;
    s.f = -1;
    sub_14065e290(p, &s);
}

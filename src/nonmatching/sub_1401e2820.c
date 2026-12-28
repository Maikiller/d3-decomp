#include <xmmintrin.h>
extern __m128 g_140fe8970;
extern void sub_1401e39a0(float *);
extern void sub_140eabce0(float *, float *, void *);

void sub_1401e2820(float *p, void *q)
{
    float tmp[4], scaled[4];
    sub_1401e39a0(tmp);
    _mm_storeu_ps(scaled, _mm_mul_ps(_mm_loadu_ps(p), g_140fe8970));
    sub_140eabce0(scaled, tmp, q);
}

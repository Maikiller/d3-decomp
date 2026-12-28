#include <xmmintrin.h>
extern const __m128 g_max;
void *sub_140e62bf0(char *s, __m128 *out, const __m128 *m)
{
    int n = *(int *)(s + 0x40);
    const __m128 *p = *(const __m128 **)(s + 0x20);
    __m128 mn = g_max, mx = _mm_sub_ps(_mm_setzero_ps(), g_max), k;
    if (n > 0) {
        __m128 r0 = m[0], r1 = m[1], r3 = m[3], r2 = m[2];
        unsigned __int64 c = (unsigned)n;
        do {
        __m128 v = *p++;
        __m128 t = _mm_add_ps(_mm_add_ps(_mm_add_ps(
            _mm_mul_ps(_mm_shuffle_ps(v, v, 0), r0),
            _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), r1)),
            _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), r2)), r3);
        mn = _mm_min_ps(mn, t);
        mx = _mm_max_ps(mx, t);
        } while (--c);
    }
    k = _mm_set1_ps(*(float *)(s + 0xc));
    out[0] = _mm_sub_ps(mn, k);
    out[1] = _mm_add_ps(k, mx);
    return out;
}

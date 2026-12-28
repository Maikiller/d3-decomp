#include <xmmintrin.h>
extern const __m128 g_k, g_m;
__m128 sub_140e63930(__m128 *acc, const __m128 *pd, const __m128 *pa, const __m128 *pc, const __m128 *pe)
{
    __m128 a = *pa, c = *pc;
    __m128 ca = _mm_sub_ps(c, a), ea = _mm_sub_ps(*pe, a);
    __m128 sum = _mm_add_ps(_mm_add_ps(_mm_add_ps(c, a), *pe), *pd);
    __m128 cr = _mm_sub_ps(
        _mm_mul_ps(_mm_shuffle_ps(ea, ea, 0xc9), _mm_shuffle_ps(ca, ca, 0xd2)),
        _mm_mul_ps(_mm_shuffle_ps(ea, ea, 0xd2), _mm_shuffle_ps(ca, ca, 0xc9)));
    __m128 d = _mm_mul_ps(cr, _mm_sub_ps(*pd, a));
    __m128 vol = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(d, d, 0x55), _mm_shuffle_ps(d, d, 0)), _mm_shuffle_ps(d, d, 0xaa));
    __m128 k = g_k;
    vol = _mm_mul_ps(vol, _mm_mul_ps(k, g_m));
    *acc = _mm_add_ps(_mm_mul_ps(sum, _mm_mul_ps(_mm_mul_ps(k, k), vol)), *acc);
    return vol;
}

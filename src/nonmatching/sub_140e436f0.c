#include <xmmintrin.h>
extern const __m128 g_two, g_eps;
__m128 sub_140e436f0(const __m128 *m, const __m128 *pv)
{
    __m128 v = *pv, m0 = m[0], m1 = m[1];
    __m128 vx = _mm_shuffle_ps(v, v, 0), vy = _mm_shuffle_ps(v, v, 0x55);
    __m128 x = _mm_shuffle_ps(m0, m0, 0), y = _mm_shuffle_ps(m0, m0, 0x55), w = _mm_shuffle_ps(m1, m1, 0x55);
    __m128 det = _mm_sub_ps(_mm_mul_ps(w, x), _mm_mul_ps(y, y));
    __m128 a = _mm_sub_ps(_mm_mul_ps(vx, w), _mm_mul_ps(vy, y));
    __m128 b = _mm_sub_ps(_mm_mul_ps(vy, x), _mm_mul_ps(vx, y));
    __m128 r = _mm_rcp_ps(det), inv;
    __m128 s = _mm_movelh_ps(_mm_unpacklo_ps(a, b), _mm_setzero_ps());
    inv = _mm_mul_ps(_mm_sub_ps(g_two, _mm_mul_ps(det, r)), r);
    inv = _mm_and_ps(_mm_cmplt_ps(g_eps, _mm_max_ps(_mm_sub_ps(_mm_setzero_ps(), det), det)), inv);
    return _mm_mul_ps(inv, s);
}

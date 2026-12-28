#include <xmmintrin.h>
extern const __m128 g_two, g_eps;
void *sub_140e433c0(__m128 *out, const __m128 *in)
{
    __m128 v0 = in[0], v1 = in[1];
    __m128 x = _mm_shuffle_ps(v0, v0, 0), y = _mm_shuffle_ps(v0, v0, 0x55), w = _mm_shuffle_ps(v1, v1, 0x55);
    __m128 det = _mm_sub_ps(_mm_mul_ps(w, x), _mm_mul_ps(y, y));
    __m128 r = _mm_rcp_ps(det), inv, z = _mm_setzero_ps(), a, b, c;
    out[2] = z;
    inv = _mm_mul_ps(_mm_sub_ps(g_two, _mm_mul_ps(det, r)), r);
    inv = _mm_and_ps(inv, _mm_cmplt_ps(g_eps, _mm_max_ps(_mm_sub_ps(_mm_setzero_ps(), det), det)));
    b = _mm_mul_ps(_mm_sub_ps(_mm_setzero_ps(), inv), y);
    a = _mm_mul_ps(inv, w);
    c = _mm_mul_ps(inv, x);
    out[1] = _mm_movelh_ps(_mm_unpacklo_ps(b, c), z);
    out[0] = _mm_movelh_ps(_mm_unpacklo_ps(a, b), z);
    return out;
}

#include <xmmintrin.h>
extern const __m128 g_half;
void sub_140e40e40(char *o, const __m128 *in)
{
    __m128 q = in[0], h = g_half, sq = _mm_mul_ps(q, q), s, r, p, v, ql, qr, t, u;
    s = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_shuffle_ps(sq, sq, 0x55), _mm_shuffle_ps(sq, sq, 0)),
        _mm_shuffle_ps(sq, sq, 0xaa)), _mm_shuffle_ps(sq, sq, 0xff));
    t = _mm_mul_ps(h, s);
    r = _mm_rsqrt_ps(s);
    r = _mm_add_ps(_mm_mul_ps(_mm_sub_ps(h, _mm_mul_ps(_mm_mul_ps(r, r), t)), r), r);
    q = _mm_mul_ps(r, q);
    _mm_storeu_ps((float *)(o + 0x10), q);
    p = in[1];
    ql = _mm_shuffle_ps(q, q, 0xd2);
    qr = _mm_shuffle_ps(q, q, 0xc9);
    _mm_storeu_ps((float *)(o + 0x60), q);
    _mm_storeu_ps((float *)(o + 0x90), q);
    _mm_storeu_ps((float *)(o + 0x20), p);
    v = _mm_loadu_ps((float *)(o + 0x70));
    t = _mm_add_ps(_mm_sub_ps(_mm_mul_ps(_mm_shuffle_ps(v, v, 0xd2), qr), _mm_mul_ps(_mm_shuffle_ps(v, v, 0xc9), ql)),
        _mm_mul_ps(_mm_shuffle_ps(q, q, 0xff), v));
    u = _mm_sub_ps(_mm_mul_ps(_mm_shuffle_ps(t, t, 0xd2), qr), _mm_mul_ps(_mm_shuffle_ps(t, t, 0xc9), ql));
    u = _mm_add_ps(_mm_add_ps(_mm_add_ps(u, u), v), p);
    _mm_storeu_ps((float *)(o + 0x50), u);
    _mm_storeu_ps((float *)(o + 0x80), u);
}

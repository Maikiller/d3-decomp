#include <xmmintrin.h>
struct M { __m128 r[4]; };
M f(const M& s) {
    M o;
    __m128 a = s.r[0], b = s.r[1], c = s.r[2];
    M t;
    t.r[0] = _mm_shuffle_ps(_mm_shuffle_ps(a, b, 0x00), c, 0xc8);
    t.r[1] = _mm_shuffle_ps(_mm_shuffle_ps(a, b, 0x55), c, 0xd8);
    t.r[2] = _mm_shuffle_ps(_mm_shuffle_ps(a, b, 0xaa), c, 0xe8);
    o = t;
    __m128 p = s.r[3];
    o.r[3] = _mm_sub_ps(_mm_setzero_ps(),
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(p, p, 0x55), o.r[1]),
                              _mm_mul_ps(_mm_shuffle_ps(p, p, 0x00), o.r[0])),
                   _mm_mul_ps(_mm_shuffle_ps(p, p, 0xaa), o.r[2])));
    return o;
}

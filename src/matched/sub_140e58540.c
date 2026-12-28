#include <xmmintrin.h>
struct M { __m128 r[4]; };
struct Box { __m128 lo, hi; };
__forceinline __m128 xf(__m128 v, const M& m) {
    return _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(v, v, 0x00), m.r[0]),
                                            _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), m.r[1])),
                                 _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), m.r[2])), m.r[3]);
}
__forceinline __m128 splat(float f) { __m128 t = _mm_load_ss(&f); return _mm_shuffle_ps(t, t, 0); }
struct S { float pad[3]; float r; __m128 a; Box f(const M& m, const M& n) const; };
Box S::f(const M& m, const M& n) const {
    __m128 rr = _mm_shuffle_ps(_mm_load_ss(&r), _mm_load_ss(&r), 0);
    __m128 p = xf(a, m), q = xf(a, n);
    __m128 lo = _mm_min_ps(p, q), hi = _mm_max_ps(p, q);
    Box o; o.lo = _mm_sub_ps(lo, rr); o.hi = _mm_add_ps(hi, rr); return o;
}

#include <xmmintrin.h>
typedef struct { __m128 *v[1]; } X;
typedef struct { char pad[0x28]; __m128 *scale; char pad2[8]; signed char *idx; } M;
typedef struct { M *m; char pad[0x18]; __m128 lo, hi; } B;
unsigned char sub_140e81560(const B *b, int t)
{
    const signed char *i = (const signed char *)(b->m->idx + (long long)t * 4);
    __m128 d = _mm_sub_ps(b->hi, b->lo);
    __m128 p = _mm_mul_ps(d, b->m->scale[(unsigned char)i[2] ]);
    __m128 q = _mm_mul_ps(d, b->m->scale[(unsigned char)i[(long long)i[0] * 4 + 2]]);
    __m128 a = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(q, q, 0x55), _mm_shuffle_ps(q, q, 0)), _mm_shuffle_ps(q, q, 0xaa));
    __m128 c = _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(p, p, 0x55), _mm_shuffle_ps(p, p, 0)), _mm_shuffle_ps(p, p, 0xaa));
    return _mm_movemask_ps(_mm_cmple_ps(_mm_setzero_ps(), _mm_mul_ps(a, c))) != 0xf;
}

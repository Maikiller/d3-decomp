#include <xmmintrin.h>
struct Src { char p[0x4c]; float f; char q[0x10]; };
struct Dst { float f; char p[0x2c]; };
struct Out { char p[0x14]; Dst d[1]; };
struct It { char p0[0xd0]; __m128 m0; __m128 m1; char p1[0xa0]; __m128 v; __m128 w; char p2[0x20]; char *out; char p3[0x10]; int base; int n; };
struct T { char p0[0x10]; It *it; char p1[8]; Src *src; char p2[8]; int count; };
void sub_140e7fe20(T *t)
{
    for (int i = 0; i < t->count; i++) {
        It *it = &t->it[i];
        char *o = it->out;
        for (int j = 0; j < it->n; j++)
            *(float*)(o + 0x14 + j * 0x30) = t->src[it->base + j].f;
        __m128 v = it->v;
        *(__m128*)(o + 0xd0) = _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), it->m1),
                                          _mm_mul_ps(_mm_shuffle_ps(v, v, 0), it->m0));
        *(float*)(o + 0xf0) = ((float*)&it->v)[3];
        *(__m128*)(o + 0xe0) = it->w;
    }
}

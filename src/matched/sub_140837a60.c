#include <xmmintrin.h>
typedef struct { int w, h; } G;
static __forceinline int ftoi(float f);
int sub_140837a60(const G *g, const float *p)
{
    if (p[0] >= 0.0f && p[1] >= 0.0f) {
        int x = ftoi(p[0] * 0.03f);
        int y = ftoi(p[1] * 0.03f);
        if (x < g->w && y < g->h) return g->w * y + x;
    }
    return -1;
}
static __forceinline int ftoi(float f)
{
    union { float f[4]; __m128 m; } u = { f };
    return _mm_cvtt_ss2si(u.m);
}

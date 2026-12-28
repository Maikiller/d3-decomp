#include <xmmintrin.h>
typedef struct { int dx, dy, mx, my, ox, oy; } G;
static __forceinline int ffloor(float f);
void sub_1408cd940(const G *g, const float *p, int *ox, int *oy)
{
    int x = ffloor(p[0] * 0.03f);
    int y = ffloor(p[1] * 0.03f);
    if (x >= 0) {
        *ox = x / g->dx - g->ox;
        if (*ox > g->mx) *ox = g->mx;
    } else *ox = -1;
    if (y >= 0) {
        *oy = y / g->dy - g->oy;
        if (*oy > g->my) *oy = g->my;
    } else *oy = -1;
}
static __forceinline int ffloor(float f)
{
    union { float f[4]; __m128 m; } u = { f };
    int i;
    i = _mm_cvtt_ss2si(u.m);
    if (!(f >= 0.0f)) --i;
    return i;
}

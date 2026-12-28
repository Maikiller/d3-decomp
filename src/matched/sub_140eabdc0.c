typedef struct { int l, t, r, b; } R;
#include <xmmintrin.h>
#pragma code_seg(".x")
static __forceinline int toi(float f) { float q[4] = { f }; return _mm_cvtt_ss2si(_mm_loadu_ps(q)); }
#pragma code_seg()
void sub_140eabdc0(const float *f, const R *r, R *o)
{
    float w = (float)(unsigned)(r->r - r->l);
    float h = (float)(unsigned)(r->b - r->t);
    o->r = toi(w * f[2]) + r->l;
    o->b = toi(h * f[3]) + r->t;
    o->l = toi(w * f[0]) + r->l;
    o->t = toi(h * f[1]) + r->t;
}

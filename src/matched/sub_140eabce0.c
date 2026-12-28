extern float sub_140eac2e0(const float *);
extern float sub_140eabfa0(const float *);
#include <xmmintrin.h>
#define CV(dst, v) { float t[4] = { 0 }; t[0] = (v); dst = _mm_cvtt_ss2si(_mm_load_ss(t)); }
void sub_140eabce0(const float *r, const float *c, int *out)
{
    float a = sub_140eac2e0(c);
    float b = sub_140eabfa0(c);
    CV(out[2], a * r[2] + c[0])
    CV(out[3], b * r[3] + c[1])
    CV(out[0], a * r[0] + c[0])
    CV(out[1], b * r[1] + c[1])
}

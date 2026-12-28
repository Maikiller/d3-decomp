#include <math.h>
extern unsigned int sub_140189c10(void *);
static __forceinline float frand(void *r, float base, float var)
{
    if (var == 0.0f) return base;
    return (float)sub_140189c10(r) * 2.3283064e-10f * var + base;
}
float sub_140888ce0(void *r, float a, float b)
{
    float s = a + b;
    if (s >= 1e-06f) {
        float t = a / s;
        float t2 = t * t;
        return sqrtf(frand(r, t2, 1.0f - t2)) * s;
    }
    return 0.0f;
}

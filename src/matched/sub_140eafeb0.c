#include <math.h>
#pragma intrinsic(fabs)
int sub_140eafeb0(float e, float d, float h, float *tmin, float *tmax)
{
    if ((float)fabs(d) > 1e-6f) {
        float inv = 1.0f / d;
        float a = (e - h) * inv, b = (e + h) * inv;
        float lo = a < b ? a : b, hi = a > b ? a : b;
        if (lo > *tmin) *tmin = lo;
        if (hi < *tmax) *tmax = hi;
        if (*tmax < *tmin || *tmax < 0.0f) return 0;
        return 1;
    }
    if (-e - h > 0.0f) return 0;
    return h - e >= 0.0f;
}

#include <math.h>
#pragma intrinsic(fabs)
int sub_1407cfd30(void *u, float *a, float *b, unsigned short *p, float *out)
{
    unsigned i = p[0];
    if (i != 2) {
        float av = a[(unsigned __int64)i];
        float d = av - b[(unsigned __int64)i];
        if ((float)fabs(d) >= 1e-06f) {
            float t = av - *(float *)(p + 2);
            unsigned __int64 j = (unsigned __int64)i ^ 1;
            float v = t / d * (b[j] - a[j]) + a[j];
            float lo = *(float *)(p + 4);
            if (v >= lo) {
                float hi = *(float *)(p + 6);
                lo = hi < v ? hi : v;
            }
            if ((float)fabs(out[j] - lo) > 0.1f) {
                out[j] = lo;
                return 1;
            }
        }
    }
    return 0;
}

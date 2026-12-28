#include <math.h>
extern const float gk;
void sub_140eabf50(const float *in, float *out)
{
    ((int *)out)[0] = ((const int *)in)[0];
    ((int *)out)[1] = ((const int *)in)[1];
    ((int *)out)[2] = ((const int *)in)[2];
    out[3] = sqrtf(in[3] * in[3] + in[4] * in[4] + in[5] * in[5]) * gk;
}

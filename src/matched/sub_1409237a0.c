typedef __int64 s64;
void sub_1409237a0(float *a, s64 dt, unsigned *s, float *o)
{
    float m = (float)s[14];
    float d = (float)s[15];
    if (d > 0.0f && dt > 0) {
        float v = m / d * a[5] * ((float)dt * 1e-06f) + o[2];
        o[2] = v < m ? v : m;
    }
}

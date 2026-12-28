extern float sub_140eac2e0(const float *);
extern float sub_140eabfa0(const float *);
extern const float ge;
#define I(k) ((float)r[k])
void sub_140eac110(const int *r, const float *c, float *out)
{
    float a = sub_140eac2e0(c);
    float b = sub_140eabfa0(c);
    float x, y, e;
    e = ge;
    if (!(a >= e)) { ((int *)out)[2] = 0; x = 0.0f; }
    else {
        float inv = 1.0f / a;
        out[2] = (I(2) - c[0]) * inv;
        x = (I(0) - c[0]) * inv;
    }
    out[0] = x;
    if (!(b >= e)) { ((int *)out)[3] = 0; out[1] = 0.0f; }
    else {
        float inv = 1.0f / b;
        out[3] = (I(3) - c[1]) * inv;
        out[1] = (I(1) - c[1]) * inv;
    }
}

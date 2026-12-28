extern float sub_140eac2e0(const float *);
extern float sub_140eabfa0(const float *);
void sub_140eabc50(const float *r, const float *c, float *out)
{
    float a = sub_140eac2e0(c);
    float b = sub_140eabfa0(c);
    out[2] = a * r[2] + c[0];
    out[3] = b * r[3] + c[1];
    out[0] = a * r[0] + c[0];
    out[1] = b * r[1] + c[1];
}

extern const float g1[], g2[], g3[];
extern void sub_14018b2c0(void *, const float *, const float *, const float *, const float *, const float *);
void sub_140eac9b0(float *o, const float *a, const float *b, const float *c)
{
    float d[3];
    d[0] = b[0] - a[0];
    d[1] = b[1] - a[1];
    d[2] = b[2] - a[2];
    o[4] = a[0];
    ((int *)o)[5] = ((const int *)a)[1];
    ((int *)o)[6] = ((const int *)a)[2];
    sub_14018b2c0(o, d, c, g1, g2, g3);
}

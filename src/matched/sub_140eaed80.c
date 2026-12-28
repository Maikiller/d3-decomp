extern int sub_140eaf980(const float *, const float *, float *);
extern const float gk;
int sub_140eaed80(const float *ray, const float *tri, float *t, float *p)
{
    if (sub_140eaf980(ray, tri, t) && !(*t >= ray[6] + gk)) {
        if (p) {
            float k = *t;
            float x = ray[3] * k + ray[0];
            float y = ray[4] * k + ray[1];
            k = ray[5] * k + ray[2];
            p[0] = x; p[1] = y; p[2] = k;
        }
        return 1;
    }
    return 0;
}

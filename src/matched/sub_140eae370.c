#include <math.h>
typedef struct { float p0[3], p1[3]; } Seg;
typedef struct { float x, y, z, len; } Dir;
extern const float ge;
extern int sub_140eaebe0(const float *, const float *, float *, void *);
int sub_140eae370(const float *c, const float *s, float *out)
{
    float a[4], b[6];
    Dir d;
    float dx, dy, dz, len;
    a[0] = s[0]; a[1] = s[1]; a[2] = s[2]; a[3] = c[6] + s[3];
    b[0] = c[0]; b[1] = c[1]; b[2] = c[2];
    dx = c[3] - c[0]; dy = c[4] - c[1]; dz = c[5] - c[2];
    b[3] = dx; b[4] = dy; b[5] = dz;
    len = sqrtf(dy * dy + dx * dx + dz * dz);
    if (len > 1e-6f) {
        float inv = 1.0f / len;
        d.x = dx * inv; d.y = dy * inv; d.z = dz * inv;
    } else len = 0.0f;
    d.len = len;
    return sub_140eaebe0(b, a, out, 0);
}

#include <math.h>
#pragma intrinsic(sqrtf)
typedef struct { float x, y, z; } V;
void sub_1407ebb60(V *v)
{
    float x = v->x, y = v->y, z = v->z;
    float l2 = x * x + y * y + z * z;
    if (l2 > 0.000001f) {
        float l = sqrtf(l2);
        if (l > 0.000001f) {
            float s = 1.0f / l;
            x *= s; y *= s; z *= s;
        }
        x *= 7.0f; y *= 7.0f; z *= 7.0f;
        v->x = x; v->y = y; v->z = z;
    }
}

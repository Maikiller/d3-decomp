#include <math.h>
typedef struct { float x, y, z; } V;
typedef struct { float x, y, z, w; } Q;
Q *sub_14059d320(Q *out, V *v)
{
    float len = sqrtf(v->y * v->y + v->x * v->x + v->z * v->z);
    if (len > 1e-06f) {
        float inv = 1.0f / len;
        float x = inv * v->x;
        float z = inv * v->z;
        float y = inv * v->y;
        if (x > 0.999f) {
            out->x = 0; out->y = 0; out->z = 0; out->w = 1.0f;
            return out;
        }
        if (x < -0.999f) {
            out->x = 1.0f; out->y = 0; out->z = 0; out->w = 0.0f;
            return out;
        }
        {
            float s = (x + x) + 2.0f;
            float a = -z, b = y;
            out->x = 0;
            if (s >= 1e-06f) {
                float l = sqrtf(s);
                float il = 1.0f / l;
                out->y = a * il;
                out->z = b * il;
                out->w = l * 0.5f;
                return out;
            }
            out->y = a;
            out->z = b;
            {
                float m = sqrtf(a * a + b * b);
                if (m > 1e-06f) {
                    float im = 1.0f / m;
                    out->y = a * im;
                    out->z = b * im;
                }
            }
            out->w = 0.0f;
            return out;
        }
    }
    out->x = 0; out->y = 0; out->z = 0; out->w = 1.0f;
    return out;
}

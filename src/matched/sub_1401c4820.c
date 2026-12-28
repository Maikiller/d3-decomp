#include <math.h>
#include <xmmintrin.h>
int sub_1401c4820(float x)
{
    if (fabsf(x) > 4194304.0f) {
        if (x < 0.0f) return (int)ceil((double)(x - 0.5f));
        {
            __declspec(align(8)) float t[4] = {0};
            float y = x + 0.5f;
            t[0] = y;
            int i = (int)t[0];
            if (y >= 0.0f) return i;
            return i - 1;
        }
    }
    if (x > 0.0f) { union { float f; int i; } u; u.f = x + 8388608.0f; return u.i & 0x7fffff; }
    if (x < 0.0f) { union { float f; int i; } u; u.f = x - 8388608.0f; return -(u.i & 0x7fffff); }
    return 0;
}

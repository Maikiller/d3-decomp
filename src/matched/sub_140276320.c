#include <math.h>
extern float g_140fcd918;
extern float g_140fcd9e0;
extern float g_14103cc68;
extern float g_14103cc58;

float sub_140276320(float value, float scale)
{
    if (scale < g_140fcd918) {
        if (fabsf(value) < g_140fcd918)
            return 0.0f;
        return value < 0.0f ? g_14103cc68 : g_14103cc58;
    }
    return value / scale;
}

#include <math.h>
float sub_14017d990(float x)
{
    float a = 0.0f;
    if (x >= 0.0f) a = x < 1.0f ? x : 1.0f;
    return (float)(sqrtf(1.0f - a) * (((-0.0187293f * a + 0.0742610f) * a - 0.2121144f) * a + 1.5707288f));
}

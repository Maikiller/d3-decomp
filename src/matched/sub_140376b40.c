#include <xmmintrin.h>
extern float f_140fd1c88;
extern float f_14103e2ec;
float sub_140376b40(unsigned int a, float b)
{
    float x, y;
    b += f_140fd1c88;
    x = (float)a;
    y = x / b;
    x -= y + y;
    return x > f_14103e2ec ? x : f_14103e2ec;
}

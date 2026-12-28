#include <math.h>
extern const float gh;
float sub_140eb5ff0(const float *p)
{
    float ax = p[3] - p[0], ay = p[4] - p[1], az = p[5] - p[2];
    float bx = p[6] - p[0], by = p[7] - p[1], bz = p[8] - p[2];
    float cx = ay * bz - az * by;
    float cy = az * bx - ax * bz;
    float cz = ax * by - ay * bx;
    return sqrtf(cx * cx + cy * cy + cz * cz) * gh;
}

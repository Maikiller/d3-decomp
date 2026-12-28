#include <math.h>
#pragma intrinsic(fabsf)
void sub_1401ece50(void *a);
void sub_1401fc920(void *a);
void sub_1401fb4e0(char *a)
{
    float x = *(float *)(a + 0x504);
    float y = *(float *)(a + 0x508);
    sub_1401ece50(a);
    if (fabsf(x - *(float *)(a + 0x504)) > 1e-06f || fabsf(y - *(float *)(a + 0x508)) > 1e-06f)
        sub_1401fc920(a);
}

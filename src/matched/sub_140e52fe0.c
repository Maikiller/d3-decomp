#include <intrin.h>
void sub_140e52fe0(volatile float *p, float x)
{
    float o, n;
    do { __nop(); o = *p; n = o + x; } while (_InterlockedCompareExchange((volatile long*)p, *(long*)&n, *(long*)&o) != *(long*)&o);
}

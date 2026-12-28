#include <xmmintrin.h>
char *sub_140522560(char *d, char *s)
{
    if (s != d) {
        *(int *)(d + 0xa4) = *(int *)(s + 0xa4);
        *(int *)(d + 8) = *(int *)(s + 8);
        *(int *)(d + 0xc) = *(int *)(s + 0xc);
        *(int *)(d + 0xa8) = *(int *)(s + 0xa8);
        *(int *)(d + 0x10) = *(int *)(s + 0x10);
        _mm_storeu_ps((float *)(d + 0x14), _mm_loadu_ps((float *)(s + 0x14)));
        _mm_storeu_ps((float *)(d + 0x24), _mm_loadu_ps((float *)(s + 0x24)));
        _mm_storeu_ps((float *)(d + 0x34), _mm_loadu_ps((float *)(s + 0x34)));
        _mm_storeu_ps((float *)(d + 0x44), _mm_loadu_ps((float *)(s + 0x44)));
        _mm_storeu_ps((float *)(d + 0x54), _mm_loadu_ps((float *)(s + 0x54)));
        _mm_storeu_ps((float *)(d + 0x64), _mm_loadu_ps((float *)(s + 0x64)));
        _mm_storeu_ps((float *)(d + 0x74), _mm_loadu_ps((float *)(s + 0x74)));
        _mm_storeu_ps((float *)(d + 0x84), _mm_loadu_ps((float *)(s + 0x84)));
        _mm_storeu_ps((float *)(d + 0x94), _mm_loadu_ps((float *)(s + 0x94)));
    }
    return d;
}

#include <xmmintrin.h>
extern void *vt1[], *vt2[], *vt3[];
extern __m128 gv;
void *sub_140e68250(char *p)
{
    *(void * volatile *)p = vt1;
    *(volatile unsigned long long *)(p + 8) = 5;
    *(void * volatile *)p = vt2;
    *(volatile unsigned long long *)(p + 0x10) = 2;
    *(void * volatile *)p = vt3;
    *(volatile int *)(p + 8) = 4;
    *(volatile int *)(p + 0x10) = 0;
    _mm_storeu_ps((float *)(p + 0x50), gv);
    _mm_storeu_ps((float *)(p + 0x60), gv);
    *(void **)(p + 0x78) = 0;
    *(void **)(p + 0x80) = 0;
    *(void **)(p + 0x70) = 0;
    *(void **)(p + 0x88) = 0;
    *(int *)(p + 0x14) = 0;
    *(int *)(p + 0x90) = 0;
    return p;
}

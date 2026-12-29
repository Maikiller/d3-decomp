#include <emmintrin.h>
unsigned char sub_140e548a0(void*, int, void*, void*);
void sub_140e55240(void*, int*);
void sub_140e55200(char *p, int n, void *q) {
    __m128 v = _mm_setzero_ps();
    if (sub_140e548a0(p, n, q, &v)) sub_140e55240(p+0x28, &n);
}

#include <xmmintrin.h>
#include <emmintrin.h>
extern "C" void sub_140e42ab0(void *, __m128 *);
extern "C" void sub_14059c9e0(void **self, const char *v)
{
    __m128 t = _mm_setr_ps(*(const float *)v, *(const float *)(v+4), *(const float *)(v+8), 0);
    sub_140e42ab0(*self, &t);
}

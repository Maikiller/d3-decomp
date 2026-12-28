typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
#include <xmmintrin.h>
#include <emmintrin.h>
typedef struct { float v[4]; double d; } E;
E *sub_1407ebec0(E *first, E *last, E *d)
{
    while (first != last) {
        __m128 a;
        --last; --d;
        a = _mm_loadu_ps(last->v);
        _mm_storeu_ps(d->v, a);
        d->d = _mm_cvtsd_f64(_mm_load_sd(&last->d));
    }
    return d;
}

typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
#include <xmmintrin.h>
typedef struct { u16 pad[0x13]; u16 idx; } I;
typedef struct { float k; int a; I *p; } E;
typedef struct { int pad; int n; E *arr; } H;
void sub_1407d1140(H *h, int i)
{
    while (i > 0) {
        E *p = &h->arr[(i - 1) / 2];
        E *c = &h->arr[(u32)i];
        int q = (i - 1) / 2;
        if (!(p->k > c->k)) break;
        {
            __m128 x = _mm_loadu_ps((float*)c);
            __m128 y = _mm_loadu_ps((float*)p);
            _mm_storeu_ps((float*)p, x);
            _mm_storeu_ps((float*)c, y);
        }
        c->p->idx = (u16)i;
        i = q;
        p->p->idx = (u16)i;
    }
}

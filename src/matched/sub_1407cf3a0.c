typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef unsigned long long u64;
#include <xmmintrin.h>
typedef struct { char p0[0x18]; u64 q; int z, w; int u; float r; } O;
typedef struct { O *o; void *f8, *f10, *f18; u64 f20; float r; float v[4]; int f3c; } S;
S *sub_1407cf3a0(S *s, O *o, void *a, void *b, void *c)
{
    O *x;
    s->f18 = c;
    s->f20 = 0;
    s->f8 = a;
    s->f10 = b;
    s->o = o;
    s->r = o->r * o->r;
    _mm_storeu_ps(s->v, _mm_setzero_ps());
    s->f3c = 0;
    x = *(O *volatile *)&s->o;
    *(u64*)&s->v[0] = x->q;
    *(int*)&s->v[2] = x->z;
    *(int*)&s->v[3] = x->w;
    return s;
}

#include <xmmintrin.h>
typedef struct { char b[0x20]; } H;
typedef struct { int a; int type; char p0[0xa8]; __m128 v; float c0, c4; float d0, d1, d2, d3; char p2[0x50]; } Buf;
typedef struct { float v[4]; float e, g; } Out;
extern char g_4008a8;
extern void f_4a6e20(void *g, H *h, char *p);
extern void f_8f8120(void *a, char *b, H *h, Buf *d);
void f(void *a, char *b, Out *out)
{
    H h;
    Buf buf;
    f_4a6e20(&g_4008a8, &h, b + 0x84);
    f_8f8120(a, b, &h, &buf);
    switch (buf.type) {
    case 1:
        _mm_storeu_ps(out->v, buf.v);
        out->e = buf.c0;
        out->g = buf.c4;
        break;
    case 2:
        out->v[0] = buf.d0;
        out->v[1] = buf.d1;
        out->v[2] = buf.d2;
        out->v[3] = buf.d3;
        out->g = buf.d3;
        out->e = buf.d3;
        break;
    }
}

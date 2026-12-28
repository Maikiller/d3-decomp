#include <xmmintrin.h>
typedef struct { char b[0x20]; } H;
typedef struct { int a; int type; char p0[0xa8]; __m128 v; float c0, c4; char p1[0x2c]; float d0, d1, d2, d3, d4; char p2[0x28]; } Buf;
typedef struct { float v[4]; float e, g; } Out;
extern char g_4008a8;
extern void f_4a6e20(void *g, H *h, char *p);
extern void f_8f8580(void *a, char *b, H *h, Buf *d);
void f(void *a, char *b, Out *out)
{
    H h;
    Buf buf;
    f_4a6e20(&g_4008a8, &h, b + 0x84);
    f_8f8580(a, b, &h, &buf);
    switch (buf.type) {
    case 1:
        _mm_storeu_ps(out->v, buf.v);
        out->e = buf.c0;
        out->g = buf.c4;
        break;
    case 5:
        out->v[0] = buf.d0;
        out->v[1] = buf.d1;
        out->v[2] = buf.d2;
        out->v[3] = buf.d4;
        out->g = buf.d3;
        out->e = buf.d4;
        break;
    }
}

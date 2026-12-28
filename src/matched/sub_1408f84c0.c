#include <math.h>
#pragma intrinsic(sqrtf)
typedef struct { int a; int type; char p0[0xa8]; float x, y, z, w, u, v; char p1[0x3c]; float r; char p2[0x28]; } Buf;
extern void f_8f8580(void *a, void *b, void *c, Buf *d);
void f(void *a, void *b, char *c, float *out)
{
    Buf buf;
    f_8f8580(a, b, c, &buf);
    switch (buf.type) {
    case 1:
        out[0] = buf.x;
        out[1] = buf.y;
        out[2] = buf.z;
        out[3] = sqrtf(buf.w * buf.w + buf.u * buf.u + buf.v * buf.v);
        break;
    case 5:
        ((int *)out)[0] = *(int *)(c + 0x10);
        ((int *)out)[1] = *(int *)(c + 0x14);
        ((int *)out)[2] = *(int *)(c + 0x18);
        out[3] = buf.r;
        break;
    }
}

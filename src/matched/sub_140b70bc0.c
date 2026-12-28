typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
#include <emmintrin.h>
typedef struct { float f[4]; } V4; typedef struct { V4 v; double d; u64 a,b,c,e; } S;
typedef struct { V4 v; double d; } I;
S *sub_140b70bc0(S *s, I *i)
{
    double t;
    s->v = i->v; t = i->d; s->a = 0; s->b = 0; s->c = 0; s->e = 0; s->d = t;
    return s;
}

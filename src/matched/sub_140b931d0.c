typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
#include <emmintrin.h>
struct V16 { float f[4]; };
struct S { char p[0x9c8]; V16 a; u32 b; V16 c; u32 d; u64 e; u16 g; u64 h; };
void sub_140b931d0(S *s, const V16 *a, u32 b, const V16 *c, u32 d, u64 e)
{
    s->a = *a; s->d = d; s->b = b; s->c = *c; s->e = e; s->g = 0x10; s->h = 0;
}

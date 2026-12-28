typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct{u64 n; u32 a,b,c,d;} S;
void sub_140c1b2e0(S *s){ s->a=0x67452301; s->b=0xefcdab89; s->c=0x98badcfe; s->d=0x10325476; s->n=0; }

typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct{s64 a; u8 b; u8 p[3]; int c; int d; u8 e;} S;
S *sub_140c1a7e0(S *s,u8 b,int c){ s->a=-1; s->b=b; s->c=c; s->d=0; s->e=0; return s; }

typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct{s64 a; u16 b; u16 p; int c; int d; u8 e;} S;
S *sub_140c1a800(S *s,u16 b,int c){ s->a=-1; s->b=b; s->c=c; s->d=0; s->e=0; return s; }

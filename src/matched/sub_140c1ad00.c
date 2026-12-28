typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct{void *a; void *b; int c; u32 d; char e[1];} S;
S *sub_140c1ad00(S *s,void *a){ s->a=a; s->b=s->e; s->c=0; s->d=0x80001000; return s; }

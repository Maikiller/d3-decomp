typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct{u64 a,b; void *c; u64 d;} S;
void sub_140c49830(S *s,void *c){ s->c=c; s->d=0; s->a=0; s->b=0; }

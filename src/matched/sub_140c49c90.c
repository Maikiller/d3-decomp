typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct{u64 a; void *b,*c; void *d; int e; u64 f;} S;
void sub_140c49c90(S *s,int e,void *b,void *c,void *d){ s->a=0; s->d=d; s->f=0; s->b=b; s->c=c; s->e=e; }

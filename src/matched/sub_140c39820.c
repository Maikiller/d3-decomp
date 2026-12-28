typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
typedef struct{int a; void *b; u64 c;} S;
void sub_140c39820(S *s,int a,void *b){ s->a=a; s->b=b; s->c=0; }

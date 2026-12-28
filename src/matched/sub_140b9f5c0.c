typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
typedef struct{u32 a;u8 b,c,d;u64 e,f;}S;
S *sub_140b9f5c0(S *s,u32 a,u8 b,u8 c,u8 d,u64 e,u64 f){s->a=a;s->b=b;s->c=c;s->d=d;s->e=e;s->f=f;return s;}

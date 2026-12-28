typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
typedef struct{u32 a;u64 b,c;}S;
S *sub_140bc43f0(S *d,S *s){u32 a;u64 t;d->a=0;d->b=0;d->c=0;a=s->a;s->a=0;d->a=a;t=s->b;s->b=0;d->b=t;t=s->c;s->c=0;d->c=t;return d;}

typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
typedef struct{void *a;void *b;u32 n,c;}S;
S *sub_140bd2890(S *s,void *a){s->a=a;s->b=(char*)s+0x18;s->n=0;s->c=0x80000002;return s;}

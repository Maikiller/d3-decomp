typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
typedef struct{u64 x;u64 *d;u32 n;}V;
u32 sub_140bd3690(V *v,u64 *k){u64 *p=v->d,*e=p+v->n;u32 c=0;while(p!=e){if(*p==*k){*p=v->d[v->n-1];v->n--;c++;e=v->d+v->n;}else p++;}return c;}

typedef unsigned char u8;typedef unsigned short u16;typedef unsigned int u32;typedef __int64 i64;typedef unsigned __int64 u64;
#define AT(T,p,o) (*(T*)((char*)(p)+(o)))
typedef struct O{char (**v)(struct O*,void*,void*,int);}O;
char sub_140bae580(char *t,void *a,int b){O *o=AT(O*,t,0x30);if(o)return o->v[1](o,t,a,b);return 0;}

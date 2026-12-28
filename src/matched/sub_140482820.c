typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define P(o,t) (*(t*)((char*)p+(o)))
typedef struct T T; typedef struct{void(*d)(T*,int);} V; struct T{V*v; char p[80];};
void sub_140482820(T*a,T*b){for(;a!=b;++a) a->v->d(a,0);}

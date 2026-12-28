typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define P(o,t) (*(t*)((char*)p+(o)))
typedef struct{u64 a[4];} T;
T*sub_1403ffff0(T*a,T*b,T*d){for(;a!=b;++a,++d) *d=*a; return d;}

typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define P(o,t) (*(t*)((char*)p+(o)))
typedef struct{char p[0x20]; int k; int q;} T;
T*sub_14044dea0(T*a,T*b,int*v){for(;a!=b;++a) if(a->k==*v) break; return a;}

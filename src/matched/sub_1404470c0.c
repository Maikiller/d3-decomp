typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define P(o,t) (*(t*)((char*)p+(o)))
typedef struct{u64 a; int*f8; u64 f10; char p[0xe0-24];} T;
extern "C" T*sub_1404470c0(T*a,T*b,T&v){while(a!=b && !(v.f10==a->f10 && v.f10 && *v.f8==*a->f8)) ++a; return a;}

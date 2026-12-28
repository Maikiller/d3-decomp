typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define P(o,t) (*(t*)((char*)p+(o)))
typedef struct{int t; char p[20];} T;
char sub_140446830(T*a,T*b){for(;a!=b;++a) if(a->t!=0x1a) return 0; return 1;}

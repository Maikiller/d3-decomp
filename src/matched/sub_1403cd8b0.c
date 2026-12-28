typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 s64;
#define P(o,t) (*(t*)((char*)p+(o)))
typedef struct{u8 a[0x120]; char**pages; u8 b[0x40]; u32 shift;} A;
extern "C" char*sub_1403cd8b0(A*p,u16 i){u32 s=p->shift; u8 c=(u8)s; return p->pages[(u64)i>>c] + ((u64)i & ((1u<<s)-1))*712;}

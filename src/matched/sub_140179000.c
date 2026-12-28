typedef unsigned long long u64; typedef long long s64; typedef unsigned u32; typedef unsigned char u8; typedef unsigned short u16;
#define Q(p,o) (*(u64*)((char*)(p)+(o)))
#define D(p,o) (*(u32*)((char*)(p)+(o)))
#define I(p,o) (*(int*)((char*)(p)+(o)))
#define W(p,o) (*(u16*)((char*)(p)+(o)))
#define B(p,o) (*(u8*)((char*)(p)+(o)))
#define P(p,o) (*(char**)((char*)(p)+(o)))
#include <intrin.h>
__int64 sub_140179000(volatile __int64*p,int order){__int64 v=__iso_volatile_load64((const volatile __int64*)p); switch(order){case 0: break; default: _ReadWriteBarrier(); break;} return v;}

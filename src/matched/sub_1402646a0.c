typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
#include <intrin.h>
char sub_1402646a0(long volatile *d, long *exp, long *des)
{ long e=*exp; long r=_InterlockedCompareExchange(d,*des,e); if(r!=e){ *exp=r; return 0; } return 1; }

typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#include <xmmintrin.h>
char* sub_1405bd4e0(char*o,u64*p1,u64*p2,float*p3,void*x,int*p6){*(u64*)o=*p1;*(int*)(o+0xc)=p6[0];*(int*)(o+0x10)=p6[1];*(int*)(o+0x14)=p6[2];_mm_storeu_ps((float*)(o+0x20),_mm_loadu_ps(p3));*(u64*)(o+0x30)=*p2;return o;}

typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
typedef struct{u64 a,b;}__declspec(align(8))X; 
#include <xmmintrin.h>
char* sub_140534980(char*o,u64*p1,u64*p2,int*p3,float*p4,void*x,int*p6){*(u64*)o=*p1;*(int*)(o+0xc)=p6[0];*(int*)(o+0x10)=p6[1];*(int*)(o+0x14)=p6[2];_mm_storeu_ps((float*)(o+0x20),_mm_loadu_ps(p4));*(int*)(o+0x30)=*p3;*(u64*)(o+0x38)=*p2;return o;}

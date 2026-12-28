typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#define F(t,p,o) (*(t*)((char*)(p)+(o)))
#include <xmmintrin.h>
void sub_140b80930(char* s, char* d){ char* p; _mm_storeu_ps((float*)d,_mm_loadu_ps((float*)s)); F(u32,d,0x10)=F(u32,s,0x10); _mm_storeu_ps((float*)(d+0x14),_mm_loadu_ps((float*)(s+0x14))); F(u32,d,0x24)=F(u32,s,0x24);
 p=s+0x30; F(u8,d,0x30)=0x10; if(!(F(u8,s,0x28)&1)) p=F(char*,p,0); F(char*,d,0x28)=p; F(u8,d,0x31)=0; F(u64,d,0x38)=0; }

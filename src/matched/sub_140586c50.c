typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#include <string.h>
typedef struct{int a;float b;int c;u64 d;}S; void sub_140586c50(char*s,float*p){*(int*)s=*(int*)p;*(float*)(s+4)=p[1]+p[0];*(int*)(s+8)=*(int*)(p+4);memset(s+0xc,0,8);}

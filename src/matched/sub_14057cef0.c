typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#include <xmmintrin.h>
#pragma pack(4)
typedef struct{float a;u64 b;int c;}T; int sub_14057cef0(float*p){volatile T t; t.a=p[1];t.b=0;t.c=0; return _mm_cvtt_ss2si(_mm_load_ss((float*)&t.a));}

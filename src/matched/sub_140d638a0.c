typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
#include <emmintrin.h>
int sub_140d638a0(float*c){if(c){_mm_storeu_ps(c,_mm_setzero_ps());_mm_storeu_ps(c+4,_mm_setzero_ps());}return 0;}

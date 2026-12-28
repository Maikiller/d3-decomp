typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef __int64 s64; typedef unsigned __int64 u64;
#define F(t,p,o) (*(t*)((u8*)(p)+(o)))
typedef struct{u64 a,b,c,d;}S;
#include <emmintrin.h>
void sub_140d3bb20(float*c){_mm_storeu_ps(c,_mm_setzero_ps());_mm_storeu_ps(c+4,_mm_setzero_ps());}

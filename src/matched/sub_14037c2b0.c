typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64; typedef long long s64;
#include <xmmintrin.h>
void __vectorcall sub_14037c2b0(__m128 v, __m128* out) { v=_mm_shuffle_ps(v,v,0); _mm_storeu_ps((float*)out,v); _mm_storeu_ps((float*)(out+1),v); }

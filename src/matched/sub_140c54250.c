typedef unsigned __int64 u64; typedef __int64 s64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8;
#include <xmmintrin.h>
void sub_140c54250(char *s){ _mm_storeu_ps((float*)(s+0xc00),_mm_setzero_ps()); }

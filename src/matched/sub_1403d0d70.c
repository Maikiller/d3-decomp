typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64; typedef __int64 i64;
#include <xmmintrin.h>
float sub_1403d0d70(float a, float b) { float t[4] = { a / b }; int i = _mm_cvttss_si32(_mm_load_ps(t)); float r = a - (float)i * b; if (!(r >= 0.0f)) r += b; return r; }

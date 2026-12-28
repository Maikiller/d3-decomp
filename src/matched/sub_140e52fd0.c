/* 0x140e52fd0 */
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
typedef unsigned long long u64;
typedef unsigned char u8;
#define SH(v,i) _mm_shuffle_ps(v,v,i)
float sub_140e52fd0(float *p) { __nop(); return *p; }

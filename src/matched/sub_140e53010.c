/* 0x140e53010 */
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
typedef unsigned long long u64;
typedef unsigned char u8;
#define SH(v,i) _mm_shuffle_ps(v,v,i)
int sub_140e53010(int *p) { __nop(); return *p; }

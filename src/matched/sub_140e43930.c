/* 0x140e43930 */
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
typedef unsigned long long u64;
typedef unsigned char u8;
#define SH(v,i) _mm_shuffle_ps(v,v,i)
void sub_140e43930(void *a, void (*fn)(void *), void *c) { fn(c); }

/* 0x140e881d0 */
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
typedef unsigned long long u64;
typedef unsigned char u8;
#define SH(v,i) _mm_shuffle_ps(v,v,i)
unsigned sub_140e881d0(const u8 *s) { unsigned h = 0; while (*s) { h = (h * 0xf4243) ^ *s; s++; } return h; }

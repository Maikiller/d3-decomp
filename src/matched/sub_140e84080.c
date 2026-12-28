/* 0x140e84080 */
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
typedef unsigned long long u64;
typedef unsigned char u8;
#define SH(v,i) _mm_shuffle_ps(v,v,i)
void sub_140e84080(u64 *p, u64 v) { u64 o = p[0]; p[0] = v; if (p[1] == o) p[1] = v; }

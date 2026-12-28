typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef long long s64; typedef unsigned long long u64;
#include <xmmintrin.h>
struct S { char _p[8]; u8 f; char _q[0x27]; __m128 a, b; char _r[0xe0]; __m128 c, d; char _s[0x28]; int n; void set(bool v); };
void S::set(bool v){ if (v != (bool)(f & 1)) { a = _mm_setzero_ps(); f = (f & 0xfe) | (u8)v; b = _mm_setzero_ps(); c = _mm_setzero_ps(); d = _mm_setzero_ps(); if (!v) n = 0; } }
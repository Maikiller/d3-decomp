typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
typedef struct { u32 lo, hi; } I64;
void sub_140d725b0(u32 x, u32 y, I64 *z)
{
    u32 lo1, hi1, lo2, hi2, lo, hi, i1, i2;
    lo1 = x & 0x0000FFFFU;  hi1 = x >> 16;
    lo2 = y & 0x0000FFFFU;  hi2 = y >> 16;
    lo = lo1 * lo2;
    i1 = lo1 * hi2;
    i2 = lo2 * hi1;
    hi = hi1 * hi2;
    i1 += i2;
    hi += (u32)(i1 < i2) << 16;
    hi += i1 >> 16;
    i1 = i1 << 16;
    lo += i1;
    hi += (lo < i1);
    z->lo = lo;
    z->hi = hi;
}

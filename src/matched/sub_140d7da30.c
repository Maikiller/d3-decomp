typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
int sub_140d7da30(int ax, int ay, int bx, int by)
{
    int m, s, hi1, hi2, hi;
    u32 l, lo1, lo2, lo;

    l = (u32)((ax & 0xFFFFU) * bx);
    m = (ax >> 16) * bx;
    lo1 = l + ((u32)m << 16);
    hi1 = (m >> 16) + ((int)l >> 31) + (lo1 < l);

    l = (u32)((ay & 0xFFFFU) * by);
    m = (ay >> 16) * by;
    lo2 = l + ((u32)m << 16);
    hi2 = (m >> 16) + ((int)l >> 31) + (lo2 < l);

    lo = lo1 + lo2;
    hi = hi1 + hi2 + (lo < lo1);

    s = hi >> 31;
    l = lo + (u32)s;
    hi += s + (l < lo);
    lo = l;

    l = lo + 0x2000U;
    hi += (l < lo);

    return (int)(((u32)hi << 18) | (l >> 14));
}

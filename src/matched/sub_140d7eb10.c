typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
int sub_140d7eb10(int a, int b)
{
    int sign;
    u32 ah, al, mid, lo, hi;

    sign = a ^ b;
    if (a < 0)
        a = -a;
    if (b < 0)
        b = -b;
    ah = (u32)((a >> 16) & 0xFFFFU);
    al = (u32)(a & 0xFFFFU);
    lo = al * b;
    mid = ah * b;
    hi = mid >> 16;
    mid = (mid << 16) + (1 << 13);
    lo += mid;
    if (lo < mid)
        hi += 1;
    mid = (lo >> 14) | (hi << 18);
    return sign >= 0 ? (int)mid : -(int)mid;
}

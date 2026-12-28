typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
void sub_14011bdf0(u64 *d, u64 v)
{
    u64 *p;
    for (p = d; p <= d + 31; p++)
        *p = v;
}

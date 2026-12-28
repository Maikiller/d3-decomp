typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
i64 sub_14011f990(i64 t)
{
    if (t <= (i64)0xfffffffe12abc67bULL)
        return (i64)0x8000000000000000ULL;
    if (t > 0x25e2ec084LL)
        return 0x7fffffffffffffffLL;
    return (t - 946684800) * 1000000000;
}

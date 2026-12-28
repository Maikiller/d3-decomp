typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
u32 sub_14011fc00(u32 a, u32 b)
{
    u32 d = b - a;
    return a <= b ? d : d - 1;
}

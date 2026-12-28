typedef unsigned long long u64; typedef long long i64; typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8;
u32 sub_1401206c0(const u8 *s)
{
    u32 h = 0x1000193;
    while (*s)
        h = (*s++ ^ h) * 0x1000193;
    return h ? h : 1;
}

typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
u8 *sub_1409266a0(u8 *first, u8 *last, u8 *dst)
{
    while (first != last) *--dst = *--last;
    return dst;
}

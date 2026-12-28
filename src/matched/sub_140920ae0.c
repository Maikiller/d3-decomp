typedef unsigned __int64 u64; typedef __int64 i64; typedef unsigned u32; typedef unsigned short u16; typedef unsigned char u8;
u8 sub_140920ae0(void *unused, u8 *src, u64 n, u16 *out)
{
    *out = 0;
    if (n < 2) return 0;
    *out = (u16)(src[0] * 0x100 + src[1]);
    return 1;
}

typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned __int64 u64;
u64 sub_140189c10(u32 *s)
{
    u64 t = (u64)s[0] * 0x6ac690c5 + s[1];
    s[0] = (u32)t;
    s[1] = (u32)(t >> 32);
    return t;
}
